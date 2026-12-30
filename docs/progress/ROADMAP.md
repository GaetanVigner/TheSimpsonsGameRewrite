# The Simpsons Game: roadmap

Generated on 2026-12-30 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

300 of 317 imports run on `any360::sys`; 17 do not yet.

| Group | Calls to switch | Opt-in | Ready in Any360 | In Any360, not bound | Missing in Any360 |
|---|---|---|---|---|---|
| xam | 4 | 0 | 0 | 0 | 4 |
| video | 13 | 0 | 0 | 13 | 0 |

<details><summary>xam: 4 calls</summary>

`NetDll_XNetGetConnectStatus` (stub) `NetDll_XNetRegisterKey` (stub) `NetDll_XNetSetOpt` (stub) `NetDll_XNetUnregisterKey` (stub)

</details>

<details><summary>video: 13 calls</summary>

`VdEnableDisableClockGating` (unbound) `VdGetCurrentDisplayGamma` (unbound) `VdGetCurrentDisplayInformation` (unbound) `VdIsHSIOTrainingSucceeded` (unbound) `VdPersistDisplay` (unbound) `VdQuerySystemCommandBuffer` (unbound) `VdQueryVideoFlags` (unbound) `VdQueryVideoMode` (unbound) `VdRetrainEDRAM` (unbound) `VdRetrainEDRAMWorker` (unbound) `VdSetDisplayMode` (unbound) `VdSetSystemCommandBuffer` (unbound) `XGetVideoMode` (unbound)

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: by default in a build with `SIMPSONS_ANY360_DIR` (`--any360_gpu=false` for ReXGlue's GPU); 60 FPS in gameplay and 30 on menus and loading screens (the game's own pacing), as with the runtime's GPU.

- Anti-aliasing: host MSAA smooths the game's data buffers along with its colours (false outlines), so the title runs without it (`--any360_gpu_msaa=1`); it needs MSAA that tells data from colour, or supersampling.
- src/ring_wait.cpp keeps its own GPU wait step (sub_82452018) for ReXGlue's GPU: it sleeps on the Xenos ring's progress when the graphics aren't on any360::gfx; deleted with --any360_gpu=false, after which Any360's D3dGpuWaitStep binds.

GPU features `any360::gfx` does not handle yet (1 of 286; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|
| texture formats | k_1_REVERSE |

## 3. Any360 as the host

Shared by every title (Any360's own roadmap); the title follows once they land.

| Any360 step | What | State |
|---|---|---|
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |

## 4. Library and middleware code

SDK code linked into the executable is not decompiled: Any360 provides the same service natively and the whole range goes.

| Library range | Functions | Instructions | Replaced | Verified in the sandbox | Left |
|---|---|---|---|---|---|
| XDK D3DX and XGraphics (shader compiler) | 10,871 | 676,089 | 2 | 0 | 10,869 |
| C runtime (CRT) | 1,091 | 54,874 | 24 | 0 | 1,067 |
| XDK audio (XAudio, XMA) | 1,430 | 54,273 | 7 | 0 | 1,423 |
| XDK D3D runtime | 1,636 | 53,387 | 86 | 0 | 1,550 |
| XDK Xbox Live and voice (XOnline, XHV) | 756 | 30,487 | 0 | 0 | 756 |
| XAPI (Win32 layer over the kernel and XAM) | 357 | 16,293 | 3 | 0 | 354 |
| kernel import thunks | 96 | 220 | 0 | 0 | 96 |
| library functions among the game code | 6 | 70 | 2 | 0 | 4 |

Third-party middleware the game links (physics, AI, scripting, video and the like) is neither the game's own code nor something Any360 provides. It is not rewritten function by function: it stays recompiled, or is replaced by the vendor's library for the target platform (or an open implementation) once the game's code around it is portable.

| Middleware | Functions | Instructions |
|---|---|---|
| Havok Physics | 6,789 | 281,117 |
| Lua | 883 | 34,174 |

## 5. Game code as portable C++

57,937 of 57,959 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| code 822xxxxx | 10,169 | 208,097 | 0 | 0 |
| code 829xxxxx | 9,606 | 319,997 | 4 | 0 |
| code 827xxxxx | 8,997 | 269,963 | 5 | 0 |
| code 823xxxxx | 8,299 | 263,241 | 2 | 0 |
| code 828xxxxx | 8,142 | 256,017 | 1 | 0 |
| code 826xxxxx | 4,742 | 120,507 | 10 | 0 |
| code 82Cxxxxx | 3,592 | 89,880 | 0 | 0 |
| code 82Axxxxx | 2,705 | 106,094 | 0 | 0 |
| code 824xxxxx | 945 | 51,037 | 0 | 0 |
| code 82Bxxxxx | 740 | 51,076 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).

## 6. This title

- Frame rates above 60: the game clock, physics and menus keep their speed; the camera does not yet (see known problems).
- Upstream's own roadmap stays valid on top: widescreen, controller prompts, restored content, mod support, Android.

## Known problems

- Above 60 FPS the camera (right stick) barely turns: the title's camera logic, not the input path (every other input is right).
- Loading screens and the heaviest scenes drop to 21-25 FPS: bound by the game's own CPU thread, not by the renderer (1-3 ms a frame).
- On some launches the menus and loading screens run at 22 FPS instead of 30 with the window shown (7 launches of 11; never minimized; levels keep 60): the renderer's thread waits in the presentation of each frame. Not looked into yet.
