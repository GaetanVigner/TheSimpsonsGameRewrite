# Any360 0.1.751, 2026-12-13

The Simpsons Game on Any360 0.1.751 (`41d6beb6`), built from this repository at `7a8ef658`, five launches at the
benchmark column's settings and five at 2560x1440. All eight `any360::sys` groups, `any360::gfx`, the `any360::xdk`
natives; the same input script as the 2026-11-26 column (`tools/any360-route.txt`: menus, the opening cinematic,
then the first level, Start every 60 s).

- Machine: RTX 5070 Ti, 420 s a launch, fresh user data, all 16 logical processors (`--any360_cpu_affinity=0xFFFF`),
  window minimized.
- Uncapped: `--vsync=false --frame_rate=0 --menu_frame_rate=0`, `--any360_gpu_vblank_hz=1000`,
  `ANY360_PRESENT_MODE=immediate` (`tools/any360-ab.ps1 -Fresh -Uncapped`).
- Measured: the periods logged 150 s or more after launch (the level), `tools/frame_lows.py --after 150` (Any360).

Files:

- `ab-output-scale1.txt`, `ab-output-1440p.txt`: the launch script's output.
- `runs-scale1.txt`, `runs-1440p.txt`: the measured launches.
- `logs/`: the ten launches' logs whole.
- `frame_lows-scale1.txt`, `frame_lows-1440p.txt`: `python -I tools/frame_lows.py runs-<x>.txt logs --after 150`.

Result (steady periods, means over launches):

| | 1280x720 (1x) | 2560x1440 (2x) |
|---|---|---|
| FPS | 806.3 (median 793.6) | 477.0 (median 477.6) |
| 10% low | 726.9 | 465.1 |
| 1% low | 500.5 | 407.2 |
| CPU, % of one core | 252 | 151 |
| GPU | 51% | 99% |
| Private memory | 2495 MB | 2676 MB |

Against the 2026-11-26 column (Any360 `2f9a9d1`, the same route and settings): average FPS 806.3 against 815.7,
10% low 726.9 against 725.9, 1% low 500.5 against 598.0, memory 2495 MB against 2800 MB.

Screenshots of the 2560x1440 launches against the v2026.11.26 build at the same moments (140, 200, 260 and 330 s):
the same number of distinct colours and luminance levels over the whole frame and over the sky, centre and floor
bands (within 0.6%): no banding.
