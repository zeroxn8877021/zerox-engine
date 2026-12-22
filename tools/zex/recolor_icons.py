#!/usr/bin/env python3
"""Recolour Godot-blue editor SVG icons to the Zex dark red velvet palette.

Run from repo root before building:
    python3 tools/zex/recolor_icons.py [--check]

Only blue-dominant hex colours are changed (Godot blue #478cbf, the 2D
node blue #8da5f3 and any other blue shade). Neutral greys (#e0e0e0),
the semantic 3D red (#fc7f7f) and UI green (#8eef97) are left alone, so
icon meaning stays readable. Idempotent: velvet reds are not blue, so
running it twice changes nothing the second time. No dependencies.
"""
import colorsys
import os
import re
import sys

# Known Godot blues -> exact Zex velvet shades.
EXACT = {
    "#478cbf": "#c1122f",  # Godot blue -> velvet red
    "#8da5f3": "#e5383b",  # 2D node blue -> bright velvet accent
    "#5a9bd4": "#e5383b",
    "#699ce8": "#e5383b",
    "#466f9e": "#8a0f26",  # dark blue -> deep velvet
    "#7fb2e0": "#ff5c73",  # pale blue -> pale velvet pink
    "#a4c8e8": "#ff5c73",
    "#2e6da4": "#8a0f26",
}
HEX = re.compile(r"#[0-9a-fA-F]{6}\b")
ROOTS = ("editor/icons",)


def velvet_for(hex_color):
    """Return velvet replacement for a blue hex colour, else None."""
    low = hex_color.lower()
    if low in EXACT:
        return EXACT[low]
    r, g, b = (int(low[i:i + 2], 16) / 255.0 for i in (1, 3, 5))
    # Blue-dominant only: clearly more blue than red.
    if b - r < 0.12 or b < g - 0.05:
        return None
    h, lightness, sat = colorsys.rgb_to_hls(r, g, b)
    if not (0.52 <= h <= 0.75):  # blue/cyan hue range
        return None
    # Same lightness/saturation, hue moved to velvet red (~0.975).
    nr, ng, nb = colorsys.hls_to_rgb(0.975, lightness, min(sat, 0.85))
    return "#%02x%02x%02x" % (round(nr * 255), round(ng * 255), round(nb * 255))


def main():
    check = "--check" in sys.argv
    root = os.getcwd()
    changed_files = 0
    changed_colors = 0
    for folder in ROOTS:
        base_dir = os.path.join(root, folder)
        if not os.path.isdir(base_dir):
            print("skip (missing):", folder)
            continue
        for base, _dirs, files in os.walk(base_dir):
            for name in sorted(files):
                if not name.endswith(".svg"):
                    continue
                path = os.path.join(base, name)
                with open(path, encoding="utf-8", errors="ignore") as f:
                    text = f.read()
                count = [0]

                def repl(m):
                    new = velvet_for(m.group(0))
                    if new and new.lower() != m.group(0).lower():
                        count[0] += 1
                        return new
                    return m.group(0)

                new_text = HEX.sub(repl, text)
                if new_text != text:
                    changed_files += 1
                    changed_colors += count[0]
                    print(("would recolour: " if check else "recoloured: ")
                          + os.path.relpath(path, root))
                    if not check:
                        with open(path, "w", encoding="utf-8") as f:
                            f.write(new_text)
    print("zex recolor_icons: %d file(s), %d colour(s)%s"
          % (changed_files, changed_colors, " (check only)" if check else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
