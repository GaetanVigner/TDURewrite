<!-- title_readme:icon begin 7a44b988 -->
<img src="docs/icon.png" alt="Test Drive Unlimited icon" width="128" height="128" align="right"/>

<!-- title_readme:icon end -->
<!-- title_readme:header begin b894d546 -->
# Test Drive Unlimited (Xbox 360) — native PC recompilation (static recomp) on Any360

**Test Drive Unlimited on PC, as native code.** This is an Xbox 360 recompilation: the game's PowerPC executable is statically recompiled (a recomp, not an emulator) into a native PC port, then moved step by step onto [Any360](https://github.com/GaetanVigner/Any360), native Xbox 360 system calls and a Vulkan renderer, for Windows desktops, Linux and the Steam Deck. Unlike an Xbox 360 decompilation, the original game code runs from the first day. It starts as a recompilation of the Xbox 360 version with ReXGlue v0.10.0, then moves off the emulation layers. **Status: alpha.** It boots, plays its intro videos, loads a save and drives on Oahu with sound and gamepad, its library natives checked in game at 0 different (Any360 0.1.1439, 2026-12-25); the whole game has not been played through, and sound and rumble are still to check by ear and hand.

<!-- title_readme:header end -->
<!-- title_readme:badges begin e65f166d -->
[![Latest release](https://img.shields.io/github/v/release/GaetanVigner/TDURewrite?label=release)](https://github.com/GaetanVigner/TDURewrite/releases/latest) [![Any360](https://img.shields.io/badge/Any360-0.1.808-blue)](https://github.com/GaetanVigner/Any360) ![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey) [![Listed on PlayPorted](https://playported.com/badge.svg)](https://playported.com/ports/3807-test-drive-unlimited/)

<!-- title_readme:badges end -->
<!-- title_readme:screenshots begin 74dcc3ae -->
## Screenshots

<p align="center">
<img src="docs/screenshots/driving-forest-1440p.jpg" width="24%" alt="Test Drive Unlimited Xbox 360 recompiled PC screenshot – driving through Oahu's forest at 1440p, Any360 0.1.751"/>
<img src="docs/screenshots/driving-forest-720p.jpg" width="24%" alt="Test Drive Unlimited Xbox 360 recompiled PC screenshot – off-road on Oahu at 720p, Any360 0.1.751"/>
<img src="docs/intro.jpg" width="24%" alt="Test Drive Unlimited Xbox 360 recompiled PC screenshot – Test Drive Unlimited's airport intro, running recompiled on PC"/>
<img src="docs/title-any360.jpg" width="24%" alt="Test Drive Unlimited Xbox 360 recompiled PC screenshot – The title screen, drawn by Any360's Vulkan renderer"/>
</p>

Drawn by Any360's Vulkan renderer from our own runs of the recompiled game.

<!-- title_readme:screenshots end -->
<!-- title_readme:play begin 50898f79 -->
## Play it

1. Download the latest release: [https://github.com/GaetanVigner/TDURewrite/releases/latest](https://github.com/GaetanVigner/TDURewrite/releases/latest) (Windows x64; no game data in it).
2. Dump your own copy of the game (see below) next to the executable, in `game\`.
3. Launch it through [Any360Launcher](https://github.com/GaetanVigner/Any360Launcher), which finds your games, sets the options (resolution scale, frame rate, anti-aliasing, controls) and starts the port; or run the executable directly.

**No game data and no game binaries are here.** You need your own copy of the game (European disc, title 494707D4); the recompiled C++ is generated on your machine from your disc's `default.xex`.

<!-- title_readme:play end -->
<!-- title_readme:benchmark begin f0d31c5e -->
## Benchmark

Frame rate uncapped, the same route every launch (a scripted input replay: intro skipped, the saved game continued, the throttle held on the island from 175 s; gameplay only: the periods logged 185 s or more after the log's first line, after the last scripted menu press (166 s) and the throttle (175 s); every period in that window draws 5,000+ a frame (the island, from about 106 s in every log), so no menu, intro video or loading time is in it); Ryzen 7 7800X3D (16 logical processors), RTX 5070 Ti, Windows 11. Each column is one Any360 version, newest on the right; older columns are kept as measured. The lows are the frame rates of the 90th and 99th percentile frame times: the stutter an average hides.

| | Any360 none (2026-11-27) | Any360 pre-0.1.568 (2026-11-27) | Any360 0.1.751 (2026-12-13) | Any360 0.1.751 (2026-12-13) | Any360 0.1.1391 (2026-12-25) |
|---|---:|---:|---:|---:|---:|
| Average FPS | 71.7 | 115.0 | 138.9 | 81.0 | **107.6** |
| Median FPS | 77.8 | 115.6 | 137.7 | 80.6 | **107.5** |
| 10% low FPS | 54.2 | 110.3 | 131.9 | 78.3 | **112.3** |
| 1% low FPS | 34.1 | 101.2 | 114.9 | 74.6 | **18.4** |
| CPU (% of one core) | – | – | 253% | 159% | **138%** |
| GPU busy | – | – | 46% | 88% | **86%** |
| Private memory | 17.2 GB | 3.3 GB | 2.9 GB | 4.1 GB | **3.8 GB** |
| Render resolution | 1280x720 (1x) | 1280x720 (1x) | 1280x720 (1x) | 2560x1440 (2x) | **2560x1440 (2x), MSAA 4x** |
| Launches | 5 | 5 | 5 | 5 | **2** |
| Raw runs | [logs](docs/perf/2026-11-27-any360-vs-rexglue/README.md) | [logs](docs/perf/2026-11-27-any360-vs-rexglue/README.md) | [logs](docs/perf/2026-12-13-any360-0.1.751/README.md) | [logs](docs/perf/2026-12-13-any360-0.1.751/README.md) | [logs](docs/perf/archive/2026-12-25-tdu-four-rows/NOTES.md) |

- Any360 none: ReXGlue only: the same build on ReXGlue's own GPU and kernel (not Any360), for comparison; memory 17.2 GB mean, 19.5 GB max, growing. Window visible.
- Any360 pre-0.1.568: Window visible.
- Any360 0.1.751: Window off-screen (parked at -32000,-32000 without activation); present mode immediate. Gameplay window: periods logged >= 185 s after the first log line (tools/frame_lows.py --after 185).
- Any360 0.1.751: 1440p block, alternated with the 720p launches in the same slot. Window off-screen; present mode immediate. Gameplay window: periods logged >= 185 s after the first log line (tools/frame_lows.py --after 185).
- Any360 0.1.1391: RTX, 12 threads (0xFFF, builds running): the four-row bench's clean row (TDURewrite master ace1b44, its D3D natives on). Window minimized; present mode immediate, 0 frames presented. Lows with builds running and the PC's periodic freezes present (every processor, about 16 ms every 594 ms). Gameplay window: periods logged >= 185 s after the first log line (tools/frame_lows.py --after 185).

<!-- title_readme:benchmark end -->
<!-- title_readme:progress begin 0d460403 -->
## Progress

<!-- title_readme:progress end -->
<!-- progress:begin -->
[![Test Drive Unlimited: rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 286 of 327 on `any360::sys`, 13 more in Any360 but not bound yet (ReXGlue answers them), 28 stubs |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 285 of 286 Xbox 360 GPU features |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 0 of 31,758 functions rewritten in C++ (0%) |

Updated 2026-12-26, built and tested with Any360 0.1.1496 (1d1b173b). Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

<!-- title_readme:stages begin a48bfcf8 -->
The game's PowerPC executable is translated ahead of time into C++ ([ReXGlue](https://github.com/rexglue/rexglue-sdk)) and compiled for the PC, so the game's own code runs directly on the processor. Under it, something has to stand in for the console: its system calls, its GPU, the libraries the game was linked with. In a recompilation port that is an emulation layer. Here it is replaced piece by piece by native code, and the game's own functions are then rewritten in C++, each proven against the original, until the result is an ordinary portable program.

| Step | What runs under the game | State here |
|---|---|---|
| Recompiled | ReXGlue's runtime: emulated kernel, emulated GPU | `default.xex` fully translated (45,102 functions; 53 the analyzer misses are declared in [config/](config/)); boots to the title, plays its intro videos and drives on the island, with sound and gamepad |
| System calls | `any360::sys`, native implementations of the Xbox 360 system calls | all eight groups on by default on `master` since 1260580 (`SetDefaultSystemGroups("all")`; a verify with no flag on Any360 0.1.1496: every bound address 0 different); earlier, opt-in by `--any360_sys_groups=stateless,files,objects,threads,memory,xam,input,audio`; checked from boot through the intro videos, the title screen, a save loaded and the house menu to driving on the island (`--any360_sys_trace=true`, 2026-11-27): two calls of these groups still reach the runtime there, `XamEnumerate` and `NtClose` on the null handle `XamUserCreateStatsEnumerator` leaves; ReXGlue's runtime still answers the video calls that no Any360 binding has yet; sound and rumble still to check by ear and hand |
| Graphics | `any360::gfx`, a Vulkan renderer fed by the game's own draw commands | on by default on `master` since 1260580 (`--any360_gpu=false` for ReXGlue's GPU; `--any360_gpu_scale=2 --any360_gpu_msaa=4`; `--any360_gpu_vblank_hz=1000` lifts the 30 FPS lock); uncapped, driving at scale 1 on an RTX 5070 Ti: 115 FPS (1% low 101), 3.3 GB private, against 72 FPS (1% low 34) and 17-19 GB growing for the runtime's GPU (2026-11-27, 5 launches each) |
| Library functions | `any360::xdk`, host versions of the XDK functions linked into the game | C runtime (memory copies, string, character class, Havok's byte-loop `strlen` and `strcmp`, `strtol`, `_strtoi64`, `wcsstr`, `_wcsicmp`, `memcpy_s`, `pow`, `atan2`, `asin`/`acos`, 64-bit to double), XAPI (`GetLastError`, `SetLastError`), XAudio (mix, mix ramp, fills, I3DL2 reverb and process, XMA submit) and the D3D runtime's state functions (render states, blend and blend factor, stencil, Hi-Z, sampler states, fields, vertex declaration, stream source, indices, texture, clip plane, primitive reset index, texture size and level bytes, shader constants and dirty uploads, command buffer, CPU range flush, resource references, resource lock and unlock, ring space, the wait for an idle GPU, window scissor packets, shader linking), on by default: in game, 259 M calls compared with the game's own code, 0 different, and 102 self-test cases at 0 different, Any360 0.1.1496 (2026-12-26); those the route does not reach (`asin`, the XAudio fills of 128 and 16384, the I3DL2 process, `_strtoi64`, `wcsstr`, `_wcsicmp`, `memcpy_s`, the clip plane, indices, stream source, texture and primitive reset index's own-code runs, `strlen`, the resource lock and unlock, ring space, idle wait and window scissor packets) by the library owner's tests on this game's code (Any360 0.1.1391, 0.1.1439 and 0.1.1476, 0 different). Not bound yet, with the reason of each: Any360's docs/NATIVES_TRACKING.md |
| Game code | C++ rewritten function by function, checked against the recompiled original | not started (the count is in the table above) |

Every system call, module and function, and what is missing in order: [docs/progress/PROGRESS.md](docs/progress/PROGRESS.md), [docs/progress/ROADMAP.md](docs/progress/ROADMAP.md).

<!-- title_readme:stages end -->
<!-- title_readme:built-on begin 236291f5 -->
## Built on

- **[Any360](https://github.com/GaetanVigner/Any360)**, the runtime: a system layer, a Vulkan renderer and a library of native functions written once for every Xbox 360 game, with the tools that measure how much of a game runs on them. A game is a test bench for it, not its target: what one game needed is there for the next.
  - **`any360::sys`**: the console's system calls (files, threads, memory, profile and saves, audio with a native XMA decoder, input), each tested against the reference runtime.
  - **`any360::gfx`**: the Xbox 360 GPU's command stream drawn by a Vulkan renderer (resolution scale, host anti-aliasing, frame rates above the console's).
  - **`any360::xdk`**: the functions games link from the XDK, each with a reference model, unit tests and a benchmark, compared with the game's own code in game before it is bound.
- **[Any360Launcher](https://github.com/GaetanVigner/Any360Launcher)**, the launcher: one place to find, configure and start every Any360 game.

The other Xbox 360 games recompiled on Any360, each with the same report:

- [Crackdown](https://github.com/GaetanVigner/CrackdownRewrite)
- [The Simpsons Game](https://github.com/GaetanVigner/TheSimpsonsGameRewrite)
- [Test Drive Unlimited](https://github.com/GaetanVigner/TDURewrite) (this repository)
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
<!-- title_readme:running begin 89660c3d -->
## Running it

A plain launch runs on Any360 (TDU `master` since 1260580: `any360::gfx` and every system group on `any360::sys` by default):

```
tdu.exe --any360_gpu_scale=2 --any360_gpu_msaa=4
```

The whole game draws through `any360::gfx` (`--any360_gpu_vblank_hz=240` for frame rates above 60; `--any360_gpu=false` for ReXGlue's GPU) and the Xbox system calls run on `any360::sys` (checked in game; saves and sound still to check). The library functions run on `any360::xdk` by default (`--any360_xdk_natives=false` runs the game's own; `--any360_xdk_verify=true` runs both on every call and compares them).

What still runs on ReXGlue: the runtime base (the recompiled code's context and memory, startup, logging, settings); 13 video calls Any360 has but no binding of it binds yet (VdEnableDisableClockGating, VdGetCurrentDisplayGamma, VdGetCurrentDisplayInformation, VdIsHSIOTrainingSucceeded, VdPersistDisplay, VdQuerySystemCommandBuffer, VdQueryVideoFlags, VdQueryVideoMode, VdRetrainEDRAM, VdRetrainEDRAMWorker, VdSetDisplayMode, VdSetSystemCommandBuffer, XGetVideoMode); and 28 calls the runtime only stubs, 24 of them the `NetDll_Xnp*` network calls (online play only).

`--any360_fps_overlay=true` draws Any360's frame counter over the top-left corner of the picture (frames per second, frame time and the slowest of the last half second, median and 10% / 1% lows of the last 512 frames, GPU time a frame): the same for every game on `any360::gfx`, off by default and free when off. The Any360Launcher's Video options switch it on. In game, Any360's keys: F2 shows or hides it, F5 saves a screenshot, F6 profiles every thread, F8 records a GPU capture (docs/GFX.md in Any360).

<!-- title_readme:running end -->
<!-- title_readme:building begin 78139ebd -->
## Building it yourself

Windows, Visual Studio 2022 with the C++ and Clang tools, an install of the ReXGlue SDK v0.10.0 (`-Sdk`, the folder with `bin\rexglue.exe`, `include\` and `lib\`) and an [Any360](https://github.com/GaetanVigner/Any360) checkout (`-Any360`).

1. Extract your disc into `game\` (for example with [extract-xiso](https://github.com/XboxDev/extract-xiso)), so that `game\default.xex` exists.
2. `powershell -File codegen.ps1 -Sdk <sdk>` generates the C++ into `generated\default\`.
3. `powershell -File build.ps1 -Sdk <sdk> -Any360 <any360>` builds `out\build\tdu.exe`.
4. Run `out\build\tdu.exe`. It finds `game\` next to itself or in the repository; logs are written to `out\build\logs\`.

Code reached only through vtables or data pointers is invisible to the codegen: [tools/find-missing-functions.py](tools/find-missing-functions.py) scans the decrypted image for such targets and writes them to [config/discovered-functions.toml](config/discovered-functions.toml).

<!-- title_readme:building end -->
<!-- title_readme:fork begin da39a3ee -->
<!-- title_readme:fork end -->
<!-- title_readme:credits begin 2157b5d9 -->
## Credits

- Test Drive Unlimited by Eden Games, published by Atari (2006).
- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), the recompiler and runtime (BSD 3-Clause).
- [Any360](https://github.com/GaetanVigner/Any360) for the system layer, the renderer and the native library functions.

<!-- title_readme:credits end -->
<!-- title_readme:legal begin 6fd26cec -->
## Legal and licence

An unofficial fan project, not affiliated with or endorsed by Atari or Eden Games. It is not a replacement for the game: you still need to own a copy, and nothing of the game is in this repository.

License: [GNU Affero General Public License v3.0](LICENSE) for this project's own code. Third-party components keep their own licences; the game's data and assets belong to their owners and are not included.

No game data, no game binaries and no keys are in this repository or its releases: you need your own copy of the game.

AI tools (Claude Code) are used for code analysis, development, testing and documentation of this rewrite; changes are directed and tested by the maintainer.

<!-- title_readme:legal end -->