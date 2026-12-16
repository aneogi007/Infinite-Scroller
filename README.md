# Hyperspace

An infinite-scroller game built in C++ and OpenGL (CS334 final project). Pick a ship, fly down the trench, and steer around the TIE fighters for as long as you can.

![Gameplay: X-Wing, then TIE Advanced](media/demo.gif)

[Watch the full demo (MP4)](media/demo.mp4): welcome screen, ship select, flying the X-Wing and the TIE Advanced, crash and Game Over.

## Controls

| Key | Action |
|---|---|
| Enter | Continue / start a run |
| D | Next ship (on the ship-select screen) |
| A / D | Move left / right (in game) |
| M | Back to ship select |
| Esc | Quit |

Ships: **X-Wing**, **TIE Fighter**, **TIE Advanced x1**. Each has its own speed and handling.

## Build and run

### Windows (Visual Studio 2022)

All libraries are included in the repo.

1. Install Visual Studio 2022 with the **Desktop development with C++** workload.
2. Open `base_freeglut.sln`.
3. Choose **Release** and **x64** in the toolbar for the best performance, then press **Local Windows Debugger** (F5).

Run it from Visual Studio: it starts the game from the project folder so the shaders and models are found, and it adds `bin\x64` to `PATH` so `freeglut.dll` loads. To run the `.exe` on its own, copy `bin\x64\freeglut.dll` next to it and start it from the project folder.

### Linux

```sh
sudo apt install build-essential libglm-dev freeglut3-dev   # Debian/Ubuntu
make
./base_freeglut
```

## Game speed

The game moves everything a fixed amount per frame, so its speed is set by a frame-rate cap: `TARGET_FPS` near the top of `src/main.cpp` (default 144). Raise it for a faster game, or lower it for a slower one. The window title shows the actual FPS; if it stays well below the cap, your PC is the bottleneck, so try the Release build.

## Libraries used

- [freeglut](https://freeglut.sourceforge.net/): window and input
- [GLM](https://github.com/g-truc/glm): math
- [stb_image](https://github.com/nothings/stb): image loading
- [glText](https://github.com/vallentin/glText): on-screen text
