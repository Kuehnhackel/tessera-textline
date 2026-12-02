"""store.png for the Text line plugin, without the bench (it needs a compiler this machine lacks).

    python tools/make_store_image.py <tessera-plugins checkout> <tessera checkout>

It borrows the frame, the shadows, the mark and the words of tessera-plugins' tools/store_image.py, so the picture
looks like every other plugin's, and draws the three pages itself: tiles of the plugin with the screen's own font
(Roboto), bold drawn as the firmware draws it (the same words twice, a hair apart) and the underline under them.
"""
import json
import os
import sys
from pathlib import Path

from PIL import Image, ImageDraw

HERE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(sys.argv[1]).resolve() / 'tools'))
os.environ['TESSERA_TREE'] = str(Path(sys.argv[2]).resolve())
import store_image as si  # noqa: E402

LIGHT = {'ground': (232, 232, 230), 'card': (255, 255, 255), 'ink': (17, 17, 17), 'muted': (110, 114, 122),
         'accent': si.MARK['blue'], 'bar': (232, 232, 230)}
DARK = {'ground': (0, 0, 0), 'card': (30, 30, 32), 'ink': (240, 240, 240), 'muted': (150, 154, 160),
        'accent': (40, 170, 235), 'bar': (0, 0, 0)}


def line(draw, box, text, size, weight=400, bold=False, underline=False, align='center', role='ink', look=LIGHT):
    """One tile's line, as the plugin lays it out: in the middle of the tile's height, left, centred or right."""
    face = si.font(weight, size)
    x0, y0, x1, y1 = box
    pad = round(size * 0.35) + 24
    width = face.getlength(text)
    x = {'left': x0 + pad, 'right': x1 - pad - width}.get(align, (x0 + x1 - width) / 2)
    y = (y0 + y1) / 2
    colour = look[role]
    offset = max(2, round(size / 22)) if bold else 0
    for dx in ((0, offset) if bold else (0,)):
        draw.text((x + dx, y), text, font=face, fill=colour, anchor='lm')
        if underline:
            under = y + size * 0.42
            draw.line((x + dx, under, x + dx + width, under), fill=colour, width=max(2, round(size / 14)))


def page(size, columns, rows, look, tiles, clock='08:33', date='Wed 2 Dec'):
    w, h = size
    img = Image.new('RGB', size, look['ground'])
    draw = ImageDraw.Draw(img)
    bar = round(h * 0.085)
    si.mark(draw, round(bar * 0.35), round(bar * 0.25), round(bar * 0.5))
    draw.text((w / 2, bar / 2), clock, font=si.font(500, round(bar * 0.42)), fill=look['ink'], anchor='mm')
    draw.text((w - bar * 0.35, bar / 2), date, font=si.font(400, round(bar * 0.3)), fill=look['muted'], anchor='rm')
    gap = round(w * 0.012)
    cw, ch = (w - gap * (columns + 1)) / columns, (h - bar - gap * (rows + 1)) / rows
    for (c, r, cs, rs), parts in tiles:
        box = (gap + c * (cw + gap), bar + gap + r * (ch + gap),
               gap + c * (cw + gap) + cs * cw + (cs - 1) * gap, bar + gap + r * (ch + gap) + rs * ch + (rs - 1) * gap)
        parts = dict(parts)
        card = parts.pop('card', None)   # a card colour of the option Background (core.py, TILE_BACKGROUNDS)
        draw.rounded_rectangle(box, round(gap * 1.6), fill=card or look['card'])
        line(draw, box, look=look, **parts)
    return img


def main():
    large = page((2560, 1600), 4, 3, LIGHT, [
        ((0, 0, 4, 1), dict(text='Welcome home', size=200, weight=500, bold=True)),
        ((0, 1, 1, 1), dict(text='Hi', size=110, weight=500)),
        ((1, 1, 2, 1), dict(text='4.5 °C', size=150, weight=500, bold=True, role='accent', card=(0xD9, 0xEA, 0xFB))),
        ((3, 1, 1, 1), dict(text='Rain', size=110, weight=500, role='muted')),
        ((0, 2, 1, 1), dict(text='Gym', size=110, weight=500, bold=True)),
        ((1, 2, 2, 1), dict(text='Kitchen', size=130, weight=500, underline=True, card=(0xFF, 0xF0, 0xC2))),
        ((3, 2, 1, 1), dict(text='Mon', size=110, weight=500, role='muted', underline=True)),
    ])
    small = page((960, 960), 2, 2, DARK, [
        ((0, 0, 2, 1), dict(text='Departure 8:00', size=110, weight=500, bold=True, underline=True, role='accent')),
        ((0, 1, 2, 1), dict(text='Bins tonight', size=90, weight=500, underline=True, align='right')),
    ])
    tiny = page((640, 480), 2, 2, LIGHT, [
        ((0, 0, 2, 1), dict(text='Good morning', size=70, weight=500, bold=True)),
        ((0, 1, 2, 1), dict(text='Wash day', size=60, underline=True, role='accent', card=(0xD9, 0xEE, 0xDC))),
    ])
    app = json.loads((HERE / 'translations' / 'en.json').read_text(encoding='utf-8'))['app']
    image = si.picture(large, small, tiny, None, None, app['name'], app['summary'])
    print('store.png', si.save(image, HERE / 'store.png'), 'bytes')


if __name__ == '__main__':
    main()
