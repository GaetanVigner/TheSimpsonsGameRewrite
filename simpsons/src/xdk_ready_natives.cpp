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

// The D3D runtime: the shaders set, the dirty constants' upload.
SIMPSONS_BIND_READY(82445278, D3dState<::any360::host::rexglue::xdk::d3d_state::SetShader<false>>)
SIMPSONS_BIND_READY(82445578, D3dState<::any360::host::rexglue::xdk::d3d_state::SetShader<true>>)
SIMPSONS_BIND_READY_WITH(8245E8C8, D3dDirtyWords, simpsons_d3d::kLayout.command_cursor)

#endif  // SIMPSONS_ANY360
