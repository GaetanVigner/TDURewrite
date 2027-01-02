# Ultrawide, 60 FPS and picture fixes

`tdu.exe` renders in the shape of its window and follows it while the game runs. Nothing else has to be started, and one
build serves every display: in 16:9 the ultrawide part changes nothing.

| | Before | After |
|---|---|---|
| Wide window | 16:9 picture, black bars | the 3D cameras use the window's aspect ratio; HUD and menus keep their shape in the middle |
| Map | icons and cursor pulled to the centre, hint tint over the middle only | icons and cursor on their places, tint over the whole map |
| Videos | narrowed twice in a wide window | their own shape |
| Frame rate | 30 | up to 60 (`--any360_gpu_vblank_hz=60` for the console's) |
| Mirrors | all but black | readable |
| Menu, button and checkpoint sounds | silent after the first ten | every one plays |
| Right and bottom edge at 2x and above | a white glare and coloured spots from earlier frames | gone |

## Building

The renderer and sound decoder part is a patch for the Any360 checkout (v0.1.1553):

```
git -C <any360> checkout v0.1.1553
git -C <any360> apply <this repository>\patches\renderer.patch
```

Then build as in the README.

## How it works

- **Ultrawide** (`src/ultrawide.cpp`, `--tdu_ultrawide=false` for 16:9 with black bars): in a window wider than 16:9,
  sets the title's shared aspect ratio and its three cameras to the window's, gives the 2D pass a 16:9 rectangle of its
  own, and lets the frame fill the window. An image it doesn't know is left alone.
- **Map** (`src/map_width.cpp`): places go between the 3D camera's width and the 2D pass's width.
- **Videos** (`src/video_shape.cpp`): fitted to 16:9 at most.
- **60 FPS** (`src/any360_graphics.cpp`): the game draws one frame for every two vertical blanks. With vsync they now come
  120 times a second unless `--any360_gpu_vblank_hz` is given, and without vsync as before. With `--any360_gpu_msaa=2` or
  more, the title's own 2x MSAA is drawn as one sample unless `--any360_guest_msaa_one_sample` is given. Its steady
  clocks ran at x1.00 of real time at 30 and at 60, and the same car's speed after the same time was the same.
- **Edge glare** (`patches/renderer.patch`): with the title's 2x MSAA at a resolution scale, a clear moved by a quarter
  guest pixel left the last host column and row of one sample unwritten, and the glow pass spread what stayed there.
  Each sample is now moved by a quarter of a host pixel, clears and copies by nothing.
- **Mirrors** (`patches/renderer.patch`): the two mirror shaders multiply their picture by 0.17 to 0.31; 0.8 is used.
- **Speed** (`patches/renderer.patch`): resolves above 64 KB stay on the GPU (the limit was 256 KB).
- **Menu sounds** (`patches/renderer.patch`, `layer/sys/src/xma.cpp`): the XMA decoder keeps the end of each frame for
  the next one and never gave out the last, so a sound came 192 samples short of its length. The game waits for the full
  length before it frees one of its ten menu sound slots: after ten sounds none was left. The kept samples now go out
  when the input has run out. Not tied to the wide window or the frame rate: v0.1.1553.1 does the same.

## Measured

RTX 3090, Ryzen 9 9950X3D, render scale 3x, 16:9, the same scripted drive:

| | FPS | GPU ms a frame |
|---|---:|---:|
| 60 FPS limit, MSAA 4x, no other change | 50 | 18.7 |
| and the 64 KB limit | 53.5 | 17.4 |
| and MSAA 2x, the title's own 2x MSAA as one sample (the defaults with `--any360_gpu_msaa=2`) | 60.0 | 14.1 |

The mirrors were checked in the Audi TT only.
