# OurSonic EX — C++ Chunk Edition

A native C++20 rebuild of OurSonic EX. The new world model is **chunk-only**:
chunks are the fundamental units of terrain storage, rendering, and collision.
There is no tile, tile-piece, or block system in the new engine.

## World architecture

- Each chunk is a 128 × 128 world-pixel region.
- A chunk owns a contiguous RGBA pixel buffer for its visual terrain.
- Collision solidity and surface-angle samples are stored directly per pixel.
- Chunks are positioned in world coordinates and rendered as SDL textures.
- The world queries chunks by world position; chunk boundaries are storage and
  streaming boundaries, not visible grid cells.
- No tile IDs, tile atlas, tile pieces, block definitions, or tile composition.

The original JavaScript project used a hierarchy of tiles, tile pieces, and
chunks. This rewrite deliberately removes that hierarchy and uses chunks as
direct data containers. Original level files remain reference material; they
will need a converter into the new chunk format rather than being used as the
runtime representation.

## Current foundation

- C++20 and SDL3
- Resizable native window and fixed 60 Hz simulation loop
- Chunk storage, per-pixel visual data, solidity and angle data
- SDL texture upload and chunk rendering
- Procedural terrain to exercise the chunk renderer

## Build

Requirements: CMake 3.24+, a C++20 compiler, and Git. SDL3 is fetched automatically.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## Next milestones

1. Chunk file format and level importer
2. Chunk-aware collision queries and Sonic movement
3. Camera tracking and streaming for large levels
4. Chunk painting, selection, resizing, and collision editing
5. Animated chunk layers, parallax, and object placement
6. Project serialization and editor interface

The original implementation remains on `master` as a reference. Development
continues on `cpp-rewrite`.
