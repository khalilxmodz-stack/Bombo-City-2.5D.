# BOMBO CITY

**Native 2.5D pixel-action city game · C++17 / C11 · SDL2 · OpenGL / OpenGL ES 2**

Bombo City is the native port of KIX CITY 0.8. The browser runtime is replaced by a native C/C++ game loop. SDL2 selects an OpenGL renderer on desktop and an OpenGL ES 2 renderer on Android. The world remains made from 2D sprites: no 3D meshes, no raycasting, and no raycaster renderer.

## Visual and texture pipeline

The renderer uses the original sprite crop rectangles and source-pixel coordinates from the KIX CITY sprite tables. The renderer maps those coordinates to a compact half-resolution atlas at draw time and uses nearest-neighbour filtering to preserve sharp pixel-art edges.

| Atlas | Original dimensions | Purpose |
|---|---:|---|
| sprites | 1536 × 1024 | player, civilians, gang/officer, cars, weapons and building sprites |
| ground | 1024 × 256 | road, sidewalk, brick/plaza and grass tiles |
| extra | 1254 × 1254 | additional vehicles, police HQ, military base, buildings, tank and aircraft |
| walk | 1214 × 1296 | four-column walk cycles for player, civilian, gang and officer |

### Add the original textures

The C/C++ source and atlas crop mapping are included. To have the exact original art appear in the game and APK, place these four PNG files in `assets/atlases/`:

- `sprites.png`
- `ground.png`
- `extra.png`
- `walk.png`

The Android Gradle source set packages the project `assets/` directory into the APK. Desktop builds read the same `assets/atlases/` folder. When the PNGs are absent, the game still starts with fallback geometric art; it does not silently claim the original textures are embedded.

To extract PNG atlases from the supplied KIX CITY HTML source and create a compact half-resolution package:

```sh
python3 -m pip install Pillow
python3 tools/extract_assets.py "index (8).html" --output /tmp/bombo-atlases
python3 tools/pack_atlases.py /tmp/bombo-atlases assets/atlas-parts
```

The packer uses nearest-neighbour resizing and a 64-colour palette without dithering. The renderer continues to use the original source-pixel crop values and applies the 0.5 atlas scale only when sampling.

## Desktop build

Ubuntu / Debian:

```sh
sudo apt-get install build-essential cmake pkg-config libsdl2-dev python3
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
./build/bombo-city
```

## Android APK

GitHub Actions has an Android debug-APK build target for both:

- `armeabi-v7a` (32-bit ARM)
- `arm64-v8a` (64-bit ARM)

The build uses SDL2 2.30.0, JDK 17, Android SDK 35, NDK 27.2.12479018, CMake 3.22.1 and Gradle 8.7.

After a successful Actions run, download the `bombo-city-android-apk` artifact from the run page. The APK output path is:

```text
android/app/build/outputs/apk/debug/app-debug.apk
```

## Touch controls

The Android build runs in landscape and supports simultaneous touch IDs:

- Floating left joystick: player movement and vehicle steering.
- FIRE: shoot; touch aiming uses the nearest hostile when holding the button.
- CAR: enter or exit the nearest vehicle.
- RLD: reload.
- GUN: switch weapon.
- JMP: short dodge / temporary invulnerability.
- MAP: open the full city map and tap to set a GPS point.
- SHOP: open the weapon shop.
- PAUSE: pause the game.
- CAR DELIVERY: start the delivery activity while inside a road vehicle.

The joystick and action buttons are tracked independently, so movement and firing can happen at the same time.

## Keyboard / mouse

| Action | Control |
|---|---|
| Move | WASD / arrow keys |
| Aim / fire | Mouse / left click |
| Enter / exit vehicle | E |
| Reload | R |
| Switch weapon | 1–4 / Q |
| Jump / dodge | Space |
| GPS map | M |
| Weapon shop | B |
| Car delivery | D |
| Pause | Esc |

## Native gameplay systems

- Large city grid with residential, commercial, industrial, military, airport and harbor areas.
- Player movement, health, cash, wanted stars and ammunition.
- Pistol, SMG, shotgun, assault rifle and purchasable heavy weapons.
- Civilian, gang and police NPCs.
- Road traffic, vehicle entry / exit and arcade driving.
- Aircraft run-up, take-off, altitude and landing.
- Gang territory guards, capture progress and cash rewards.
- GPS waypoint, minimap, full map, weapon shop and car delivery.
- Pause, restart and automatic save / restore.

## Project layout

- `src/main.cpp`, `src/main_part*.inc`: native game implementation.
- `src/collision.c`: C collision helpers.
- `include/bombo`: public C interface.
- `third_party/stb_image.h`: PNG decoder.
- `android`: Gradle, manifest and Android NDK project.
- `assets/atlases`: original PNG atlas destination.
- `tools`: texture extraction and packaging helpers.
- `.github/workflows/build.yml`: Linux build, collision tests and Android APK build.

## Status

The native SDL2/2.5D rendering path, original-coordinate atlas mapping, multi-touch controls, Android ARM32/ARM64 build target and README are in place. A successful CI run proves compilation and packaging; physical installation, texture appearance and touch feel still need confirmation on a phone.
