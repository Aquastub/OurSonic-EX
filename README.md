# OurSonic EX — C++ Chunk Edition

Native C++20 rebuild. The engine and editor are chunk-only: no tile, tile-piece,
block, or tile-atlas representation is used.

## Chunk model
- 128 × 128 world-pixel chunks.
- Direct RGBA pixel storage.
- Independent per-pixel collision and surface-angle arrays.
- Chunks are SDL textures and world-coordinate storage/streaming units.

## OSCN project format
Version 1 binary layout:
1. Four-byte OSCN signature.
2. 32-bit format version.
3. 32-bit chunk count.
4. For each chunk: signed 32-bit world X and Y, RGBA bytes, collision bytes,
   then angle bytes.

The loader checks the signature, version, chunk count, chunk alignment, and
complete payload before replacing the active world.

## Editor controls
- Left mouse: paint a yellow pixel and mark it solid.
- Key 1: pixel paint tool.
- Key 2: collision toggle tool (red means solid; transparent means empty).\n- Key 3: surface-angle tool (each click rotates the pixel angle by 8/256 of a turn).
- Arrow keys: move camera.
- Mouse wheel: zoom.
- F5: save to level.oscn in the working directory.
- F9: load level.oscn.
- Escape: quit.

The editor foundation now supports pixel editing, collision editing, camera
navigation, zoom, and native project save/load. Visual panels and a native
file picker remain future work.

## Build
Requires CMake 3.24+, a C++20 compiler, and Git. SDL3 is fetched automatically.

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release

The original JavaScript project remains on master as reference material.
