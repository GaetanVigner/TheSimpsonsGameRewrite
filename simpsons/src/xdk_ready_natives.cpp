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

namespace {

bool ReadyNativesOn() {
  static const bool on = [] {
    const bool enabled = REXCVAR_GET(simpsons_ready_natives);
    if (enabled) ::any360::host::rexglue::xdk::SetD3dLayout(simpsons_d3d::kLayout);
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
SIMPSONS_BIND_READY_DEVICE(82445278, D3dState<::any360::host::rexglue::xdk::d3d_state::SetShader<false>>)
SIMPSONS_BIND_READY_DEVICE(82445578, D3dState<::any360::host::rexglue::xdk::d3d_state::SetShader<true>>)
SIMPSONS_BIND_READY_WITH(8245E8C8, D3dDirtyWords, simpsons_d3d::kLayout.command_cursor)

// The command buffer's small writers (Any360's any360/xdk/d3d_buffer.h): RingAlloc, BeginVizQuery, EndVizQuery,
// GpuBeginShaderConstantF4. EndVertices (its tail call sub_824605C0) only in the self-test: not bound.
extern "C" void sub_824605C0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void __imp__sub_8244CEA0(PPCContext& __restrict ctx, uint8_t* base);
SIMPSONS_BIND_READY(82457F50, D3dState<::any360::host::rexglue::xdk::d3d_state::Reserve>)
SIMPSONS_BIND_READY(8244EEA8, D3dState<::any360::host::rexglue::xdk::d3d_state::BeginVizQuery>)
SIMPSONS_BIND_READY(8244EF78, D3dState<::any360::host::rexglue::xdk::d3d_state::EndVizQuery>)
SIMPSONS_BIND_READY(82444BD8, D3dState<::any360::host::rexglue::xdk::d3d_state::GpuBeginShaderConstantF4>)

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
