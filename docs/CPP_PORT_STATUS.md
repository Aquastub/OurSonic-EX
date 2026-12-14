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

## First incremental conversion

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

## Next conversion steps

1. Port the original level schema: tiles, blocks, chunks, chunk map, rings,
   objects, height maps, collision indexes, and angles.
2. Add an importer for the original JSON level files without changing them.
3. Replace the prototype pixel-only collision data with the original tile-piece
   height-mask and angle semantics, while retaining the editor as a test harness.
4. Port the original sensor ordering and rotation modes with reference tests.
5. Port rings, object frameworks, animations, and parallax backgrounds.
6. Rebuild the original editor panels and save/export workflow.

## Compatibility rule

Do not delete, rename, or reinterpret original `Content/` data during migration.
Native loaders should be additive and should fail safely on unsupported data.
