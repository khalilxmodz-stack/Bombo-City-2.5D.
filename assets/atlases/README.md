# Original KIX CITY texture atlases

The browser build embeds four original WebP atlases as base64 variables. To restore the exact artwork in this native port:

1. Copy the original \`index.html\` into \`assets/source/index.html\`.
2. Install Pillow: \`python3 -m pip install Pillow\`.
3. Run \`python3 tools/extract_assets.py assets/source/index.html --output assets/atlases\`.
4. Re-run CMake. CMake also performs this extraction automatically when the source HTML is present during configuration.

The extractor creates \`sprites.png\`, \`ground.png\`, \`extra.png\` and \`walk.png\`. It uses nearest-neighbour resizing and palette quantization to keep the textures compact for low-memory systems.

Without these optional extracted files, the game starts with fallback geometric art and logs a warning.
