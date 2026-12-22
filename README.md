# BOMBO CITY

**Native 2.5D pixel-action city game · C / C++ · OpenGL**

Bombo City is the native rebuild of the supplied KIX CITY 0.8 browser game. It retains the original top-down urban presentation and sprite-art direction while moving the runtime from HTML/CSS/JavaScript/Canvas to C, C++ and OpenGL.

## Rendering direction

- 2.5D presentation made from **2D sprites and texture atlases**.
- No 3D meshes, no raycasting and no raycaster renderer.
- World-space 2D movement and collision, camera follow and Y-based depth sorting.
- OpenGL 2.1 compatibility rendering to support older integrated and software GL drivers.
- Nearest-neighbour texture filtering for the pixel-art look.

## Technology

- C++17 game loop, world, entities, gameplay, rendering and UI.
- C11 collision helpers.
- OpenGL 2.1 fixed-function textured quads.
- SDL2 for windowing, keyboard, mouse and touch input.
- SDL2_image for PNG atlas loading.
- CMake build system.

## Build

Ubuntu / Debian:

```sh
sudo apt-get install build-essential cmake pkg-config libsdl2-dev libsdl2-image-dev libgl1-mesa-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/bombo-city
```

GitHub Actions builds the Linux target and uploads the executable artifact on every push to `main`.

## Controls

| Action | Keyboard / mouse | Touch |
|---|---|---|
| Move | WASD / arrows | Left virtual joystick |
| Aim / fire | Mouse move / left click | FIRE button |
| Enter / exit vehicle | E | CAR button |
| Reload | R | RLD button |
| Switch weapon | 1–4 / Q | GUN button |
| Jump / dodge | Space | JUMP button |
| Pause | Esc | Esc / pause overlay |
| GPS map | M | MAP button |
| Weapon shop | B | SHOP button |
| Start delivery | D | CAR DELIVERY button |

## Game systems in the native port

- Large city layout with residential, commercial, industrial, military, airport and harbor areas.
- Player health, cash, wanted stars, weapon selection and ammunition.
- Pistol, SMG, shotgun, assault rifle and purchasable heavy weapons.
- Civilian, gang and police NPCs with roaming, pursuit and combat behaviour.
- Traffic vehicles, enter / exit and arcade driving physics.
- Flyable aircraft with runway run-up and take-off behaviour.
- Gang territory guards, capture progress and cash rewards.
- GPS destinations, minimap and full city map.
- Car delivery activity, weapon shop, pause, restart and automatic save / restore.
- Touch joystick and on-screen action controls.

## Project layout

```text
assets/atlases/     Sprite, ground, extra-object and walk-cycle atlases
include/bombo/     C interfaces shared with the C++ game
src/main.cpp       Native game loop, world, OpenGL renderer and HUD
src/collision.c    C collision / math module
tests/              C unit tests for collision helpers
```

## Status

This is the first native migration milestone. The next iterations will complete feature parity, improve streamed-world loading and profile low-end performance without changing the 2D-sprite 2.5D direction.
