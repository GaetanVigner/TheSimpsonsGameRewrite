<!-- title_readme:icon begin e36a3b96 -->
<img src="docs/icon.png" alt="The Simpsons Game icon" width="128" height="128" align="right"/>

<!-- title_readme:icon end -->
<!-- title_readme:header begin c3e775e2 -->
# The Simpsons Game (Xbox 360) — native PC recompilation (static recomp) on Any360

**The Simpsons Game on PC, as native code.** This is an Xbox 360 recompilation: the game's PowerPC executable is statically recompiled (a recomp, not an emulator) into a native PC port, then moved step by step onto [Any360](https://github.com/GaetanVigner/Any360), native Xbox 360 system calls and a Vulkan renderer, for Windows desktops, Linux and the Steam Deck. Unlike an Xbox 360 decompilation, the original game code runs from the first day. It follows [YesterMester's port](https://github.com/YesterMester/TheSimpsonsGameRecomp) (v0.0.6.5, for Linux, Steam Deck and Windows) and takes it one step further: off the Xbox 360 emulation layers, until nothing of the console or of the ReXGlue runtime is left under the game.

<!-- title_readme:header end -->
<!-- title_readme:badges begin c4c9e962 -->
[![Latest release](https://img.shields.io/github/v/release/GaetanVigner/TheSimpsonsGameRewrite?label=release)](https://github.com/GaetanVigner/TheSimpsonsGameRewrite/releases/latest) [![Any360](https://img.shields.io/badge/Any360-0.1.1073-blue)](https://github.com/GaetanVigner/Any360) ![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey) [![Listed on PlayPorted](https://playported.com/badge.svg)](https://playported.com/ports/3803-the-simpsons-game/)

<!-- title_readme:badges end -->
<!-- title_readme:screenshots begin 91c4a781 -->
## Screenshots

<p align="center">
<img src="docs/coop-any360.jpg" width="49%" alt="The Simpsons Game Xbox 360 recompiled PC screenshot – Bart and Homer in split-screen co-op"/>
<img src="docs/screenshots/land-of-chocolate-1440p.jpg" width="49%" alt="The Simpsons Game Xbox 360 recompiled PC screenshot – Homer in the Land of Chocolate at 2560x1440, Vulkan"/>
</p>

Drawn by Any360's Vulkan renderer from our own runs of the recompiled game.

<!-- title_readme:screenshots end -->
<!-- title_readme:play begin c167c0db -->
## Play it

1. Download the latest release: [https://github.com/GaetanVigner/TheSimpsonsGameRewrite/releases/latest](https://github.com/GaetanVigner/TheSimpsonsGameRewrite/releases/latest) (Windows x64; no game data in it).
2. Dump your own copy of the game (see below) next to the executable, in `game\`.
3. Launch it through [Any360Launcher](https://github.com/GaetanVigner/Any360Launcher), which finds your games, sets the options (resolution scale, frame rate, anti-aliasing, controls) and starts the port; or run the executable directly.

**No game data and no game binaries are here.** You need your own copy of the Xbox 360 game; the game runs only with data installed from an ISO of your own disc.

<!-- title_readme:play end -->
<!-- title_readme:benchmark begin c91fdf18 -->
## Benchmark

Frame rate uncapped, the same route every launch (tools/any360-route.txt: menus, the opening cinematic, then the first level, Start every 60 s; 420 s a launch, the periods from 150 s on); RTX 5070 Ti, all 16 logical processors, Windows. Each column is one Any360 version, newest on the right; older columns are kept as measured. The lows are the frame rates of the 90th and 99th percentile frame times: the stutter an average hides.

| | Any360 2f9a9d1 (2026-11-26) | Any360 0.1.751 (2026-12-13) |
|---|---:|---:|
| Average FPS | 815.7 | **806.3** |
| Median FPS | 809.2 | **793.6** |
| 10% low FPS | 725.9 | **726.9** |
| 1% low FPS | 598.0 | **500.5** |
| CPU (% of one core) | – | **252%** |
| GPU busy | – | **51%** |
| Private memory | 2.7 GB | **2.4 GB** |
| Render resolution | 1280x720 (1x) | **1280x720 (1x)** |
| Launches | 5 | **5** |
| Raw runs | [logs](docs/perf/archive/2026-11-26-any360-vs-rexglue/README.md) | [logs](docs/perf/archive/2026-12-13-any360-0.1.751/README.md) |

- Any360 2f9a9d1: the same launches against ReXGlue's own runtime and GPU: 727.3 FPS (median 731.9), 10% low 659.7, 1% low 404.4, 1.66 GB
- Any360 0.1.751: at 2560x1440 (2x), 5 more launches: 477.0 FPS (median 477.6), 10% low 465.1, 1% low 407.2, CPU 151% of a core, GPU 99%, 2.61 GB

<!-- title_readme:benchmark end -->
<!-- title_readme:progress begin 0d460403 -->
## Progress

<!-- title_readme:progress end -->
<!-- progress:begin -->
[![The Simpsons Game: rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 300 of 317 on `any360::sys`, 13 more in Any360 but not bound yet (ReXGlue answers them), 4 stubs |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 285 of 286 Xbox 360 GPU features |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 22 of 57,959 functions rewritten in C++ (0.04%) |

Updated 2026-12-30, built and tested with Any360 0.1.1529 (0648ae22). Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

<!-- title_readme:stages begin e5462cad -->
The game's PowerPC executable is translated ahead of time into C++ ([ReXGlue](https://github.com/rexglue/rexglue-sdk)) and compiled for the PC, so the game's own code runs directly on the processor. Under it, something has to stand in for the console: its system calls, its GPU, the libraries the game was linked with. In a recompilation port that is an emulation layer. Here it is replaced piece by piece by native code, and the game's own functions are then rewritten in C++, each proven against the original, until the result is an ordinary portable program.

| Step | What runs under the game | State here |
|---|---|---|
| Recompiled | ReXGlue's runtime: emulated kernel, emulated GPU | the whole game plays, as upstream's port does |
| System calls | `any360::sys`, native implementations of the Xbox 360 system calls | all eight groups, by default in a build with `SIMPSONS_ANY360_DIR` (`--any360_sys_groups=none` for ReXGlue's kernel); levels, saves, sound and gamepad checked in game |
| Graphics | `any360::gfx`, a Vulkan renderer fed by the game's own draw commands | by default in a build with `SIMPSONS_ANY360_DIR` (`--any360_gpu=false` for ReXGlue's GPU); 60 FPS in gameplay and 30 on menus and loading screens (the game's own pacing), as with the runtime's GPU |
| Library functions | `any360::xdk`, host versions of the XDK functions linked into the game | 90 functions bound in the port and on by default (`--simpsons_ready_natives=false` runs the game's own): the D3D runtime's render state, sampler and shader setters, viewport and scissor, command buffer writers, DrawVerticesUP, the resource and vertex buffer locks, LinkShaders and PatchVertexFetches, the C runtime's string and math functions, XAudio's mix; each proven in this game, by its own D3D self-test case (86 cases, 0 different), the in-game verify (73 M calls compared, 0 different) or, for the two locks, Any360's check against the game's own code (256 calls each, 0 different), on Any360 0.1.1512 (the locks' check on 0.1.1476, PatchVertexFetches' self-test on 0.1.1529). The natives no run has called yet stay behind `--simpsons_unproven_natives=true` |
| Game code | C++ rewritten function by function, checked against the recompiled original | the first functions replaced by host code (the count is in the table above) |

Every system call, module and function, and what is missing in order: [docs/progress/PROGRESS.md](docs/progress/PROGRESS.md), [docs/progress/ROADMAP.md](docs/progress/ROADMAP.md).

<!-- title_readme:stages end -->
<!-- title_readme:built-on begin 077c3f15 -->
## Built on

- **[Any360](https://github.com/GaetanVigner/Any360)**, the runtime: a system layer, a Vulkan renderer and a library of native functions written once for every Xbox 360 game, with the tools that measure how much of a game runs on them. A game is a test bench for it, not its target: what one game needed is there for the next.
  - **`any360::sys`**: the console's system calls (files, threads, memory, profile and saves, audio with a native XMA decoder, input), each tested against the reference runtime.
  - **`any360::gfx`**: the Xbox 360 GPU's command stream drawn by a Vulkan renderer (resolution scale, host anti-aliasing, frame rates above the console's).
  - **`any360::xdk`**: the functions games link from the XDK, each with a reference model, unit tests and a benchmark, compared with the game's own code in game before it is bound.
- **[Any360Launcher](https://github.com/GaetanVigner/Any360Launcher)**, the launcher: one place to find, configure and start every Any360 game.

The other Xbox 360 games recompiled on Any360, each with the same report:

- [Crackdown](https://github.com/GaetanVigner/CrackdownRewrite)
- [The Simpsons Game](https://github.com/GaetanVigner/TheSimpsonsGameRewrite) (this repository)
- [Test Drive Unlimited](https://github.com/GaetanVigner/TDURewrite)
- [Call of Duty: Black Ops](https://github.com/GaetanVigner/CoDBoRewrite)
- [Mirror's Edge](https://github.com/GaetanVigner/MirrorsEdgeRewrite)
- [WWE SmackDown vs. Raw 2009](https://github.com/GaetanVigner/SvR2009Rewrite)
- [Split/Second](https://github.com/GaetanVigner/SplitSecondRewrite)
- [Far Cry 3](https://github.com/GaetanVigner/FarCry3Rewrite)
- [Forza Motorsport 2](https://github.com/GaetanVigner/Forza2Rewrite)
- [Fable II](https://github.com/GaetanVigner/Fable2Rewrite)
- [Grand Theft Auto IV](https://github.com/GaetanVigner/GTA4Rewrite)
- [Burnout Paradise](https://github.com/GaetanVigner/BurnoutParadiseRewrite)

How Any360 is designed and how far it is: [the project page](https://github.com/GaetanVigner/Any360), [its progress](https://github.com/GaetanVigner/Any360/blob/main/docs/progress.svg), [the rule native functions follow](https://github.com/GaetanVigner/Any360/blob/main/docs/NATIVE_FUNCTIONS.md).

<!-- title_readme:built-on end -->
## What still runs on ReXGlue

- 13 video calls of the 317 imports: `any360::sys` has them, but no binding include binds them yet, so the reference runtime still answers: VdEnableDisableClockGating, VdGetCurrentDisplayGamma, VdGetCurrentDisplayInformation, VdIsHSIOTrainingSucceeded, VdPersistDisplay, VdQuerySystemCommandBuffer, VdQueryVideoFlags, VdQueryVideoMode, VdRetrainEDRAM, VdRetrainEDRAMWorker, VdSetDisplayMode, VdSetSystemCommandBuffer, XGetVideoMode.
- The runtime's base: the recompiled code's context and memory, startup, logging and settings.
- Everything, when launched with `--any360_gpu=false --any360_sys_groups=none`.

<!-- title_readme:running begin 3348666f -->
## Running it

Build with an Any360 checkout: the game then runs on Any360 by default, its system calls on `any360::sys` and its graphics on `any360::gfx` (`--any360_gpu=false --any360_sys_groups=none` runs ReXGlue's runtime instead; without an Any360 checkout the build is upstream's):

```
cmake --preset win-amd64-relwithdebinfo -DSIMPSONS_ANY360_DIR=<an Any360 checkout>
simpsons.exe
```

The whole game plays on Any360: levels, saves, sound, gamepad, split-screen co-op. The library functions run on `any360::xdk` by default in such a build (`--any360_xdk_natives=false` runs the game's own; `--any360_xdk_verify=true` runs both on every call and compares them).

`--any360_fps_overlay=true` draws Any360's frame counter over the top-left corner of the picture (frames per second, frame time and the slowest of the last half second, median and 10% / 1% lows of the last 512 frames, GPU time a frame): the same for every game on `any360::gfx`, off by default and free when off. The Any360Launcher's Video options switch it on. In game, Any360's keys: F2 shows or hides it, F5 saves a screenshot, F6 profiles every thread, F8 records a GPU capture (docs/GFX.md in Any360).

<!-- title_readme:running end -->
<!-- title_readme:building begin 8b5e03b3 -->
## Building it yourself

As upstream's port, on Linux and Windows: [docs/LEGACY_README.md](docs/LEGACY_README.md) has upstream's page (requirements, installation from your ISO, configuration, building from source, known issues).

<!-- title_readme:building end -->
<!-- title_readme:fork begin da39a3ee -->
<!-- title_readme:fork end -->
<!-- title_readme:credits begin ce737877 -->
## Credits

- *The Simpsons Game* by EA Redwood Shores, published by Electronic Arts (2007).
- [YesterMester/TheSimpsonsGameRecomp](https://github.com/YesterMester/TheSimpsonsGameRecomp), the port this repository follows, and its contributors (tronuo, frankyfife, Gabry179, awemancba, anasalialamgir; their work is listed in [docs/LEGACY_README.md](docs/LEGACY_README.md)).
- [Xenia](https://xenia.jp), the Xbox 360 emulator research project the runtime is built on; the ReXGlue SDK by Tom Clay; [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) by hedge-dev and contributors.
- [Any360](https://github.com/GaetanVigner/Any360) for the system layer, the renderer and the native library functions.

<!-- title_readme:credits end -->
<!-- title_readme:legal begin 3ab2fd04 -->
## Legal and licence

*The Simpsons Game* is © 2007 Electronic Arts Inc. *The Simpsons* and all related characters and trademarks belong to their respective owners. An unofficial, non-commercial fan project, not affiliated with, endorsed by or sponsored by Electronic Arts, Fox, Microsoft or any other rights holder. The repository contains no game assets; the code in `simpsons/generated` is produced by recompiling the game's executable code and does not contain the game's data.

License: [GNU General Public License v3.0](LICENSE) for the project's own code. The ReXGlue SDK in `tools/rexglue-sdk` is under the BSD 3-Clause License, as is the Xenia code it derives from; XenonRecomp in `tools/XenonRecomp` is under the MIT License.

No game data, no game binaries and no keys are in this repository or its releases: you need your own copy of the game.

AI tools (Claude Code) are used for code analysis, development, testing and documentation of this rewrite; changes are directed and tested by the maintainer.

<!-- title_readme:legal end -->