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
- Key 2: collision toggle tool (red means solid; transparent means empty).
- Key 3: surface-angle tool (each click rotates the pixel angle by 8/256 of a turn).
- Arrow keys: move camera.
- Mouse wheel: zoom.
- F5: save to level.oscn in the working directory.
- F9: load level.oscn.
- Escape: quit.

The editor foundation supports pixel editing, collision editing, camera navigation,
zoom, and native project save/load.

## Android
An SDL3 Android application lives in `android/`. It builds a landscape APK for
`arm64-v8a` and `armeabi-v7a`, starts directly in gameplay, follows the player
with the camera, and provides multitouch LEFT, RIGHT, DOWN, and JUMP controls.
Touching the world while in editor mode paints at the touched location. Project
files are saved in the app's private SDL preference directory.

Open the `android/` folder in Android Studio with Android SDK 35, NDK
27.2.12479018, and CMake 3.31.0 installed, or build from a machine with Gradle 8.9:

    gradle -p android assembleDebug

The debug APK is written to
`android/app/build/outputs/apk/debug/app-debug.apk`.
The SDL Android Java runtime is vendored from SDL 3.2.10 under its zlib license.


## Build
Requires CMake 3.24+, a C++20 compiler, and Git. SDL3 is fetched automatically.

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release

The original JavaScript project remains on master as reference material.


## Incremental porting

The original JavaScript engine on `master` remains the behavioral reference. The native port is being expanded incrementally rather than replacing original level concepts with a different format. The first source-parity step adds classic and underwater physics profiles transcribed from `Sonic.js`; see [C++ port status](docs/CPP_PORT_STATUS.md).
