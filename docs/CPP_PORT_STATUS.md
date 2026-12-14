# C++ Port Status

The C++ port is intentionally incremental. The original JavaScript implementation
on `master` remains the behavioral reference while native systems are introduced
in small, buildable steps.

## Ported foundation

| Original JavaScript | Native C++ | Current status |
|---|---|---|
| `Sonic.js` physics constants in `setVariables(false)` | `src/gameplay/PhysicsProfile.hpp` | Classic values transcribed |
| `Sonic.js` physics constants in `setVariables(true)` | `PhysicsProfile::underwater()` | Underwater values transcribed |
| Player movement/sensor prototype | `src/gameplay/Player.cpp` | Initial native implementation; parity work ongoing |
| `SonicEngine.js` frame loop | `src/engine/Game.cpp` | SDL3 fixed-step loop |
| Existing world prototype | `src/world/Chunk*.cpp` | Native chunk storage/editor foundation |
| Legacy level schema | `src/world/LegacyLevelData.hpp` | Typed source-format model and layout validation |

## First incremental conversion: player physics

The first parity step centralizes the exact physics values currently set by
JavaScript `Sonic.setVariables(water)`:

- Classic acceleration: 0.046875
- Classic deceleration: 0.5
- Classic friction: 0.046875
- Classic jump impulse: -6.5
- Classic gravity: 0.21875
- Classic air acceleration: 0.09375
- Classic top speed: 6
- Underwater acceleration: 0.0234375
- Underwater deceleration: 0.25
- Underwater jump impulse: -3.5
- Underwater jump-release impulse: -2
- Underwater gravity: 0.0625
- Underwater air acceleration: 0.046875
- Underwater top speed: 3

`PlayerInput::underwater` now selects the underwater profile. The game does not
yet detect water regions, so this input remains false until water collision and
level metadata are ported.

## Legacy level format: confirmed structure

The original `Content/levels/*.js` files are compacted JSON, not JavaScript
programs. The legacy `Jsonner.get()` writer stores a short replacement dictionary
before the JSON body. The native importer must reverse that dictionary before
parsing JSON; it must not rewrite the source files.

The source loader in `javascript/UIManager.js` confirms these layouts:

- `Tiles`: base64-encoded 8×8 tile pixel data.
- `Blocks`: four tile references per block. Each reference carries `Tile`,
  `Palette`, `Priority`, `XFlip`, and `YFlip`.
- `Chunks`: 64 flat cells per chunk. Flat index `p` maps to
  `x = p % 8`, `y = floor(p / 8)`; each cell carries `Block`, `Solid1`,
  `Solid2`, `XFlip`, and `YFlip`.
- `Foreground` and `Background`: encoded numeric maps with independent
  width/height fields. The loader expands each to row-major cells at
  `x + y * width`.
- `HeightMaps`: 16 samples per mask. All-zero masks are empty; all-16 masks
  are full; other masks are profiles.
- `CollisionIndexes1`, `CollisionIndexes2`, and `Angles`: encoded numeric
  lookup tables used with the two solidity layers.
- `Rings`, `Objects`, `StartPositions`, `Palette`, `Animations`, and
  `AnimatedFiles`: independent level data that must remain available to later
  gameplay and rendering stages.

`LegacyLevelData.hpp` models these records separately from the existing
128×128 pixel chunk prototype. This is intentional: a legacy 128×128 world
chunk is made from an 8×8 grid of 16×16 blocks, not a bitmap chunk. The new
model also preserves encoded tile assets and map/index payloads until their
decoders are implemented.

## Next conversion steps

1. Implement the compact-dictionary decoder and a bounded JSON reader for the
   original level files.
2. Decode numeric map/index payloads and base64 tile pixels without changing
   source data.
3. Build native tile, block, chunk, and height-mask rendering/collision from
   the typed legacy model.
4. Port the original sensor ordering and rotation modes with reference tests.
5. Port rings, object frameworks, animations, and parallax backgrounds.
6. Rebuild the original editor panels and save/export workflow.

## Compatibility rule

Do not delete, rename, or reinterpret original `Content/` data during migration.
Native loaders should be additive and should fail safely on malformed or
unsupported data.
