import sys, os, re
import numpy as np
from PIL import Image

folder = sys.argv[1]
for name in sorted(os.listdir(folder)):
    if not name.endswith('.png') or name.startswith('xiaoju_reference'):
        continue
    im = np.array(Image.open(os.path.join(folder, name)).convert('RGBA')).astype(int)
    h, w, _ = im.shape
    m = re.search(r'_(\d+)\.png$', name)
    n = int(m.group(1)) if m else w // 512
    fw = w // n
    a = im[:, :, 3]
    r, g, b = im[:, :, 0], im[:, :, 1], im[:, :, 2]
    transparent = (a < 16).mean()
    semi = ((a >= 16) & (a < 240)).mean()
    greenish = ((a > 16) & (g > 150) & (g > r + 60) & (g > b + 60)).sum()
    rows = []
    for i in range(n):
        fa = a[:, i * fw:(i + 1) * fw] > 128
        ys, xs = np.nonzero(fa)
        if len(ys) == 0:
            rows.append('empty')
            continue
        rows.append(f'x{xs.min():3d}-{xs.max():3d} y{ys.min():3d}-{ys.max():3d}')
    print(f'{name:18s} frames={n} transp={transparent:.2f} semi={semi:.3f} green_px={greenish}')
    for i, rrow in enumerate(rows):
        print(f'    f{i + 1}: {rrow}')
