# BOMBO CITY

**Native 2.5D pixel-action city game · C / C++ · OpenGL**

Bombo City is the native migration of the supplied KIX CITY 0.8 browser game. The runtime is rebuilt in C/C++ and OpenGL while preserving the original 2D sprite-based visual direction and city-sandbox gameplay ideas.

## Rendering rules
- 2.5D presentation made only from **2D sprites and texture atlases**.
- **No 3D meshes, no raycasting and no raycaster renderer.**
- 2D world coordinates, camera follow, sprite rotation and Y-based depth sorting.
- OpenGL 2.1 compatibility renderer for older integrated / software GL drivers.
- Nearest-neighbour texture sampling for pixel-art edges.

## Technology
- C++17 game loop, world, entities, gameplay, rendering and HUD.
- C11 collision helpers.
- OpenGL 2.1 textured quads.
- SDL2 for window, keyboard, mouse and touch input.
- SDL2_image for PNG atlas loading.
- CMake build system.

## Restore the original textures
The original KIX CITY HTML stores its artwork in four embedded atlases. To use the same textures:
1. Create the folder assets/source/.
2. Copy the original KIX CITY index.html into assets/source/index.html.
3. Install Pillow with: python3 -m pip install Pillow.
4. Configure the project with CMake. The configure step automatically runs the atlas extractor.

You can also run:
python3 tools/extract_assets.py assets/source/index.html --output assets/atlases

It writes sprites.png, ground.png, extra.png and walk.png. The extractor preserves the original source dimensions and colour depth. OpenGL applies nearest-neighbour filtering at draw time to keep pixel edges crisp. Without the original HTML/atlas files, the game still launches using fallback geometric art.

## Build
Ubuntu / Debian:
sudo apt-get install build-essential cmake pkg-config libsdl2-dev libsdl2-image-dev libgl1-mesa-dev python3 python3-pil
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
./build/bombo-city

GitHub Actions builds the Linux target and runs collision tests on every push to main. The workflow uploads the Linux executable as bombo-city-linux.

## Controls
| Action | Keyboard / mouse | Touch |
|---|---|---|
| Move | WASD / arrows | Left virtual joystick |
| Aim / fire | Mouse move / left click | FIRE |
| Enter / exit vehicle | E | CAR |
| Reload | R | RLD |
| Switch weapon | 1–4 / Q | GUN |
| Jump / dodge | Space | JUMP |
| Pause | Esc | Pause overlay |
| GPS map | M | MAP |
| Weapon shop | B | SHOP |
| Start car delivery | D | CAR DELIVERY |

## Native game systems in this milestone
- Large procedural grid city with downtown, residential, commercial, industrial, military, airport and harbor districts.
- Player movement, health, cash, wanted stars, HUD and weapon ammunition.
- Pistol, SMG, shotgun, assault rifle, RPG-7, light machinegun and double machinegun.
- Civilian, gang and police NPC behaviours.
- Road traffic, enter / exit vehicles and arcade driving.
- Aircraft with runway run-up, take-off, altitude and landing states.
- Gang territory guards, capture progress and cash rewards.
- GPS destination, minimap and full-screen city map.
- Car delivery activity, weapon shop, pause, restart and automatic save / restore.
- Touch joystick and on-screen action controls.

## Project layout
- assets/atlases: original sprite and ground atlas output.
- include/bombo: public C interfaces.
- src/main.cpp and src/main_part*.inc: native game implementation.
- src/collision.c: C collision and math helpers.
- tests: C unit tests.
- tools/extract_assets.py: embedded atlas extractor.
- .github/workflows: Linux build and test workflow.

## Status
This is the first native migration milestone, not a claim of complete 1:1 parity with every behaviour in the browser game. Core systems and the 2.5D renderer are in place; visual verification, tuning, more detailed vehicle/NPC behaviour, and further low-end performance work remain for the next iterations.
