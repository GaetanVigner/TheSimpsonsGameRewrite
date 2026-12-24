// Functions of the XDK's libraries that Any360 has native and that this title has not been checked with in game yet
// (Any360's db/platform_functions.json, "ready"). Bound here behind simpsons_ready_natives, off by default: with it
// off each runs its own code; with it on (and any360_xdk_natives on) each runs Any360's native with its own code as
// the fallback, and the D3D device layout of this title's runtime (src/d3d_layout.h, from Any360's
// titles/simpsons/d3d_layout.json) is set before the first of them runs.
//
// The addresses are this title's builds of the functions: the CRT's inside its CRT range (titles/simpsons/
// modules.json; wcsncpy beside wcscmp, bound in crt_native.cpp), the D3D runtime's named by Any360's
// tools/d3d_names_map.py.
#if SIMPSONS_ANY360

#include <algorithm>
#include <chrono>
#include <cstdio>
#ifdef _MSC_VER
#include <intrin.h>
#else
#include <x86intrin.h>
#endif
#include <mutex>
#include <vector>

#include <rex/cvar.h>
#include <rex/ppc.h>

#include "any360/host/d3d_cases.h"
#include "any360/host/xdk_natives.h"
#include "d3d_layout.h"

REXCVAR_DEFINE_BOOL(simpsons_ready_natives, false, "Any360",
                    "Run Any360's natives for the C runtime and D3D functions not yet checked in this title's game");
REXCVAR_DEFINE_BOOL(simpsons_unproven_natives, false, "Any360",
                    "Also run the bound Any360 natives not yet proven in this title's game (docs/NATIVES_TRACKING.md)");

// The title's functions the natives below call: the window scissor's packets (the scissor and viewport setters' bl),
// BeginVertices and the CRT's memcpy (DrawVerticesUP's), and what D3DResource_Release calls on a resource whose count
// reached 0.
extern "C" void sub_82439C20(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_8244C450(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82441050(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82A3CD80(PPCContext& __restrict ctx, uint8_t* base);

namespace {

void SetUpNatives() {
  static const bool done = [] {
    ::any360::host::rexglue::xdk::SetD3dLayout(simpsons_d3d::kLayout);
    namespace xs = ::any360::host::rexglue::xdk::d3d_state;
    xs::g_scissor_packets = &sub_82439C20;
    xs::g_begin_vertices = &sub_8244C450;
    xs::g_vertex_copy = &sub_82A3CD80;
    ::any360::host::rexglue::d3d_draw::g_runtime.destroy_resource = &sub_82441050;
    return true;
  }();
  (void)done;
}

bool ReadyNativesOn() {
  static const bool on = [] {
    const bool enabled = REXCVAR_GET(simpsons_ready_natives);
    if (enabled) SetUpNatives();
    return enabled;
  }();
  return on;
}

bool UnprovenNativesOn() {
  static const bool on = [] {
    const bool enabled = REXCVAR_GET(simpsons_unproven_natives);
    if (enabled) SetUpNatives();
    return enabled;
  }();
  return on;
}

}  // namespace

#define SIMPSONS_BIND_READY(address, handler)                                                              \
  extern "C" void __imp__sub_##address(PPCContext& __restrict ctx, uint8_t* base);                         \
  extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base) {                               \
    if (!ReadyNativesOn()) return __imp__sub_##address(ctx, base);                                         \
    ::any360::host::rexglue::xdk::handler(ctx, base, &__imp__sub_##address);                               \
  }
#define SIMPSONS_BIND_READY_WITH(address, handler, value)                                                  \
  extern "C" void __imp__sub_##address(PPCContext& __restrict ctx, uint8_t* base);                         \
  extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base) {                               \
    if (!ReadyNativesOn()) return __imp__sub_##address(ctx, base);                                         \
    ::any360::host::rexglue::xdk::handler(ctx, base, &__imp__sub_##address, value);                        \
  }

// The C runtime.
SIMPSONS_BIND_READY(82A48B48, CrtAddExp)
SIMPSONS_BIND_READY(82A42EA8, CrtIsnan)
SIMPSONS_BIND_READY(82A48BA8, CrtSptype)
SIMPSONS_BIND_READY(82A5A5F0, CrtMbtowc)
SIMPSONS_BIND_READY(82A41268, CrtWcscpy)
SIMPSONS_BIND_READY(82A3FED0, CrtWcslen)
SIMPSONS_BIND_READY(82CADFC8, CrtWcsncpy)

// A D3D function whose r3 is the device: Any360's D3D self-test (any360_d3d_selftest) counts its calls and starts
// from them.
#define SIMPSONS_BIND_READY_DEVICE(address, handler)                                                         extern "C" void __imp__sub_##address(PPCContext& __restrict ctx, uint8_t* base);                           extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base) {                                   if (!ReadyNativesOn()) return __imp__sub_##address(ctx, base);                                             ::any360::host::rexglue::d3d::SawDevice(ctx, base, ctx.r3.u32);                                            ::any360::host::rexglue::xdk::handler(ctx, base, &__imp__sub_##address);                                 }

// The D3D runtime: the shaders set, the dirty constants' upload.
// SetShader (82445578 vertex, 82445278 pixel) stays unbound: its shader program writes the fetch constants from the
// layout's fetch_constants, 1172 in src/d3d_layout.h where this title's runtime uses 1152 (fn-handler 2026-12-23),
// until the layout tool's corrected header.
SIMPSONS_BIND_READY_WITH(8245E8C8, D3dDirtyWords, simpsons_d3d::kLayout.command_cursor)

// The command buffer's small writers (Any360's any360/xdk/d3d_buffer.h): RingAlloc, BeginVizQuery, EndVizQuery,
// GpuBeginShaderConstantF4. EndVertices (its tail call sub_824605C0) only in the self-test: not bound.
extern "C" void sub_824605C0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_8244CEA0(PPCContext& __restrict ctx, uint8_t* base);
SIMPSONS_BIND_READY(82457F50, D3dState<::any360::host::rexglue::xdk::d3d_state::Reserve>)
SIMPSONS_BIND_READY(8244EEA8, D3dState<::any360::host::rexglue::xdk::d3d_state::BeginVizQuery>)
SIMPSONS_BIND_READY(8244EF78, D3dState<::any360::host::rexglue::xdk::d3d_state::EndVizQuery>)
SIMPSONS_BIND_READY(82444BD8, D3dState<::any360::host::rexglue::xdk::d3d_state::GpuBeginShaderConstantF4>)

// The render state setters, through the device fields of this title's layout (src/d3d_layout.h): the blend words,
// mode_control, color_control, depth_control, depth_word, reset_index, wrapping, clip_control, vte_control,
// poly_offset and index_buffer (no texture stage until the layout's fetch_constants is fixed). Addresses from
// Any360's db/xdk.json and titles/simpsons/d3d_names.json (matched to Crackdown's by instructions).
namespace {
namespace xs = ::any360::host::rexglue::xdk::d3d_state;
namespace xf = ::any360::xdk::d3d_fields;
using BlendField = ::any360::xdk::D3dBlendField;
}  // namespace
SIMPSONS_BIND_READY(8243A010, D3dState<xs::BlendEnable>)
SIMPSONS_BIND_READY(8243A3A0, D3dState<xs::SeparateAlphaBlend>)
SIMPSONS_BIND_READY(8243A130, D3dState<xs::BlendField<BlendField::kColorSource>>)
SIMPSONS_BIND_READY(8243A0A0, D3dState<xs::BlendField<BlendField::kColorOperation>>)
SIMPSONS_BIND_READY(8243A1C0, D3dState<xs::BlendField<BlendField::kColorDestination>>)
SIMPSONS_BIND_READY(8243A2C0, D3dState<xs::BlendField<BlendField::kAlphaSource>>)
SIMPSONS_BIND_READY(8243A250, D3dState<xs::BlendField<BlendField::kAlphaOperation>>)
SIMPSONS_BIND_READY(8243A330, D3dState<xs::BlendField<BlendField::kAlphaDestination>>)
SIMPSONS_BIND_READY(8243A4D0, D3dState<xs::BlendFactor>)
SIMPSONS_BIND_READY(82439F00, D3dState<xs::CullMode>)
SIMPSONS_BIND_READY(82439F60, D3dState<xs::AlphaTestEnable>)
SIMPSONS_BIND_READY(8243A4A0, D3dState<xs::AlphaFunc>)
SIMPSONS_BIND_READY(8243A708, D3dState<xs::ZWriteEnable>)
SIMPSONS_BIND_READY(8243AA48, D3dState<xs::ClipPlaneEnable>)
SIMPSONS_BIND_READY(8243AAA0, D3dState<xs::SlopeScaleDepthBias>)
SIMPSONS_BIND_READY(8243AB68, D3dState<xs::DepthBias>)
SIMPSONS_BIND_READY(8243B260, D3dState<xs::ViewportEnable>)
SIMPSONS_BIND_READY(82445798, D3dState<xs::SetIndices>)
SIMPSONS_BIND_READY(82439F30, D3dState<xs::Field<xf::kFillMode>>)
SIMPSONS_BIND_READY(8243AC10, D3dState<xs::Field<xf::kMultiSampleAntiAlias>>)
SIMPSONS_BIND_READY(8243B750, D3dState<xs::Field<xf::kPrimitiveResetEnable>>)
SIMPSONS_BIND_READY(8243B780, D3dState<xs::Field<xf::kPrimitiveResetIndex>>)
SIMPSONS_BIND_READY(8243A738, D3dState<xs::Field<xf::kZFunc>>)
SIMPSONS_BIND_READY(8243A7B0, D3dState<xs::Field<xf::kTwoSidedStencilMode>>)
SIMPSONS_BIND_READY(8243A7E8, D3dState<xs::Field<xf::kStencilFunc>>)
SIMPSONS_BIND_READY(8243A818, D3dState<xs::Field<xf::kStencilFail>>)
SIMPSONS_BIND_READY(8243A888, D3dState<xs::Field<xf::kStencilPass>>)
SIMPSONS_BIND_READY(8243A850, D3dState<xs::Field<xf::kStencilZFail>>)
SIMPSONS_BIND_READY(8243A8B8, D3dState<xs::Field<xf::kCcwStencilFunc>>)
SIMPSONS_BIND_READY(8243A8E8, D3dState<xs::Field<xf::kCcwStencilFail>>)
SIMPSONS_BIND_READY(8243A958, D3dState<xs::Field<xf::kCcwStencilPass>>)
SIMPSONS_BIND_READY(8243A920, D3dState<xs::Field<xf::kCcwStencilZFail>>)
SIMPSONS_BIND_READY(8243B7A8, D3dState<xs::Field<xf::kAlphaToMaskEnable>>)
SIMPSONS_BIND_READY(8243B7D8, D3dState<xs::Field<xf::kAlphaToMaskOffsets>>)
SIMPSONS_BIND_READY(8243AF00, D3dState<xs::Field<xf::kWrap0>>)
SIMPSONS_BIND_READY(8243AF20, D3dState<xs::Field<xf::kWrap1>>)
SIMPSONS_BIND_READY(8243AF48, D3dState<xs::Field<xf::kWrap2>>)
SIMPSONS_BIND_READY(8243AF70, D3dState<xs::Field<xf::kWrap3>>)
SIMPSONS_BIND_READY(8243AF98, D3dState<xs::Field<xf::kWrap4>>)
SIMPSONS_BIND_READY(8243AFC0, D3dState<xs::Field<xf::kWrap5>>)
SIMPSONS_BIND_READY(8243AFE8, D3dState<xs::Field<xf::kWrap6>>)
SIMPSONS_BIND_READY(8243B010, D3dState<xs::Field<xf::kWrap7>>)
SIMPSONS_BIND_READY(8243B960, D3dState<xs::Field<xf::kHiZControlBit3>>)
SIMPSONS_BIND_READY(8243B990, D3dState<xs::Field<xf::kHiZControlBit2>>)
SIMPSONS_BIND_READY(8243B9C0, D3dState<xs::Field<xf::kHiZControlBit5>>)
SIMPSONS_BIND_READY(8243B9F0, D3dState<xs::Field<xf::kHiZControlByte1>>)
// SetSamplerState_BorderColor 82466608 stays unbound: it writes a stage fetch constant from the layout's
// fetch_constants, which is 1152 in this title, not 1172 (fn-handler 2026-12-23); the layout tool's fix gives the
// corrected header.

// The vertex declaration; the viewport and scissor, their packets through the window scissor's function
// (sub_82439C20, the generated code): the frames of this title's ApplyScissor, viewport function and SetViewport are the
// natives' (112, 176 and 128 bytes).
// SetVertexDeclaration (r3 the device, called for every draw) also starts the D3D self-test (any360_d3d_selftest):
// the only device binds before were SetShader's, unbound since 30986b6d.
SIMPSONS_BIND_READY_DEVICE(8243C768, D3dState<xs::SetVertexDeclaration>)
SIMPSONS_BIND_READY(8243C430, D3dState<xs::ApplyScissor>)
SIMPSONS_BIND_READY(8243CE80, D3dState<xs::ViewportFloats>)
SIMPSONS_BIND_READY(8243D0F8, D3dState<xs::Viewport>)
// Resources and textures: the type, a format's block, a texture's dimensions and a level's bytes.
SIMPSONS_BIND_READY(82440AF0, D3dState<xs::ResourceType>)
SIMPSONS_BIND_READY(8243E2A8, D3dState<xs::FormatBlock>)
SIMPSONS_BIND_READY(8243DED8, D3dState<xs::TextureDimensions>)
SIMPSONS_BIND_READY(8243E520, D3dState<xs::TextureLevelBytes>)
// DrawVerticesUP: BeginVertices (sub_8244C450) and the vertices copied by the CRT's memcpy (sub_82A3CD80).
SIMPSONS_BIND_READY(8244C910, D3dState<xs::DrawVerticesUp>)
// The recording buffer's append.
SIMPSONS_BIND_READY(824429B8, D3dBufferAppend)

// Any360's d3d_draw.h handlers, behind simpsons_unproven_natives (off by default): the resources' reference counts
// (Release destroys through sub_82441050) have no in-game proof in this title yet (docs/NATIVES_TRACKING.md in
// Any360). LinkShaders 8245F560 (arguments in r4-r7), the window scissor's packets 82439C20 (tests another bit) and
// the fetch constants 8245EB08 stay unbound.
#define SIMPSONS_BIND_UNPROVEN_D3D(address, handler)                                                       \
  extern "C" void __imp__sub_##address(PPCContext& __restrict ctx, uint8_t* base);                         \
  extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base) {                               \
    if (!UnprovenNativesOn()) return __imp__sub_##address(ctx, base);                                      \
    ::any360::host::rexglue::d3d_draw::handler(ctx, base, &__imp__sub_##address);                          \
  }
SIMPSONS_BIND_UNPROVEN_D3D(82441690, ResourceAddRefOrOriginal)
SIMPSONS_BIND_UNPROVEN_D3D(82441708, ResourceReleaseOrOriginal)

// XAudio (Any360's tools/xaudio_bindings.py simpsons): the mix (lock 0x82E2D980, XMemSet sub_82B75758 steps by the
// global 0x82CFE4C4; its ramp sub_82C3DA80 has another form than the native's and runs its own code), the I3DL2
// reverb (build C), both with vmaddfp split; the fills of a block's 256 to 4096 floats.
extern "C" void __imp__sub_82C3DC08(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82C3DC08(PPCContext& __restrict ctx, uint8_t* base) {
  if (!ReadyNativesOn()) return __imp__sub_82C3DC08(ctx, base);
  ::any360::host::rexglue::xdk::XAudioMix(ctx, base, &__imp__sub_82C3DC08, 0x82E2D980u, 0x82CFE4C4u,
                                          ::any360::xdk::VectorMultiplyAdd::kSplit);
}
extern "C" void __imp__sub_82C50660(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82C50660(PPCContext& __restrict ctx, uint8_t* base) {
  if (!ReadyNativesOn()) return __imp__sub_82C50660(ctx, base);
  ::any360::host::rexglue::xdk::XAudioI3dl2Reverb(ctx, base, &__imp__sub_82C50660, ::any360::xdk::XAudioI3dl2Build::kC,
                                                  ::any360::xdk::VectorMultiplyAdd::kSplit);
}
SIMPSONS_BIND_READY_WITH(82C6E9A8, XAudioFill, 256)
SIMPSONS_BIND_READY_WITH(82C6E870, XAudioFill, 512)
SIMPSONS_BIND_READY_WITH(82C6EA10, XAudioFill, 1024)
SIMPSONS_BIND_READY_WITH(82C6E940, XAudioFill, 2048)
SIMPSONS_BIND_READY_WITH(82C6EA78, XAudioFill, 4096)
// D3DX's texture loader's zlib 1.1.4 inflate_fast and libpng 1.0.5 png_read_filter_row.
SIMPSONS_BIND_READY(82C16628, ZlibInflateFast)
SIMPSONS_BIND_READY(82BFA728, PngReadFilterRow)
// The C runtime's asin and atan2, the same code as Crackdown's (fn-handler, 2026-12-24; tools/xdk_crt.py does not find
// them): where this build keeps their tables.
namespace {
constexpr ::any360::xdk::CrtAsinBuild kAsinBuild{0x82CFA3D0};
constexpr ::any360::xdk::CrtAtan2Build kAtan2Build{0x82CFA300};
}  // namespace
SIMPSONS_BIND_READY_WITH(82A42810, CrtAsin, kAsinBuild)
SIMPSONS_BIND_READY_WITH(82A3E528, CrtAtan2, kAtan2Build)

// The command buffer's segments and the ring (SegmentEnd, SegmentClose, KickOff, AddCallsToPrimaryBuffer, the kick,
// BlockOnFence, BlockUntilIdle, the resource unlock, D3DVertexBuffer_Lock / _Unlock) are not bound: this title's
// runtime has only been read against them, never run with them (fn-handler 2026-12-23; its live hand patches,
// 8243CD88, 82457050 and 824578C0, are in functions no ring native replaces). Their self-test cases stay.
extern "C" void __imp__sub_82457210(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82457F50(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_8244EEA8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_8244EF78(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_82444BD8(PPCContext& __restrict ctx, uint8_t* base);

// Their cases of Any360's D3D self-test (on a copy of the device, against this title's own code).
ANY360_D3D_CASE(segment_end, "Segment end (PM4)", __imp__sub_82457210, state::SegmentEndCase<false>);
ANY360_D3D_CASE(segment_end_records, "Segment end (records)", __imp__sub_82457210, state::SegmentEndCase<true>);
ANY360_D3D_CASE(reserve, "RingAlloc", __imp__sub_82457F50,
                State<::any360::host::rexglue::xdk::d3d_state::Reserve, ::any360::host::rexglue::d3d::state::ReserveInputs>);
ANY360_D3D_CASE(end_vertices, "EndVertices", __imp__sub_8244CEA0, EndVertices<&sub_824605C0>);
ANY360_D3D_CASE(begin_viz_query, "BeginVizQuery", __imp__sub_8244EEA8,
                State<::any360::host::rexglue::xdk::d3d_state::BeginVizQuery, ::any360::host::rexglue::d3d::state::VizQueryInputs<false>>);
ANY360_D3D_CASE(end_viz_query, "EndVizQuery", __imp__sub_8244EF78,
                State<::any360::host::rexglue::xdk::d3d_state::EndVizQuery, ::any360::host::rexglue::d3d::state::VizQueryInputs<true>>);
ANY360_D3D_CASE(shader_constant_f4, "GpuBeginShaderConstantF4", __imp__sub_82444BD8,
                State<::any360::host::rexglue::xdk::d3d_state::GpuBeginShaderConstantF4, ::any360::host::rexglue::d3d::state::ShaderConstantF4Inputs>);

// The dirty words' upload (xdk::D3dDirtyWords, 8245E8C8) through the device's command cursor (+48 in this title's
// layout).
extern "C" void __imp__sub_8245E8C8(PPCContext& __restrict ctx, uint8_t* base);
ANY360_D3D_CASE(dirty_words, "dirty words", __imp__sub_8245E8C8, DirtyUpload<48, true>);

// The recording buffer's append (xdk::D3dBufferAppend, 824429B8): r3 the buffer {+0 data, +4 used, +8 capacity,
// +12 most used, +16 error}, r4 the source (0: nothing to copy), r5 the bytes. All of it in the case's scratch, the
// buffer, the destination and the source apart (the replacement declines overlaps): copies that fit, a capacity of 0
// (counting only), one exactly full, one a byte short (the error), no source; r3 compared. Mirror's Edge's case
// (its 6627568), on this title's function.
namespace any360::host::rexglue::d3d {
struct SimpsonsBufferAppend {
  static bool Native(PPCContext& ctx, uint8_t*) {
    uint32_t r3;
    if (!any360::xdk::D3dBufferAppend(SelfTestMemory(), ctx.r3.u32, ctx.r4.u32, ctx.r5.u32, r3)) return false;
    ctx.r3.u64 = r3;
    return true;
  }
  static void Setup(CallSetup& s, PPCContext& ctx) {
    std::mt19937_64& rng = *s.rng;
    const uint32_t buffer = s.scratch + 0x40 + 4 * uint32_t(rng() % 16);
    const uint32_t data = s.scratch + 0x1000 + uint32_t(rng() % 16);
    const uint32_t used = rng() % 4 == 0 ? 0 : uint32_t(rng() % 0x10000);
    uint32_t bytes = 0;
    switch (rng() % 4) {
      case 0: bytes = uint32_t(rng() % 16); break;
      case 1: bytes = uint32_t(rng() % 256); break;
      case 2: bytes = uint32_t(rng() % 4096); break;
      default: bytes = uint32_t(rng() % 0x8000); break;
    }
    uint32_t capacity = 0;
    switch (rng() % 6) {
      case 0: capacity = 0; break;
      case 1: capacity = used + bytes; break;
      case 2: capacity = used + bytes ? used + bytes - 1 : 0; break;
      case 3: capacity = uint32_t(rng() % 0x20000); break;
      default: capacity = 0x20000; break;
    }
    uint32_t most = 0;
    switch (rng() % 3) {
      case 0: most = used; break;
      case 1: most = used + bytes + uint32_t(rng() % 64); break;
      default: most = uint32_t(rng() % 0x20000); break;
    }
    Put32(s, buffer + 0, data);
    Put32(s, buffer + 4, used);
    Put32(s, buffer + 8, capacity);
    Put32(s, buffer + 12, most);
    Put32(s, buffer + 16, rng() % 2 ? 0 : uint32_t(rng()));
    ctx.r3.u64 = buffer;
    ctx.r4.u64 = rng() % 8 == 0 ? 0 : s.scratch + 0x20000 + uint32_t(rng() % 0x1000);
    ctx.r5.u64 = bytes;
  }
  static constexpr const char* (*Differs)(const PPCContext&, const PPCContext&) = nullptr;
};
}  // namespace any360::host::rexglue::d3d
extern "C" void __imp__sub_824429B8(PPCContext& __restrict ctx, uint8_t* base);
ANY360_D3D_CASE(buffer_append, "buffer append", __imp__sub_824429B8, SimpsonsBufferAppend);

#endif  // SIMPSONS_ANY360
