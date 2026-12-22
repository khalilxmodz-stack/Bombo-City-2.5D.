# BOMBO CITY

**Native 2.5D pixel-action city game · C++17 / C11 · SDL2 · OpenGL / OpenGL ES 2**

Bombo City is the native port of KIX CITY 0.8. The browser runtime has been replaced with a native C/C++ game loop and an SDL2 renderer configured to use the OpenGL backend on desktop and OpenGL ES 2 on Android. The world remains entirely 2D-sprite based: no 3D meshes, no raycasting, and no raycaster renderer.

## Visual and texture pipeline

The renderer uses the original source-pixel rectangles from the KIX CITY sprite tables. Atlas dimensions are kept intact and the 2D art is rendered with nearest-neighbour filtering.

| Atlas | Original dimensions | Purpose |
|---|---:|---|
| sprites | 1536 × 1024 | cars, weapons, player, civilian, gang, officer and buildings |
| ground | 1024 × 256 | road, sidewalk, brick/plaza and grass tiles |
| extra | 1254 × 1254 | sport/delivery/police vehicles, police HQ, military base, buildings, tank and aircraft |
| walk | 1214 × 1296 | 4 columns × 4 animation rows: player, civilian, gang, officer |

The bundled atlases preserve their full pixel dimensions and alpha channel. A 64-colour palette per atlas, without dithering, reduces APK size. Road markings, curb edges, building shadows/roof highlights and Y-based sprite sorting create 2.5D depth while all objects remain 2D images.

### Texture archive packaging

The atlas ZIP is stored as numbered base64 text chunks under assets/atlas-parts. Desktop CMake and Android Gradle reassemble and unpack the same ZIP automatically.

To regenerate the chunks from the original KIX CITY HTML file:

    python3 -m pip install Pillow
    python3 tools/extract_assets.py "index (8).html" --output /tmp/bombo-atlases
    python3 tools/pack_atlases.py /tmp/bombo-atlases assets/atlas-parts

## Desktop build

Ubuntu / Debian:

    sudo apt-get install build-essential cmake pkg-config libsdl2-dev python3
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel 2
    ctest --test-dir build --output-on-failure
    ./build/bombo-city

## Android APK

GitHub Actions builds an installable, debug-signed APK containing both armeabi-v7a (32-bit ARM Android) and arm64-v8a libraries. The build uses SDL2 2.30.0, JDK 17, Android SDK 35, NDK 27.2.12479018, CMake 3.22.1, Android Gradle Plugin 8.6.1 and Gradle 8.7.

Download the bombo-city-android-apk artifact from the successful GitHub Actions run.

APK output inside the runner:

    android/app/build/outputs/apk/debug/app-debug.apk

## Touch controls (landscape, multi-touch)

- Floating left joystick: move and steer vehicles.
- FIRE: shoot; while held, the nearest hostile is auto-targeted.
- CAR: enter or exit the nearest vehicle.
- RLD: reload.
- GUN: switch weapon.
- JMP: short dodge / temporary invulnerability.
- MAP: open the city map and tap a point to set GPS.
- SHOP: open the weapon shop.
- PAUSE: pause the game.
- CAR DELIVERY: start delivery while in a road vehicle.

The joystick and action buttons use separate touch IDs, so movement and firing can happen simultaneously.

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

- src/main.cpp and src/main_part*.inc: native game implementation.
- src/collision.c: C collision helpers.
- include/bombo: public C interface.
- third_party/stb_image.h: PNG decoder.
- android: Gradle, manifest and Android NDK CMake project.
- assets/atlas-parts: bundled original atlas archive in split base64 form.
- tools: source atlas extraction and packaging scripts.
- .github/workflows/build.yml: Linux build, collision tests and Android APK build.

## Texture files\n\nPlace the four original atlas PNGs in `assets/atlases/` (`sprites.png`, `ground.png`, `extra.png`, `walk.png`). The Android app source set packages this directory into the APK and the desktop build reads it beside the executable. The renderer uses original source-pixel crop tables and maps them to the compact half-resolution atlas at draw time. Nearest-neighbour filtering preserves pixel-art edges.\n\n## Current milestone

This update corrects source atlas rectangles, retains full atlas dimensions, improves road/building presentation, adds multi-touch gameplay controls, and introduces ARM32/ARM64 APK generation. GitHub Actions verifies the build and tests; actual installation and touch feel still need physical-device confirmation.
