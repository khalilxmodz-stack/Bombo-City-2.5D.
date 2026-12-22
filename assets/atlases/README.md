# Original texture atlases

Place these four PNG files here to package the same artwork in desktop builds and APKs:

- sprites.png
- ground.png
- extra.png
- walk.png

Keep the atlas layouts unchanged. Sprite crop coordinates in C++ are expressed in
original image pixels and converted to the compact half-resolution coordinates only
inside the renderer. Filtering is nearest-neighbour.
