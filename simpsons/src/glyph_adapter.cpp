// The Simpsons Game's pad prompts drawn with Any360's glyph sets (Any360 docs/GLYPHS.md, section 4: this title's
// adapter, glyph pages by address).
//
// The prompts are tokens in the localized text ("[RDDown]", "[LStick]", ...; the HUD's thought bubble writes
// "[%s]", 82184CF8). The text manager (the FFN handler, global at 82D08EA8) parses a token (sub_826BEEE0) and asks
// its callback at +36 for the token's character: sub_828AE720, installed by sub_828B3FC0, compares the name with the
// table at 82CF88D0 and returns its index, 0-19. That index is the character drawn from the button font, the font in
// the manager's slot +32, chosen by its name hash 0x320036A1 (sub_826BFFD8 -> sub_826BFA30).
//
// A font (sub_82728258 fixes up the FFN in place): +0x00 its name hash, +0x0A its glyph count, +0x24 256 pointers
// (by a character's high byte) to 256 glyph pointers (by its low byte), +0x424 its texture. A glyph (24 bytes):
// +0x02 / +0x04 its size, +0x0C / +0x0E its top left corner in the page and +0x10 / +0x12 its bottom right corner, in
// sixteenths of a texel (the renderer, sub_826C00D8, scales the four by 0.0625 at 8206A018, then by the page's 1/width
// and 1/height, and draws the quad between the two corners, sub_826BE930). The texture's raster (+0x00) holds the page's
// width and height at +0x0C / +0x10, and the D3D texture header of the page, whose fetch constant (+0x1C) gives its
// base address (dword 1) and size (dword 2).
//
// Each button glyph is one cell of the page, redrawn at Any360's glyph scale with the glyph of what its control is
// bound to on the pad in the player's hands (any360::gfx::GlyphPages, texture patches: guest memory is not
// written). The cells are set again whenever a font is chosen or dropped.
#include <cstdint>
#include <mutex>
#include <vector>

#include <rex/logging.h>
#include <rex/ppc.h>

#include "any360/gfx/glyph_pages.h"
#include "any360/host/rexglue.h"
#include "guest_memory.h"

#ifdef _WIN32
#include <windows.h>
#endif

REX_EXTERN(__imp__sub_826BFA30);
REX_EXTERN(sub_826BFA30);
REX_EXTERN(__imp__sub_826BF970);
REX_EXTERN(sub_826BF970);

namespace {

constexpr uint32_t kTextManager = 0x82D08EA8;
constexpr uint32_t kManagerButtonFont = 32;
constexpr uint32_t kFontPages = 0x24, kFontTexture = 0x424;
constexpr uint32_t kGlyphLeft = 0x0C, kGlyphTop = 0x0E, kGlyphRight = 0x10, kGlyphBottom = 0x12, kGlyphTexel = 16;
constexpr uint32_t kRasterWidth = 0x0C, kRasterHeight = 0x10, kRasterExtension = 0x34, kRasterExtensionEnd = 0x80;
constexpr uint32_t kHeaderFetch = 0x1C;

bool Readable(const uint8_t* base, uint32_t address, uint32_t size) {
  if (address < 0x40000000u || uint64_t(address) + size > 0x100000000ull) return false;
#ifdef _WIN32
  const uintptr_t p = reinterpret_cast<uintptr_t>(simpsons::GuestToHost(base, address));
  MEMORY_BASIC_INFORMATION info;
  if (!VirtualQuery(reinterpret_cast<void*>(p), &info, sizeof(info)) || info.State != MEM_COMMIT ||
      (info.Protect & (PAGE_NOACCESS | PAGE_GUARD)) || !info.Protect) {
    return false;
  }
  return p + size <= reinterpret_cast<uintptr_t>(info.BaseAddress) + info.RegionSize;
#else
  return true;
#endif
}

uint32_t U32(const uint8_t* base, uint32_t address) {
  return Readable(base, address, 4) ? simpsons::LoadGuestU32(base, address) : 0;
}

uint16_t U16(const uint8_t* base, uint32_t address) { return uint16_t(U32(base, address & ~3u) >> ((~address & 2) * 8)); }

using any360::sys::XboxControl;
using Form = any360::gfx::GlyphCell::Form;
struct ButtonGlyph {
  uint8_t character;
  XboxControl control;
  Form form;
};
// The token table's order (82CF88D0): Start, Select, LSBottom, LSTop, RSBottom, RSTop, LDLeft, LDRight, LDUp, LDDown,
// RDLeft, RDRight, RDUp, RDDown, LStick, RStick, then Down, Up, Left, Right (left out until seen in game).
constexpr ButtonGlyph kButtons[] = {
    {0, XboxControl::kStart, Form::kAsBound},   {1, XboxControl::kBack, Form::kAsBound},
    {2, XboxControl::kLt, Form::kAsBound},      {3, XboxControl::kLb, Form::kAsBound},
    {4, XboxControl::kRt, Form::kAsBound},      {5, XboxControl::kRb, Form::kAsBound},
    {6, XboxControl::kLeft, Form::kAsBound},    {7, XboxControl::kRight, Form::kAsBound},
    {8, XboxControl::kUp, Form::kAsBound},      {9, XboxControl::kDown, Form::kAsBound},
    {10, XboxControl::kX, Form::kAsBound},      {11, XboxControl::kB, Form::kAsBound},
    {12, XboxControl::kY, Form::kAsBound},      {13, XboxControl::kA, Form::kAsBound},
    {14, XboxControl::kLeftX, Form::kWholeStick}, {15, XboxControl::kRightX, Form::kWholeStick},
};

// The page's D3D header in the raster's extension: the first pointer to a texture fetch constant whose size is the
// raster's.
uint32_t PageHeader(const uint8_t* base, uint32_t raster, uint32_t width, uint32_t height) {
  for (uint32_t at = kRasterExtension; at < kRasterExtensionEnd; at += 4) {
    const uint32_t header = U32(base, raster + at);
    if (!Readable(base, header, kHeaderFetch + 12)) continue;
    const uint32_t word0 = U32(base, header + kHeaderFetch), word2 = U32(base, header + kHeaderFetch + 8);
    if ((word0 & 3) != 2) continue;
    if ((word2 & 0x1FFF) + 1 == width && ((word2 >> 13) & 0x1FFF) + 1 == height) return header;
  }
  return 0;
}

std::vector<any360::gfx::GlyphPage> ReadButtonFont(const uint8_t* base) {
  std::vector<any360::gfx::GlyphPage> pages;
  const uint32_t manager = U32(base, kTextManager);
  const uint32_t font = manager ? U32(base, manager + kManagerButtonFont) : 0;
  const uint32_t texture = font ? U32(base, font + kFontTexture) : 0;
  const uint32_t raster = texture ? U32(base, texture) : 0;
  const uint32_t low = font ? U32(base, font + kFontPages) : 0;
  if (!raster || !low) return pages;
  const uint32_t width = U32(base, raster + kRasterWidth), height = U32(base, raster + kRasterHeight);
  const uint32_t header = PageHeader(base, raster, width, height);
  if (!header) {
    REXLOG_WARN("Simpsons glyphs: the button font's page ({}x{}, raster {:08X}) has no D3D header found", width,
                height, raster);
    return pages;
  }
  any360::gfx::GlyphPage page;
  page.base = U32(base, header + kHeaderFetch + 4) & 0xFFFFF000u;
  page.width = width;
  page.height = height;
  for (const ButtonGlyph& b : kButtons) {
    const uint32_t glyph = U32(base, low + b.character * 4u);
    if (!glyph) continue;
    const uint32_t x = U16(base, glyph + kGlyphLeft) / kGlyphTexel, y = U16(base, glyph + kGlyphTop) / kGlyphTexel;
    const uint32_t right = (U16(base, glyph + kGlyphRight) + kGlyphTexel - 1) / kGlyphTexel;
    const uint32_t bottom = (U16(base, glyph + kGlyphBottom) + kGlyphTexel - 1) / kGlyphTexel;
    if (right <= x || bottom <= y || right > width || bottom > height) {
      REXLOG_WARN("Simpsons glyphs: character {} outside the page ({}, {} to {}, {})", b.character, x, y, right, bottom);
      continue;
    }
    page.cells.push_back({x, y, right - x, bottom - y, 0, b.control, b.form});
  }
  REXLOG_INFO("Simpsons glyphs: button font {:08X}, page {:08X} {}x{} (header {:08X}), {} cells", font, page.base,
              width, height, header, page.cells.size());
  if (page.base && !page.cells.empty()) pages.push_back(std::move(page));
  return pages;
}

std::mutex g_mutex;
uint64_t g_published = ~0ull;

// The cells set again only when the button font's page or its cells changed.
void Publish(const uint8_t* base) {
  std::lock_guard lock(g_mutex);
  std::vector<any360::gfx::GlyphPage> pages = ReadButtonFont(base);
  const uint64_t key = pages.empty() ? 0 : uint64_t(pages[0].base) << 32 | uint32_t(pages[0].cells.size());
  if (key == g_published) return;
  g_published = key;
  any360::host::rexglue::SetGlyphPages(std::move(pages));
}

}  // namespace

// A font chosen for a slot of the text manager (r3 the manager, r4 the slot, r5 the font's name hash): the title's
// own code, then the button font's cells set again.
REX_FUNC(sub_826BFA30) {
  const uint32_t slot = ctx.r4.u32;
  __imp__sub_826BFA30(ctx, base);
  if (slot == U32(base, kTextManager) + kManagerButtonFont) Publish(base);
}

// A font dropped from the text manager (r3 the manager, r4 its name hash; the slots holding it emptied): the title's
// own code, then the cells set again (none while the button font is gone).
REX_FUNC(sub_826BF970) {
  __imp__sub_826BF970(ctx, base);
  Publish(base);
}
