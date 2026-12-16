# Home icon sources

The `*.svg` files (`viewBox="0 0 24 24"`) are the vector artwork for CrossNext's
Home menu. They rasterize directly at exact display sizes (`24`, `32`, `40`,
`48`, `64`) without crop-and-thumbnail distortion so runtime controls draw 1:1
pixel-aligned masks.

Run `python tools_local/navigation_art/generate_home.py` after changing an SVG
to regenerate `src/apps_local/ui/HomeIcons.h`. Device rendering reads those flash
masks; it does not decode SVGs or PNGs.
