GLtris
======

A simple Tetris game written in C, using SDL3 for windowing/input and OpenGL 3.3 core for rendering.

Features
--------

- OpenGL 3.3 core profile renderer (shaders + batched vertex buffer)
- Resizable, letterboxed window with HiDPI support, fullscreen toggle and vsync
- Text rendering with stb_truetype, rasterized at the real pixel scale so it stays sharp
- Super Rotation System rotation with wall kicks
- 7-bag randomizer and a 3 piece preview
- Hold (once per piece), ghost piece, lock delay, auto-shift, soft and hard drop
- Scoring, levels and increasing speed

Controls
--------

| Key                | Action      |
|--------------------|-------------|
| Left / Right       | Move        |
| Down               | Soft drop   |
| Up                 | Hard drop   |
| D or X             | Rotate clockwise |
| A or Z             | Rotate counter-clockwise |
| Space, C or Shift  | Hold        |
| Escape or P        | Pause       |
| F11 or Alt+Enter   | Fullscreen  |
| F12                | Screenshot (saved to your Pictures folder) |

Building
--------

You need CMake 3.16+ and a C11 compiler. SDL3 is used from your system if CMake can find it,
otherwise it's downloaded and built automatically.

    cmake -S . -B build
    cmake --build build --config Release

The game ends up in `build/` (or `build/Release/` with Visual Studio), with the `res` folder copied next to it.

Run the rule tests with:

    cd build && ctest -C Release

Notes
-----

* The grid is 10x22, with the top 2 rows hidden above the well where pieces spawn.
* Blocks are 24x24 logical pixels, the logical resolution is 480x528 and gets scaled to fit the window.
* Grid coordinates count up from the bottom row; piece tables in `block.c` are written top row first.
