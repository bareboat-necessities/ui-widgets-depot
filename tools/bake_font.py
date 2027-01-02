#!/usr/bin/env python3
# Copyright (c) 2026 Mikhail Grushinskiy

"""Bake two weights of several fonts into a signed distance field atlas.

    python3 -m pip install fonttools pillow numpy scipy
    python3 tools/bake_font.py src/text/font_data.inc \\
        --regular Montserrat-Medium.ttf NotoSans-Medium.ttf NotoSansArabic-Medium.ttf NotoSansCJK-Medium.ttc \\
        --bold Montserrat-Bold.ttf NotoSans-Bold.ttf NotoSansArabic-Bold.ttf NotoSansCJK-Bold.ttc

Each character comes from the first font that has it, except that Greek starts at
the second, because Montserrat has only a few Greek letters for use as symbols.
The library needs neither Python nor the font files. Run this after a translation
in src/text/messages_*.inc uses a new Chinese, Japanese or Korean character, or to
change the faces, their size or the character set. --text adds the characters of
a file, such as one with the application's own Chinese texts.
"""
import argparse
import multiprocessing
import pathlib
import re
import unicodedata

import numpy as np
from fontTools.ttLib import TTCollection, TTFont
from PIL import Image, ImageDraw, ImageFont
from scipy.ndimage import distance_transform_edt

EM = 26          # Atlas texels per em.
SPREAD = 3       # Distance range on each side of an outline, in texels.
OVERSAMPLE = 16  # Outline raster density for the distance transform.
WIDTH = 1024

JAPANESE, KOREAN, CHINESE = 0, 1, 2  # Faces of a Noto Sans CJK collection.
DIGITS = ["0123456789", "٠١٢٣٤٥٦٧٨٩", "۰۱۲۳۴۵۶۷۸۹"]
TEXTS = pathlib.Path(__file__).resolve().parent.parent / "src" / "text"
MESSAGES = [TEXTS / "messages_basic.inc", TEXTS / "messages_marine.inc"]


def span(first, last):
    return {chr(c) for c in range(first, last + 1)}


def alphabets():
    characters = span(0x20, 0x7E) | span(0xA1, 0x17F) | set("–—‘’“”•…−≤≥ȘșȚțẞ") | set("".join(DIGITS))
    characters |= span(0x400, 0x45F) | set("Ґґ")  # Cyrillic
    characters |= span(0x384, 0x3CE) - {"\u038b", "\u038d", "\u03a2"}  # Greek
    # Arabic letters in the joined forms that src/text/shaping.cpp chooses.
    characters |= span(0xFE80, 0xFEFC) | span(0xFB56, 0xFB59) | span(0xFB7A, 0xFB7D) | span(0xFB8A, 0xFB8B)
    characters |= span(0xFB8E, 0xFB95) | span(0xFBFC, 0xFBFF) | set("،؛؟٪٫٬ـ")
    characters |= span(0x3041, 0x3096) | span(0x30A1, 0x30FC) | set("、。「」，")  # Kana
    return characters - {"\xad"}


def joins(character):
    """Whether src/text/shaping.cpp replaces this Arabic letter by a joined form or leaves out this mark."""
    return "\u0600" <= character <= "\u06ff" and unicodedata.category(character) in ("Lo", "Mn")


def messages():
    """The characters of each language in the catalogue that are drawn as they are."""
    texts = {}
    catalogue = "".join(path.read_text(encoding="utf-8") for path in MESSAGES)
    for text, language in re.findall(r'^  "(.*)", // (\w+)$', catalogue, re.MULTILINE):
        texts.setdefault(language, set()).update(text)
    return {language: {c for c in used if not joins(c) and c != "\u200c"} for language, used in texts.items()}


class Face:
    """One weight, as a list of fonts to try in turn."""

    def __init__(self, paths):
        self.fonts = []  # (path, index in a collection, characters to glyph names)
        for path in paths:
            if path.endswith(".ttc"):
                fonts = TTCollection(path).fonts
                self.cjk = [(path, i, fonts[i].getBestCmap()) for i in (JAPANESE, KOREAN, CHINESE)]
            else:
                self.fonts.append((path, 0, TTFont(path).getBestCmap()))

    def source(self, character):
        greek = "\u0370" <= character <= "\u03ff"
        for path, index, characters in self.fonts[1 if greek else 0:]:
            if ord(character) in characters:
                return path, index
        kana, hangul = "\u3040" <= character <= "\u30ff", "\uac00" <= character <= "\ud7a3"
        path, index, characters = self.cjk[JAPANESE if kana else KOREAN if hangul else CHINESE]
        if ord(character) not in characters:
            raise SystemExit(f"no font has U+{ord(character):04X} {character}")
        return path, index

    def differs_in_japanese(self, character):
        japanese, chinese = self.cjk[JAPANESE][2], self.cjk[CHINESE][2]
        return "\u2e80" <= character and ord(character) in japanese and japanese[ord(character)] != chinese.get(ord(character))


opened = {}


def bake(task):
    path, index, character = task
    if (path, index) not in opened:
        # The basic layout leaves the joined forms of Arabic letters as they are.
        opened[path, index] = ImageFont.truetype(path, EM * OVERSAMPLE, index, layout_engine=ImageFont.Layout.BASIC)
    font = opened[path, index]
    advance = font.getlength(character)
    left, top, right, bottom = font.getbbox(character, anchor="ls")
    shift = 0.0
    for digits in DIGITS:
        if character in digits:
            # Equal widths keep a changing readout from jittering.
            tabular = max(font.getlength(d) for d in digits)
            shift, advance = (tabular - advance) / 2, tabular
    if right <= left or bottom <= top:
        return ord(character), None, 0, 0, advance / OVERSAMPLE
    x0 = int(np.floor(left / OVERSAMPLE)) - SPREAD
    y0 = int(np.floor(top / OVERSAMPLE)) - SPREAD
    x1 = int(np.ceil(right / OVERSAMPLE)) + SPREAD
    y1 = int(np.ceil(bottom / OVERSAMPLE)) + SPREAD
    size = ((x1 - x0) * OVERSAMPLE, (y1 - y0) * OVERSAMPLE)
    image = Image.new("L", size, 0)
    ImageDraw.Draw(image).text((-x0 * OVERSAMPLE, -y0 * OVERSAMPLE), character, font=font, fill=255, anchor="ls")
    inside = np.asarray(image) >= 128
    distance = distance_transform_edt(inside) - distance_transform_edt(~inside)
    # Average the four samples around each texel centre.
    half = OVERSAMPLE // 2
    rows, columns = np.arange(y1 - y0) * OVERSAMPLE + half, np.arange(x1 - x0) * OVERSAMPLE + half
    centre = sum(distance[np.ix_(rows - j, columns - i)] for j in (0, 1) for i in (0, 1)) / 4 / OVERSAMPLE
    field = np.clip(np.round((centre / (2 * SPREAD) + 0.5) * 255), 0, 255).astype(np.uint8)
    return ord(character), field, x0 + shift / OVERSAMPLE, y0, advance / OVERSAMPLE


def cap_height(path):
    font = ImageFont.truetype(path, EM * OVERSAMPLE, layout_engine=ImageFont.Layout.BASIC)
    return -font.getbbox("H", anchor="ls")[1] / OVERSAMPLE


def pack(tables):
    items = [(table, i) for table, glyphs in enumerate(tables) for i, g in enumerate(glyphs) if g[1] is not None]
    items.sort(key=lambda item: -tables[item[0]][item[1]][1].shape[0])
    places, x, y, row = {}, 0, 0, 0
    for table, i in items:
        height, width = tables[table][i][1].shape
        if x + width > WIDTH:
            x, y, row = 0, y + row, 0
        places[table, i] = (x, y)
        x, row = x + width, max(row, height)
    height = (y + row + 7) // 8 * 8
    atlas = np.zeros((height, WIDTH), np.uint8)
    for (table, i), (x, y) in places.items():
        field = tables[table][i][1]
        atlas[y : y + field.shape[0], x : x + field.shape[1]] = field
    return atlas, places


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("output")
    parser.add_argument("--regular", nargs="+", required=True, metavar="FONT")
    parser.add_argument("--bold", nargs="+", required=True, metavar="FONT")
    parser.add_argument("--text", help="also bake the characters of this UTF-8 file")
    parser.add_argument("--preview", help="also write the atlas as an image")
    options = parser.parse_args()

    used = messages()
    extra = set(pathlib.Path(options.text).read_text(encoding="utf-8")) if options.text else set()
    extra = {c for c in extra if c.isprintable() and not joins(c)}
    characters = sorted(alphabets().union(extra, *used.values()))
    faces = [Face(options.regular), Face(options.bold)]
    tasks = []
    for face in faces:
        tasks.append([(*face.source(c), c) for c in characters])
        japanese = sorted(c for c in used["ja"] | extra if face.differs_in_japanese(c))
        tasks.append([(*face.cjk[JAPANESE][:2], c) for c in japanese])
    with multiprocessing.Pool() as pool:
        tables = [pool.map(bake, table, chunksize=8) for table in tasks]
    atlas, places = pack(tables)
    if options.preview:
        Image.fromarray(atlas).save(options.preview)
    with open(options.output, "w", encoding="ascii", newline="\n") as out:
        out.write("// Generated by tools/bake_font.py from Montserrat and Noto Sans (SIL Open Font License 1.1).\n")
        out.write("// See third_party/montserrat/OFL.txt and third_party/noto/OFL.txt. Do not edit.\n")
        for weight, paths in (("regular", options.regular), ("bold", options.bold)):
            out.write(f"constexpr float {weight}_cap_height = {cap_height(paths[0]) / EM:.5f}f;\n")
        for table, name in enumerate(("regular_glyphs", "regular_japanese", "bold_glyphs", "bold_japanese")):
            out.write(f"constexpr Glyph {name}[] = {{\n")
            for i, (code, field, left, top, advance) in enumerate(tables[table]):
                x, y = places.get((table, i), (0, 0))
                height, width = field.shape if field is not None else (0, 0)
                out.write(f"{{0x{code:x},{x},{y},{width},{height},{left:.3f}f,{top:.3f}f,{advance:.3f}f}},\n")
            out.write("};\n")
        out.write(f"constexpr int atlas_width = {atlas.shape[1]}, atlas_height = {atlas.shape[0]};\n")
        out.write(f"constexpr float atlas_em = {EM}, atlas_spread = {SPREAD};\n")
        # Little-endian words keep the source compact.
        words = atlas.reshape(-1).view("<u8")
        out.write("alignas(8) constexpr std::uint64_t atlas_words[] = {\n")
        for start in range(0, len(words), 8):
            out.write(",".join(f"0x{int(w):x}" for w in words[start : start + 8]) + ",\n")
        out.write('#include "icon_data.inc"\n')
        out.write("};\n")
    print(f"{len(characters)} characters per weight and {len(tables[1])} Japanese shapes, "
          f"atlas {atlas.shape[1]}x{atlas.shape[0]}, {atlas.size / 1024:.0f} KiB")


if __name__ == "__main__":
    main()
