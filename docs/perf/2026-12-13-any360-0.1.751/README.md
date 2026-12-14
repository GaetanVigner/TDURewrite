# Any360 0.1.751, uncapped, 720p and 1440p (2026-12-13)

Test Drive Unlimited built from TDURewrite c8f24b5 (codegen per build directory, D3D layout header of Any360 0.1.735)
on Any360 0.1.751 ([41d6beb6](https://github.com/GaetanVigner/Any360/commit/41d6beb6)), the driving route of the
2026-11-27 benchmark, frame rate uncapped, 10 launches alternating 720p and 1440p (5 each) in one machine-lock slot
with nothing else running. Ryzen 7 7800X3D (all 16 logical processors), RTX 5070 Ti, present mode immediate. The game
window was parked off-screen (moved to -32000,-32000 without activation) during these launches; the 2026-11-27 runs had
it visible.

| | 720p (1280x720, scale 1) | 1440p (scale 2) |
|---|---:|---:|
| Average FPS | **138.9** | **81.0** |
| Median period | 137.7 | 80.6 |
| 10% low | 131.9 | 78.3 |
| 1% low | 114.9 | 74.6 |
| CPU (% of one logical processor) | 253 | 159 |
| GPU busy | 46% | 88% |
| Private memory | 2.86 GB mean, 2.89 GB max | 4.08 GB mean, 4.10 GB max |

At 720p, against the 2026-11-27 column (Any360 2f9a9d1, same route and resolution, window visible): average
115.0 -> 138.9 FPS (+21%), 1% low 101.2 -> 114.9 (+14%), memory 3.3 -> 2.9 GB. 0 errors in all 10 logs; every frame
presented.

## Variant

`--any360_gpu=true --any360_sys_groups=stateless,files,objects,threads,memory,xam,input,audio --any360_gpu_vblank_hz=1000
--vsync=false --any360_gpu_device=NVIDIA --any360_input_script=15:start,20:start,25:start,30:start,100:a,160:b,166:b,175:rt/90000`,
plus `--any360_gpu_scale=2` for 1440p. `ANY360_PRESENT_MODE=immediate`.

## Method

- `release-bench.ps1` (build with Invoke-Build + Assert-FreshBuild, then the launches), `tdulaunch.ps1` (machine lock
  -Lane AB with no core mask, so builds are suspended; each launch killed after 262 s; `-OffScreen`), `launch.txt`.
- `python -I tools/frame_lows.py runs-<res>.txt logs --after 185` (Any360 0.1.751): the periods logged 185 s or more
  after the log's first line (driving), Any360's diagnostics-off lines. Output: `frame_lows-720p.txt`,
  `frame_lows-1440p.txt`. CPU and GPU busy are the same tool's usage line.
- `logs/`: the full logs.
