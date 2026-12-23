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

// The title's functions the natives below call: the window scissor's packets (the scissor and viewport setters' bl),
// BeginVertices and the CRT's memcpy (DrawVerticesUP's), and what D3DResource_Release calls on a resource whose count
// reached 0.
extern "C" void sub_82439C20(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_8244C450(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82441050(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82A3CD80(PPCContext& __restrict ctx, uint8_t* base);

namespace {

bool ReadyNativesOn() {
  static const bool on = [] {
    const bool enabled = REXCVAR_GET(simpsons_ready_natives);
    if (enabled) {
      ::any360::host::rexglue::xdk::SetD3dLayout(simpsons_d3d::kLayout);
      namespace xs = ::any360::host::rexglue::xdk::d3d_state;
      xs::g_scissor_packets = &sub_82439C20;
      xs::g_begin_vertices = &sub_8244C450;
      xs::g_vertex_copy = &sub_82A3CD80;
      ::any360::host::rexglue::d3d_draw::g_runtime.destroy_resource = &sub_82441050;
    }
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
// SetShader (82445278 vertex, 82445578 pixel) stays unbound: its shader program writes the fetch constants from the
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
SIMPSONS_BIND_READY(8243C768, D3dState<xs::SetVertexDeclaration>)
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

// Any360's d3d_draw.h handlers. The resources' reference counts fit this title's code (fn-handler's comparison of
// 2026-12-23; Release destroys through sub_82441050). LinkShaders 8245F560 (arguments in r4-r7), the window scissor's
// packets 82439C20 (tests another bit) and the fetch constants 8245EB08 (wait for the layout fix) stay unbound.
#define SIMPSONS_BIND_READY_D3D(address, handler)                                                          \
  extern "C" void __imp__sub_##address(PPCContext& __restrict ctx, uint8_t* base);                         \
  extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base) {                               \
    if (!ReadyNativesOn()) return __imp__sub_##address(ctx, base);                                         \
    ::any360::host::rexglue::d3d_draw::handler(ctx, base, &__imp__sub_##address);                          \
  }
SIMPSONS_BIND_READY_D3D(82441690, ResourceAddRefOrOriginal)
SIMPSONS_BIND_READY_D3D(82441708, ResourceReleaseOrOriginal)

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

// The command buffer's segments and the ring (Any360's d3d_draw.h, D6 on this title's layout), behind
// simpsons_ring_natives as well: SegmentEnd (sub_82457210), SegmentClose (sub_82457B40), KickOff (sub_824572F8,
// Any360's SegmentSubmit), AddCallsToPrimaryBuffer (sub_82456E68, Any360's RingSubmit: the segment handed to the
// command processor directly), the kick (RingMakeSpace, sub_82457CC8), BlockOnFence (sub_824574B8),
// BlockUntilIdle (sub_82458080), the resource unlock (sub_82441470) and D3DVertexBuffer_Lock / _Unlock
// (sub_824418A0, its resource lock Any360's ResourceLock / sub_824419A0). LockCpu (sub_82441238) called directly
// runs the title's code.
REXCVAR_DEFINE_BOOL(simpsons_ring_natives, false, "Any360",
                    "With simpsons_ready_natives: the command buffer's segments, the ring's submit, the GPU waits and "
                    "the resource locks run natively");
extern "C" void sub_82456E68(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_824572F8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_824578C0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82457050(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82456D60(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82457B40(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_824574B8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82457CC8(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82451DE0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82452018(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_82451E10(PPCContext& __restrict ctx, uint8_t* base);
namespace {
bool RingNativesOn() {
  static const bool on = [] {
    if (!ReadyNativesOn() || !REXCVAR_GET(simpsons_ring_natives)) return false;
    ::any360::host::rexglue::d3d_draw::Runtime& rt = ::any360::host::rexglue::d3d_draw::g_runtime;
    rt.ring_submit = &sub_82456E68;
    rt.segment_submit = &sub_824572F8;
    rt.segment_room = &sub_824578C0;
    rt.pending_segment = &sub_82457050;
    rt.allocate = &sub_82456D60;
    rt.segment_close = &sub_82457B40;
    rt.block_on_fence = &sub_824574B8;
    rt.make_room = &sub_82457CC8;
    rt.wait_begin = &sub_82451DE0;
    rt.wait_step = &sub_82452018;
    rt.wait_end = &sub_82451E10;
    rt.kick_wait_switch = 0x82D51550u;
    rt.device_slot = 0x82000710u;
    return true;
  }();
  return on;
}
// simpsons_ring_bench: each outermost call of these runs Any360's natives or the title's code, the side drawn at
// random, and the calls it makes to them run on the same side; each call's time (TSC cycles, the bookkeeping of
// the calls inside it taken out) goes to its function's side under its caller (the bench function it runs inside, or
// none). Every 4096 calls of one, ring_bench.txt (in the working directory) gets each function's calls and, for each
// caller it ran under on both sides, the median ns on each side.
REXCVAR_DEFINE_BOOL(simpsons_ring_bench, false, "Any360",
                    "With simpsons_ring_natives: time the ring natives against the title's code, side drawn per call");
constexpr int kRingFunctions = 11;
struct RingBench {
  const char* name;
  std::mutex mutex;
  uint64_t calls = 0;
  std::vector<uint32_t> cycles[kRingFunctions + 1][2];
};
RingBench g_ring_bench[kRingFunctions] = {{"SegmentEnd"}, {"SegmentClose"},  {"KickOff"},       {"AddCallsToPrimaryBuffer"},
                             {"RingMakeSpace"}, {"BlockOnFence"}, {"BlockUntilIdle"}, {"LockCpu"},
                             {"ResourceUnlock"}, {"D3DVertexBuffer_Lock"}, {"D3DVertexBuffer_Unlock"}};
std::mutex g_ring_clock_mutex;
uint64_t g_ring_tsc0 = 0;
std::chrono::steady_clock::time_point g_ring_time0;
thread_local int t_ring_depth = 0;
thread_local int t_ring_side = 0;
thread_local int t_ring_parent = kRingFunctions;
thread_local uint64_t t_ring_overhead = 0;
thread_local uint64_t t_ring_random = 0x9E3779B97F4A7C15ull;
void WriteRingBench() {
  double ns_per_cycle;
  {
    std::lock_guard<std::mutex> lock(g_ring_clock_mutex);
    const double ns = double(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() -
                                                                                 g_ring_time0).count());
    ns_per_cycle = ns / double(__rdtsc() - g_ring_tsc0);
  }
  FILE* f = std::fopen("ring_bench.tmp", "w");
  if (!f) return;
  std::fprintf(f, "TSC %.3f GHz\n", 1.0 / ns_per_cycle);
  for (RingBench& b : g_ring_bench) {
    std::lock_guard<std::mutex> lock(b.mutex);
    std::fprintf(f, "%-24s %8llu calls\n", b.name, static_cast<unsigned long long>(b.calls));
    for (int parent = 0; parent <= kRingFunctions; ++parent) {
      const std::vector<uint32_t>* sides = b.cycles[parent];
      if (sides[0].empty() && sides[1].empty()) continue;
      const char* caller = parent == kRingFunctions ? "(none)" : g_ring_bench[parent].name;
      if (sides[0].empty() || sides[1].empty()) {
        std::fprintf(f, "  under %-24s original %zu calls, Any360 %zu calls (one side only)\n", caller,
                     sides[0].size(), sides[1].size());
        continue;
      }
      double median[2];
      for (int side = 0; side < 2; ++side) {
        std::vector<uint32_t> v = sides[side];
        std::nth_element(v.begin(), v.begin() + v.size() / 2, v.end());
        median[side] = v[v.size() / 2] * ns_per_cycle;
      }
      std::fprintf(f, "  under %-24s original %zu calls median %.1f ns, Any360 %zu calls median %.1f ns (%.2fx)\n",
                   caller, sides[0].size(), median[0], sides[1].size(), median[1], median[0] / median[1]);
    }
  }
  std::fclose(f);
  std::remove("ring_bench.txt");
  std::rename("ring_bench.tmp", "ring_bench.txt");
}
template <int kIndex>
void RingCall(PPCContext& ctx, uint8_t* base, ::any360::host::rexglue::GuestFunction original,
              void (*handler)(PPCContext&, uint8_t*, ::any360::host::rexglue::GuestFunction)) {
  static const bool bench = REXCVAR_GET(simpsons_ring_bench);
  if (!bench) return handler(ctx, base, original);
  const uint64_t t0 = __rdtsc();
  {
    static std::once_flag once;
    std::call_once(once, [] {
      std::lock_guard<std::mutex> lock(g_ring_clock_mutex);
      g_ring_time0 = std::chrono::steady_clock::now();
      g_ring_tsc0 = __rdtsc();
    });
  }
  if (t_ring_depth == 0) {
    t_ring_random ^= t_ring_random << 13;
    t_ring_random ^= t_ring_random >> 7;
    t_ring_random ^= t_ring_random << 17;
    t_ring_side = int(t_ring_random >> 63);
  }
  const int side = t_ring_side, parent = t_ring_parent;
  const uint64_t overhead0 = t_ring_overhead;
  ++t_ring_depth;
  t_ring_parent = kIndex;
  const uint64_t t1 = __rdtsc();
  side ? handler(ctx, base, original) : original(ctx, base);
  const uint64_t t2 = __rdtsc();
  t_ring_parent = parent;
  --t_ring_depth;
  const uint64_t cycles = (t2 - t1) - (t_ring_overhead - overhead0);
  RingBench& b = g_ring_bench[kIndex];
  uint64_t call;
  {
    std::lock_guard<std::mutex> lock(b.mutex);
    call = b.calls++;
    std::vector<uint32_t>& v = b.cycles[parent][side];
    if (v.size() < (1u << 18)) v.push_back(uint32_t(std::min<uint64_t>(cycles, 0xFFFFFFFF)));
  }
  if ((call & 4095) == 4095) WriteRingBench();
  t_ring_overhead += (t1 - t0) + (__rdtsc() - t2);
}
}  // namespace
#define SIMPSONS_BIND_RING(address, index, handler)                                                        \
  extern "C" void __imp__sub_##address(PPCContext& __restrict ctx, uint8_t* base);                         \
  extern "C" void sub_##address(PPCContext& __restrict ctx, uint8_t* base) {                               \
    if (!RingNativesOn()) return __imp__sub_##address(ctx, base);                                          \
    RingCall<index>(ctx, base, &__imp__sub_##address, &::any360::host::rexglue::d3d_draw::handler);        \
  }
SIMPSONS_BIND_RING(82457210, 0, SegmentEndOrOriginal)
SIMPSONS_BIND_RING(82457B40, 1, SegmentCloseOrOriginal)
SIMPSONS_BIND_RING(824572F8, 2, SegmentSubmitOrOriginal)
SIMPSONS_BIND_RING(82456E68, 3, RingSubmitOrOriginal)
SIMPSONS_BIND_RING(82457CC8, 4, KickOrOriginal)
SIMPSONS_BIND_RING(824574B8, 5, BlockOnFenceOrOriginal)
SIMPSONS_BIND_RING(82458080, 6, BlockUntilIdleOrOriginal)
SIMPSONS_BIND_RING(82441470, 8, ResourceUnlockOrOriginal)
SIMPSONS_BIND_RING(824418A0, 9, VertexBufferLockOrOriginal)
SIMPSONS_BIND_RING(824419A0, 10, VertexBufferUnlockOrOriginal)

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

#endif  // SIMPSONS_ANY360
