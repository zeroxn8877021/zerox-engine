#!/usr/bin/env python3
"""Generate Zex Engine branding PNGs (splash, app icon, Android launcher icons).

Run from repo root before building:
    python3 tools/zex/make_branding.py
Requires Pillow (pip install pillow). Draws dark red velvet circle + white Z.
"""
import os
from PIL import Image, ImageDraw, ImageFont

VELVET = (92, 10, 22, 255)      # #5c0a16
BG = (26, 5, 8, 255)            # #1a0508
WHITE = (245, 233, 235, 255)    # #f5e9eb
ROOT = os.getcwd()


def font(size):
    for path in ("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
                 "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf"):
        if os.path.exists(path):
            return ImageFont.truetype(path, size)
    return ImageFont.load_default()


def draw_z(draw, cx, cy, r):
    # Z polygon matching icon.svg proportions (viewBox 256, Z from 62..194, 58..198)
    s = (2 * r) / 256.0
    pts = [(62, 58), (194, 58), (104, 170), (194, 170), (194, 198),
           (62, 198), (152, 86), (62, 86)]
    draw.polygon([(cx - r + x * s, cy - r + y * s) for x, y in pts], fill=WHITE)


def logo(size, bg=None):
    img = Image.new("RGBA", (size, size), bg or (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    pad = int(size * 0.02)
    d.ellipse([pad, pad, size - pad, size - pad], fill=VELVET)
    draw_z(d, size // 2, size // 2, int(size * 0.48))
    return img


def splash(w=1280, h=720):
    img = Image.new("RGBA", (w, h), BG)
    d = ImageDraw.Draw(img)
    r = int(h * 0.22)
    cx, cy = w // 2, int(h * 0.40)
    d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=VELVET)
    draw_z(d, cx, cy, int(r * 0.96))
    f1, f2 = font(int(h * 0.09)), font(int(h * 0.035))
    d.text((cx, int(h * 0.72)), "ZEX ENGINE", font=f1, fill=WHITE, anchor="mm")
    d.text((cx, int(h * 0.82)), "by Paras Sharma - Zex Studio", font=f2,
           fill=(185, 138, 146, 255), anchor="mm")
    return img


def save(img, rel):
    path = os.path.join(ROOT, rel)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    img.save(path)
    print("wrote", rel, img.size)


def main():
    save(splash(), "main/splash.png")
    save(logo(512), "main/app_icon.png")
    # Android launcher icons wherever they exist in the editor app.
    base = "platform/android/java/editor/src/main/res"
    sizes = {"mipmap-mdpi": 48, "mipmap-hdpi": 72, "mipmap-xhdpi": 96,
             "mipmap-xxhdpi": 144, "mipmap-xxxhdpi": 192}
    for folder, size in sizes.items():
        d = os.path.join(ROOT, base, folder)
        if not os.path.isdir(d):
            continue
        for name in os.listdir(d):
            if name.endswith(".png") and ("launcher" in name or "themed_icon" in name or "ic_" in name):
                save(logo(size, bg=BG), os.path.join(base, folder, name))
    print("Zex branding done.")


if __name__ == "__main__":
    main()
