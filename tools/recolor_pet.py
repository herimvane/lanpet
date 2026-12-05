"""Make a colour variant of a pet pack: a quick second pet for testing the pet switcher,
or the start of a real variant.

    python tools/recolor_pet.py sprites/xiaoju sprites-extra/huituanzi --id huituanzi --name 灰团子

Orange fur becomes grey (same lightness, so the stripes stay), the red scarf becomes blue,
cream and outlines are kept. Needs Pillow and numpy.
"""
import argparse
import json
import os
import shutil

import numpy as np
from PIL import Image


def rgb_to_hsv(rgb):
    r, g, b = rgb[..., 0], rgb[..., 1], rgb[..., 2]
    mx = rgb.max(-1)
    mn = rgb.min(-1)
    d = mx - mn
    h = np.zeros_like(mx)
    nz = d > 1e-6
    rm = nz & (mx == r)
    gm = nz & (mx == g) & ~rm
    bm = nz & ~rm & ~gm
    h[rm] = ((g - b)[rm] / d[rm]) % 6
    h[gm] = (b - r)[gm] / d[gm] + 2
    h[bm] = (r - g)[bm] / d[bm] + 4
    h = h * 60
    s = np.where(mx > 1e-6, d / np.maximum(mx, 1e-6), 0)
    return h, s, mx


def hsv_to_rgb(h, s, v):
    c = v * s
    hp = (h % 360) / 60
    x = c * (1 - np.abs(hp % 2 - 1))
    z = np.zeros_like(h)
    conds = [(hp < 1), (hp < 2), (hp < 3), (hp < 4), (hp < 5), (hp <= 6)]
    rs = [c, x, z, z, x, c]
    gs = [x, c, c, x, z, z]
    bs = [z, z, x, c, c, x]
    r = np.select(conds, rs)
    g = np.select(conds, gs)
    b = np.select(conds, bs)
    m = v - c
    return np.stack([r + m, g + m, b + m], -1)


def recolor(img):
    a = np.asarray(img.convert("RGBA")).astype(np.float32) / 255
    rgb, alpha = a[..., :3], a[..., 3:]
    h, s, v = rgb_to_hsv(rgb)
    out = rgb.copy()
    # orange / ginger fur: hue 12-50, clearly saturated -> neutral grey, slightly cool
    fur = (h >= 12) & (h <= 50) & (s > 0.28)
    grey = v * 0.82
    out[fur] = np.stack([grey[fur] * 0.97, grey[fur] * 0.99, grey[fur] * 1.04], -1).clip(0, 1)
    # red scarf: hue < 12 or > 340, saturated -> blue
    scarf = ((h < 12) | (h > 340)) & (s > 0.55) & (v > 0.35) & (v < 0.9)  # not the light pink blush
    out[scarf] = hsv_to_rgb(np.full(h[scarf].shape, 212.0), s[scarf] * 0.85, v[scarf])
    res = np.concatenate([out, alpha], -1)
    return Image.fromarray((res * 255).round().astype(np.uint8), "RGBA")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("dst")
    ap.add_argument("--id", required=True)
    ap.add_argument("--name", required=True)
    args = ap.parse_args()
    os.makedirs(args.dst, exist_ok=True)
    for f in sorted(os.listdir(args.src)):
        p = os.path.join(args.src, f)
        if f.endswith(".png") and not f.startswith(("reference", "check", "xiaoju_reference")):
            recolor(Image.open(p)).save(os.path.join(args.dst, f), optimize=True)
            print("recoloured", f)
    meta = {}
    mp = os.path.join(args.src, "pet.json")
    if os.path.exists(mp):
        with open(mp, encoding="utf-8") as fh:
            meta = json.load(fh)
    meta.update({"id": args.id, "name": args.name, "version": "0.1",
                 "description": "由「%s」改色生成的灰色版本。" % meta.get("name", "原宠物")})
    with open(os.path.join(args.dst, "pet.json"), "w", encoding="utf-8") as fh:
        json.dump(meta, fh, ensure_ascii=False, indent=4)
    print("wrote", os.path.join(args.dst, "pet.json"))


if __name__ == "__main__":
    main()
