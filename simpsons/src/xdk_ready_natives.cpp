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

#include <mutex>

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

// Their cases of Any360's D3D self-test (on a copy of the device, against this title's own code).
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
