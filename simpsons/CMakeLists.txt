# simpsons - ReXGlue Recompiled Project
#
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
project(simpsons LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(generated/rexglue.cmake)

# Pass-through instrumentation of the guest draw-submission functions (see
# src/draw_telemetry.cpp) is always compiled in and gated at RUNTIME by the
# `draw_telemetry` cvar, which defaults off. It used to be a build option, but
# that made a measurement session require a full rebuild of the 82k recompiled
# functions on the player's machine -- and worse, `option()` writes a CACHE
# entry, so flipping the default could not override the OFF already sitting in
# an existing build directory: the build would silently produce a
# telemetry-free binary that looked correct. With the hooks always present,
# turning the cvar off costs one relaxed atomic load and a branch per draw.
set(SIMPSONS_SOURCES
    src/main.cpp
    src/audio.cpp
    src/crt_native.cpp
    src/xdk_ready_natives.cpp
    src/draw_telemetry.cpp
    src/eye_shading.cpp
    src/frame_pacing.cpp
    src/freecam.cpp
    src/camera_stick.cpp
    src/game_clock.cpp
    src/ink_outlines.cpp
    src/physics_step.cpp
    src/ring_wait.cpp
    src/subtitles.cpp
    src/tick_count.cpp
)

if(WIN32)
    add_executable(simpsons WIN32 ${SIMPSONS_SOURCES})
else()
    add_executable(simpsons ${SIMPSONS_SOURCES})
endif()

rexglue_setup_target(simpsons)

# Test branch any360-graphics-test: the GPU through Any360 (any360::sys + any360::gfx) behind the any360_gpu
# setting (src/any360_graphics.cpp), when SIMPSONS_ANY360_DIR names an Any360 checkout
# (github.com/GaetanVigner/Any360). Its layers are built with this toolchain against the in-tree SDK's headers.
set(SIMPSONS_ANY360_DIR "" CACHE PATH "Any360 checkout (empty: the runtime's GPU only)")
if(SIMPSONS_ANY360_DIR)
    set(ANY360_REFERENCE_SDK "${REXSDK_DIR}" CACHE PATH "ReXGlue SDK Any360 builds against" FORCE)
    add_subdirectory("${SIMPSONS_ANY360_DIR}/layer/sys" any360 EXCLUDE_FROM_ALL)
    # The in-tree SDK is a set of targets, not an install: its runtime brings the headers and their dependencies
    # (fmt, spdlog) and the import library the binding calls into.
    target_link_libraries(any360_sys_ppc PUBLIC rex::runtime)
    target_sources(simpsons PRIVATE src/any360_graphics.cpp src/any360_system.cpp src/glyph_adapter.cpp)
    # The pad prompts on Any360's glyph sets (src/glyph_adapter.cpp): the sets copied beside the executable.
    any360_copy_glyphs(simpsons)
    target_compile_definitions(simpsons PRIVATE SIMPSONS_ANY360=1)
    target_link_libraries(simpsons PRIVATE any360_host_rexglue)
    # The C runtime functions Any360 has natives for, found in the generated code by their instructions (Any360's
    # tools/xdk_crt.py) and bound at build time; those under any360_xdk_unchecked run their own code until checked.
    any360_bind_xdk_crt(simpsons "${CMAKE_CURRENT_SOURCE_DIR}/generated/default")
    # The D3D device layout of this title's runtime (simpsons_d3d::kLayout, d3d_layout.h), written by the build from
    # Any360's titles/simpsons/d3d_layout.json and checked against the generated code.
    any360_d3d_layout(simpsons simpsons "${CMAKE_CURRENT_SOURCE_DIR}/generated/default")
    # This SDK's runtime exports parts of rex::graphics::SpirvShaderTranslator, which Any360 vendors under the same
    # name (layer/gfx/third_party/xenos_shader): the vendored library goes ahead of the runtime's import library on
    # the link line, so Any360's code gets its own copy instead of a duplicate.
    target_link_options(simpsons PRIVATE "$<TARGET_LINKER_FILE:any360_xenos_shader>")
endif()

# draw_telemetry.cpp calls fmt directly; the prebuilt SDK exposes fmt headers
# transitively, but REXSDK_DIR (add_subdirectory) builds -- what CI uses --
# need the explicit link for the target to see fmt's usage requirements.
if(TARGET fmt::fmt)
    target_link_libraries(simpsons PRIVATE fmt::fmt)
endif()

# The generated translation units are where nearly all guest CPU time goes,
# but CMake's stock RelWithDebInfo only compiles them at -O2, and local builds
# never got the -march=x86-64-v3 that CI already ships in every release
# (build.yml/release.yml pass it on the command line). Apply both directly on
# the target so every build gets them: target_compile_options land after the
# per-config flags on the compile line, so -O3 wins over the default -O2.
# x86-64-v3 (AVX2/BMI2/FMA, Haswell/Zen1+) matches what releases already
# require, so this adds no new hardware exposure. Releases also ship an
# x86-64-v2 build for older CPUs (release.yml sets SIMPSONS_X86_MARCH).
set(SIMPSONS_X86_MARCH "x86-64-v3" CACHE STRING
    "x86-64 microarchitecture level to compile the game for (x86-64-v3 or x86-64-v2)")
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU"
   AND CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64")
    target_compile_options(simpsons PRIVATE
        $<$<CONFIG:RelWithDebInfo,Release>:-O3>
        -march=${SIMPSONS_X86_MARCH}
    )
endif()

# Windows POSIX shims for the few generated TUs that reference <sys/mman.h>
# (mprotect, neutered/no-op) and <unistd.h> (usleep). Scoped to this target.
if(WIN32)
    target_include_directories(simpsons PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/compat_win)
endif()

# Linux: the runtime's shared libraries (built by the in-tree SDK into tools/rexglue-sdk/out/<platform>) next to the
# executable, whose RUNPATH is $ORIGIN. Windows stages its DLLs in rexglue_configure_target.
if(NOT WIN32)
    foreach(_rex_lib rexruntime TracyClient SPIRV-Tools-shared)
        if(TARGET ${_rex_lib})
            add_custom_command(TARGET simpsons POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:${_rex_lib}> $<TARGET_FILE_DIR:simpsons>
                VERBATIM)
        endif()
    endforeach()
endif()
