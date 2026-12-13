# OurSonic EX — C++ Edition

A native C++20 remake of OurSonic EX, evolving the original browser-based Sonic simulator and level editor into a standalone application.

## Current foundation

- C++20
- SDL3 window, input, audio subsystem initialization, and rendering
- Resizable application window
- Fixed-step 60 Hz simulation loop
- CMake build system

## Build

Requirements: CMake 3.24+, a C++20 compiler, and Git. SDL3 is fetched automatically by CMake.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Run the generated `oursonic` executable from the build output directory.

## Roadmap

1. Native renderer and camera
2. Original level format research and importer
3. Sonic movement, collision sensors, slopes, and rotation
4. Tile/chunk/object editor
5. Animation, palettes, and collision-map tools
6. Project serialization and asset pipeline
7. Dear ImGui editor interface

The original JavaScript implementation remains on the repository's `master` branch as a reference while the C++ rewrite is developed separately on `cpp-rewrite`.
