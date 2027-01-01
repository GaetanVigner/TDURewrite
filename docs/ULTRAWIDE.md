# Ultrawide, 60 FPS and picture fixes

`tools\ultrawide\Play TDU Ultrawide.cmd` starts the game in the shape of its window. One build serves every display:
in 16:9 the ultrawide part changes nothing.

| | Before | After |
|---|---|---|
| Wide window | 16:9 picture, black bars | the 3D cameras use the window's aspect ratio; HUD and menus keep their shape in the middle |
| Map | icons and cursor pulled to the centre, hint tint over the middle only | icons and cursor on their places, tint over the whole map |
| Videos | narrowed twice in a wide window | their own shape |
| Frame rate | 30 | up to 60 (`-Fps 30` for the console's) |
| Mirrors | all but black | readable |
| Right and bottom edge at 2x and above | a white glare and coloured spots from earlier frames | gone |

## Building

The renderer part is a patch for the Any360 checkout (v0.1.1553):

```
git -C <any360> checkout v0.1.1553
git -C <any360> apply <this repository>\patches\renderer.patch
```

Then build as in the README.

## How it works

- **Ultrawide** (`tools/ultrawide/TDU-Ultrawide.ps1`): writes the aspect ratio into the running game's shared constant
  and its three cameras, gives the 2D pass a 16:9 rectangle of its own, and switches off the black bars. It looks at the
  window five times a second. Every location is checked before it is written.
- **Map** (`src/map_width.cpp`): places go between the 3D camera's width and the 2D pass's width.
- **Videos** (`src/video_shape.cpp`): fitted to 16:9 at most.
- **60 FPS**: the game draws one frame for every two vertical blanks; `--any360_gpu_vblank_hz=120` gives 60. Its steady
  clocks ran at x1.00 of real time at 30 and at 60, and the same car's speed after the same time was the same.
- **Edge glare** (`patches/renderer.patch`): with the title's 2x MSAA at a resolution scale, a clear moved by a quarter
  guest pixel left the last host column and row of one sample unwritten, and the glow pass spread what stayed there.
  Each sample is now moved by a quarter of a host pixel, clears and copies by nothing.
- **Mirrors** (`patches/renderer.patch`): the two mirror shaders multiply their picture by 0.17 to 0.31; 0.8 is used.
- **Speed** (`patches/renderer.patch`): resolves above 64 KB stay on the GPU (the limit was 256 KB).

## Measured

RTX 3090, Ryzen 9 9950X3D, render scale 3x, 16:9, the same scripted drive:

| | FPS | GPU ms a frame |
|---|---:|---:|
| 60 FPS limit, MSAA 4x, no other change | 50 | 18.7 |
| and the 64 KB limit | 53.5 | 17.4 |
| and MSAA 2x, the title's own 2x MSAA as one sample (the launcher's settings) | 60.0 | 14.1 |

## Not tested

Races, heavy traffic, night, long sessions, cars other than the Audi TT for the mirrors, AMD and Intel cards.
