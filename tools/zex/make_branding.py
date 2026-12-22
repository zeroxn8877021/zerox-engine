#!/usr/bin/env python3
"""Generate Zex Engine branding (splash, app icon, Android launcher icons,
editor icon recolour, visible-name cleanup) before building.

Run from repo root:  python3 tools/zex/make_branding.py
Requires Pillow. Dark red velvet circle + white Z logo, by Paras Sharma (Zex Studio).
Splash: plain halka safed background, beech mein sirf logo + ZEX ENGINE + by Paras Sharma.

v2 fix: the Android editor resources are .webp files named icon.webp /
icon_foreground.webp / splash_icon.webp (not .png *launcher*), so v1 replaced
nothing and the APK shipped the blue Godot robot.

v3 fix: write every replaced Android icon/splash as .png (icon.png,
icon_foreground.png, splash_icon.png, ...) at its existing size and DELETE
the old .webp twin, so the resource compiler never sees icon.png and
icon.webp fighting over the same resource name, and no stale blue Godot
.webp can slip into the APK. Only .webp files that got a .png replacement
are removed. Fails loudly if it replaced too few files.

v4: theme preset naam "Godot 2/Godot 3" -> "Zex Classic/Zex Modern", bacha
hua visible "Godot Engine" naam/website cleanup (LICENSE/AUTHORS nahi
chhoota), app naam se "(debug)" suffix hatao, aur Zex addons (Z Block
Scripting, Touch Controls, AI Agent) APK assets ke andar ship karo.

v5 fix (run #14 verify fail): app naam phir bhi "Zex Engine (debug)" tha,
kyunki "(debug)" kisi string mein nahi hai - ye editor/build.gradle mein
manifestPlaceholders editorBuildSuffix: " (debug)" se judta hai, aur
.gradle files jaan-bujh kar scan se bahar hain. Ab sirf wohi ek exact
line badalti hai. Saath mein theme preset ki comma-list
("Zex Velvet,Default,Breeze Dark,Godot 2,Godot 3,...") aur docs/
contributing subdomain links bhi Zex ho jate hain - quoted "Godot 2"
wala replacement comma-list ko chhoota hi nahi tha.

v6: bacha hua visible bare "Godot" naam (dialog/tooltip/settings/
export labels) bhi Zex, aur PROTECTED_PHRASES: mirrorlist/
versions.json wale functional URL aur About/copyright attribution
("Godot Engine contributors", "Based on Godot Engine (MIT
license)") generic replacement se bache rehte hain - pehle
mirrorlist URL toot jata tha aur copyright header bhi badal
jata tha. Bare "godotengine.org" ab bhi kabhi nahi badalta.
"""
import os
import shutil
import sys

from PIL import Image, ImageDraw, ImageFont

VELVET = (92, 10, 22, 255)        # #5c0a16
VELVET_BRIGHT = (193, 18, 47, 255)  # #c1122f
BG = (250, 248, 248, 255)         # plain halka safed, red velvet background NAHI
INK = (40, 8, 14, 255)            # splash text, plain background par saaf dikhe
WHITE = (245, 233, 235, 255)      # #f5e9eb
ROOT = os.getcwd()
replaced = []


def font(size):
    for path in ("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
                 "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf"):
        if os.path.exists(path):
            return ImageFont.truetype(path, size)
    return ImageFont.load_default()


def draw_z(draw, cx, cy, r, fill=WHITE):
    s = (2 * r) / 256.0
    pts = [(62, 58), (194, 58), (104, 170), (194, 170), (194, 198),
           (62, 198), (152, 86), (62, 86)]
    draw.polygon([(cx - r + x * s, cy - r + y * s) for x, y in pts], fill=fill)


def logo(size, bg=None, scale=0.98):
    img = Image.new("RGBA", (size, size), bg or (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    r = int(size * scale / 2)
    cx = cy = size // 2
    d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=VELVET)
    d.ellipse([cx - r, cy - r, cx + r, cy + r], outline=VELVET_BRIGHT,
              width=max(1, size // 64))
    draw_z(d, cx, cy, int(r * 0.96))
    return img


def monochrome(size):
    img = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    r = int(size * 0.36)
    draw_z(d, size // 2, size // 2, r, fill=(255, 255, 255, 255))
    return img


def splash(w=1920, h=1080):
    # Paras ka order: beech mein sirf logo aur naam, peeche plain background.
    img = Image.new("RGBA", (w, h), BG)
    d = ImageDraw.Draw(img)
    r = int(h * 0.22)
    cx, cy = w // 2, int(h * 0.40)
    d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=VELVET)
    d.ellipse([cx - r, cy - r, cx + r, cy + r], outline=VELVET_BRIGHT,
              width=max(2, h // 180))
    draw_z(d, cx, cy, int(r * 0.96))
    d.text((cx, int(h * 0.72)), "ZEX ENGINE", font=font(int(h * 0.09)),
           fill=INK, anchor="mm")
    d.text((cx, int(h * 0.82)), "by Paras Sharma",
           font=font(int(h * 0.035)), fill=(110, 60, 70, 255), anchor="mm")
    return img


def save(img, rel):
    path = os.path.join(ROOT, rel)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    img.save(path)
    replaced.append(rel)
    print("wrote", rel, img.size)


def existing_size(path, fallback):
    try:
        with Image.open(path) as im:
            return im.size
    except Exception:
        return fallback


def replace_android_icons():
    """Replace every launcher/splash image in Android res folders with a
    Zex .png at the same size; delete the old .webp twin afterwards."""
    count = 0
    for base, _dirs, files in os.walk(os.path.join(ROOT, "platform/android")):
        if os.sep + "res" not in base:
            continue
        for name in files:
            low = name.lower()
            if not low.endswith((".png", ".webp")):
                continue
            stem = low.rsplit(".", 1)[0]
            if not (stem.startswith(("icon", "ic_", "splash", "themed_icon"))
                    or "launcher" in stem):
                continue
            path = os.path.join(base, name)
            rel = os.path.relpath(path, ROOT)
            w, h = existing_size(path, (192, 192))
            size = max(w, h)
            if "background" in stem:
                img = Image.new("RGBA", (w, h), BG)
            elif "monochrome" in stem:
                img = monochrome(size)
            elif "foreground" in stem:
                # Adaptive-icon foreground: keep logo inside the safe zone.
                img = logo(size, scale=0.66)
            elif "splash" in stem and w > h * 1.2:
                # Wide branding banner (splash_branding_image): full splash.
                img = splash(w, h)
            elif "splash" in stem:
                img = logo(size, scale=0.80)
            else:
                img = logo(size, bg=BG)
            if img.size != (w, h):
                img = img.resize((w, h))
            # Always write .png; remove the .webp twin so aapt does not
            # hit a duplicate-resource error (icon.png vs icon.webp).
            png_rel = os.path.splitext(rel)[0] + ".png"
            save(img, png_rel)
            if low.endswith(".webp"):
                os.remove(path)
                print("removed old", rel)
            count += 1
    return count


def replace_vr_splash():
    count = 0
    for base, _dirs, files in os.walk(ROOT):
        if ".git" in base:
            continue
        for name in files:
            if name == "vr_splash.png":
                path = os.path.join(base, name)
                w, h = existing_size(path, (800, 600))
                save(splash(w, h), os.path.relpath(path, ROOT))
                count += 1
    return count


# Godot blue palette -> Zex velvet palette, for the small editor SVG icons.
SVG_RECOLOUR = {
    "#478cbf": "#c1122f", "#478CBF": "#C1122F",
    "#5a9bd4": "#e5384f", "#699ce8": "#e5384f",
    "#466f9e": "#8a0f26", "#7fb2e0": "#ff5c73",
}


def recolour_editor_icons():
    count = 0
    for folder in ("editor/icons", "editor/themes", "scene/resources"):
        root = os.path.join(ROOT, folder)
        if not os.path.isdir(root):
            continue
        for base, _dirs, files in os.walk(root):
            for name in files:
                if not name.endswith(".svg"):
                    continue
                path = os.path.join(base, name)
                with open(path, encoding="utf-8", errors="ignore") as f:
                    text = f.read()
                new = text
                for old, repl in SVG_RECOLOUR.items():
                    new = new.replace(old, repl)
                if new != text:
                    with open(path, "w", encoding="utf-8") as f:
                        f.write(new)
                    count += 1
    print("recoloured editor SVG icons:", count)
    return count


# Visible-name cleanup in editor/main sources. LICENSE / AUTHORS / copyright
# notices are deliberately NOT touched (MIT notice must stay).
TEXT_REPLACEMENTS = [
    # Exact lambe URL pehle, warna generic wala inhe aadha badal kar
    # toota hua link bana deta hai. mirrorlist/versions.json yahan
    # NAHI hain - wo functional hain, PROTECTED_PHRASES mein hain.
    ("https://godotengine.org/fbx-import",
     "https://github.com/zeroxn8877021/zerox-engine"),
    ("https://godotengine.org/download/archive/",
     "https://github.com/zeroxn8877021/zerox-engine/"),
    ("https://github.com/godotengine/godot",
     "https://github.com/zeroxn8877021/zerox-engine"),
    ("Godot Engine logo", "Zex Engine logo"),
    ("default Godot cycle methods", "default Zex cycle methods"),
    ("https://godotengine.org", "https://github.com/zeroxn8877021/zerox-engine"),
    ("http://godotengine.org", "https://github.com/zeroxn8877021/zerox-engine"),
    # Docs/contributing subdomain bhi Zex repo par (sirf pura URL badalta
    # hai, package naam org.godotengine ko haath nahi lagta).
    ("https://docs.godotengine.org", "https://github.com/zeroxn8877021/zerox-engine"),
    ("https://contributing.godotengine.org", "https://github.com/zeroxn8877021/zerox-engine"),
    # NOTE: bare "godotengine.org" kabhi mat badlo - ye Android package
    # naam (org.godotengine.editor) aur Maven dependency
    # (org.godotengine:godot-...) mein hai, badalne se Gradle build toot jata hai.
    ("Unable to set up the Godot Engine!", "Unable to set up Zex Engine!"),
    # Theme preset naam bhi Zex (definition + settings dono jagah ek saath
    # badalta hai, kyunki pura editor folder scan hota hai).
    ('"Godot 2"', '"Zex Classic"'),
    ('"Godot 3"', '"Zex Modern"'),
    # Settings dropdown ki comma-list mein naam bina quotes ke hain
    # ("Zex Velvet,Default,Breeze Dark,Godot 2,Godot 3,Gray,..."), isliye
    # upar wala quoted replacement use chhoota hi nahi tha (run #14).
    ("Godot 2,Godot 3", "Zex Classic,Zex Modern"),
    ("Default,Godot 2,Custom", "Default,Zex Classic,Custom"),
    ("'Godot 2'", "'Zex Classic'"),
    # Bacha hua visible "Godot Engine" naam (class naam GodotEngine ko
    # haath nahi lagta, usme space nahi hai). LICENSE/AUTHORS alag se bache
    # hue hain, copyright notice waisa hi rehta hai.
    # Bacha hua visible bare "Godot" naam: dialog, tooltip, settings
    # dropdown, export labels. Sirf pure phrase badalte hain - icon
    # naam "Godot"/"GodotFile", value "GodotPhysics3D", project.godot
    # file naam aur converter ke Godot 3 -> 4 wale aitihasik sandesh
    # jaan-bujh kar nahi chhoote (wo factual hain, badalna jhooth hoga).
    ("Open Godot online documentation", "Open Zex online documentation"),
    ("in Godot online documentation", "in Zex online documentation"),
    ("Files have been modified outside Godot",
     "Files have been modified outside Zex Engine"),
    ("Godot opened the project in Recovery Mode",
     "Zex Engine opened the project in Recovery Mode"),
    ("Godot:0,Maya:1", "Zex:0,Maya:1"),
    ("Godot Feature Profile", "Zex Feature Profile"),
    ("Godot Physics (2D)", "Zex Physics (2D)"),
    ("Godot Physics (3D)", "Zex Physics (3D)"),
    ("Godot Physics backend", "Zex Physics backend"),
    ("Godot Project Pack", "Zex Project Pack"),
    ("Godot Export Templates", "Zex Export Templates"),
    ("Godot Version List", "Zex Version List"),
    ('"Godot Version"', '"Zex Version"'),
    ("current Godot version", "current Zex version"),
    ("without a Godot executable", "without a Zex executable"),
    ("(Godot executable and project data)",
     "(Zex executable and project data)"),
    ("create a Godot project", "create a Zex project"),
    ("different Godot version", "different Zex version"),
    ("upgrade it to Godot %s", "upgrade it to Zex %s"),
    ("downgrade it to Godot %s", "downgrade it to Zex %s"),
    ("unknown version of Godot", "unknown version of Zex"),
    ("version of Godot, so it can't be opened",
     "version of Zex Engine, so it can't be opened"),
    ("In Godot, 3D models", "In Zex Engine, 3D models"),
    ("# Godot 4+ specific ignores", "# Zex 4+ specific ignores"),
    ("this Godot binary", "this Zex binary"),
    ("when compiling Godot", "when compiling Zex"),
    ("Godot Engine", "Zex Engine"),
    # App naam seedha "Zex Engine", debug suffix nahi.
    ("Zex Engine (debug)", "Zex Engine"),
]
# Ye phrase generic replacement se BACHE rehne chahiye:
# - mirrorlist/versions.json: functional URL, badalne se export
#   template download aur update check toot jata hai.
# - contributors/Based on...: MIT attribution, About dialog aur har
#   file ke copyright header mein hai, wo Zex nahi banna chahiye.
PROTECTED_PHRASES = [
    "https://godotengine.org/mirrorlist/",
    "https://godotengine.org/versions.json",
    "Based on Godot Engine (MIT license)",
    "Godot Engine contributors",
]
TEXT_FOLDERS = ("editor", "main", "core/config",
                "modules/gdscript/editor/script_templates",
                "platform/android/java/editor", "platform/android/java/lib")


def clean_visible_names():
    count = 0
    for folder in TEXT_FOLDERS:
        root = os.path.join(ROOT, folder)
        if not os.path.isdir(root):
            continue
        for base, _dirs, files in os.walk(root):
            for name in files:
                # .gradle/.kt/.java mat chhedo: unme package naam aur
                # dependency coordinates hain, text badalne se build tootega.
                if not name.endswith((".cpp", ".h", ".py", ".xml", ".txt", ".gd")):
                    continue
                if name.upper().startswith(("LICENSE", "AUTHORS", "COPYRIGHT")):
                    continue
                path = os.path.join(base, name)
                with open(path, encoding="utf-8", errors="ignore") as f:
                    text = f.read()
                new = text
                for i, phrase in enumerate(PROTECTED_PHRASES):
                    new = new.replace(
                        phrase, "\x00zex-protected-%d\x00" % i)
                for old, repl in TEXT_REPLACEMENTS:
                    new = new.replace(old, repl)
                for i, phrase in enumerate(PROTECTED_PHRASES):
                    new = new.replace(
                        "\x00zex-protected-%d\x00" % i, phrase)
                if new != text:
                    with open(path, "w", encoding="utf-8") as f:
                        f.write(new)
                    count += 1
                    print("name cleanup:", os.path.relpath(path, ROOT))
    print("visible-name files cleaned:", count)
    return count


def ship_zex_addons():
    """Zex addons (Z Block Scripting, Touch Controls, AI Agent) ko Android
    editor APK ke assets mein copy karo, taaki ye features APK ke andar
    maujood hon (assets/addons/zex_*), sirf repo mein na rahein."""
    src_root = os.path.join(ROOT, "addons")
    dst_root = os.path.join(
        ROOT, "platform/android/java/editor/src/main/assets/addons")
    count = 0
    if not os.path.isdir(src_root):
        print("WARNING: addons folder nahi mila, kuch ship nahi hua")
        return 0
    for name in sorted(os.listdir(src_root)):
        src = os.path.join(src_root, name)
        if not (name.startswith("zex_") and os.path.isdir(src)):
            continue
        dst = os.path.join(dst_root, name)
        if os.path.isdir(dst):
            shutil.rmtree(dst)
        shutil.copytree(src, dst)
        files = sum(len(f) for _b, _d, f in os.walk(dst))
        count += files
        print("shipped addon in APK assets:", name, files, "files")
    print("zex addon files shipped:", count)
    return count


def fix_app_name_suffix():
    """App naam seedha "Zex Engine" rakho, " (debug)" suffix hatao.

    Run #14 mein APK ka naam "Zex Engine (debug)" nikla: suffix kisi
    string resource mein nahi, editor/build.gradle ke debug buildType
    mein manifestPlaceholders editorBuildSuffix: " (debug)" se judta
    hai. .gradle files aam scan se bahar hain (package naam/dependency
    tootne ka dar), isliye yahan sirf wohi ek exact line badalti hai,
    aur kuch nahi. Line na mile aur suffix pehle se khaali bhi na ho
    to build fail karo, taaki galat naam chup-chaap ship na ho.
    """
    path = os.path.join(ROOT, "platform/android/java/editor/build.gradle")
    if not os.path.isfile(path):
        print("ERROR: editor/build.gradle nahi mila, app naam verify "
              "nahi ho sakta.", file=sys.stderr)
        sys.exit(1)
    with open(path, encoding="utf-8") as f:
        text = f.read()
    old_lines = ('editorBuildSuffix: " (debug)"',
                 'editorBuildSuffix: " (release)"')
    new = 'editorBuildSuffix: ""'
    changed = [old for old in old_lines if old in text]
    if changed:
        for old in changed:
            text = text.replace(old, new)
        with open(path, "w", encoding="utf-8") as f:
            f.write(text)
        print("app naam suffix hataya:", ", ".join(changed))
    elif new in text:
        print("app naam suffix pehle se khaali hai")
    else:
        print("ERROR: editorBuildSuffix line nahi mili, app naam mein "
              "(debug) reh sakta hai.", file=sys.stderr)
        sys.exit(1)


def main():
    save(splash(), "main/splash.png")
    save(splash(), "main/splash_editor.png")
    save(logo(512), "main/app_icon.png")
    save(logo(256, bg=BG), "icon.png")
    android = replace_android_icons()
    vr = replace_vr_splash()
    recolour_editor_icons()
    clean_visible_names()
    fix_app_name_suffix()
    ship_zex_addons()
    print("android icon/splash images replaced:", android, "| vr_splash:", vr)
    if android < 10:
        print("ERROR: too few Android icons replaced - branding would ship "
              "the old logo. Failing the build on purpose.", file=sys.stderr)
        sys.exit(1)
    print("Zex branding done.")


if __name__ == "__main__":
    main()
