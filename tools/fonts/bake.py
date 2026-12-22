"""Turns Inter SemiBold 3.010 into one small font per text size of the menu.

The recorded menu draws its text with FreeType and light hinting: heights snap to whole pixels, widths stay as they are
and every letter advances by whole pixels. The outlines are read from FreeType once per size and stored as a TrueType
font with 64 units per pixel, so the menu needs no FreeType and shows the same letters at every scale.

Usage: python bake.py <freetype.dll> [output folder]
"""
import ctypes as ct, os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
SOURCE = os.path.join(HERE, "..", "..", "assets", "fonts", "Inter-SemiBold-3.010.ttf")
FACES = {"label": (18, 0), "field": (16, 0), "heading": (23, -.8), "tiny": (15, 0), "narrow": (17, 0)}   # size, letter spacing
RANGES = [(0x20, 0x7E), (0xA0, 0xFF), (0x400, 0x45F), (0x490, 0x491), (0x2010, 0x2026)]
LIGHT = 1 << 16                                                                                         # FT_LOAD_TARGET_LIGHT
LONG, PTR = ct.c_long, ct.c_void_p


class Generic(ct.Structure): _fields_ = [("data", PTR), ("finalizer", PTR)]
class Vector(ct.Structure): _fields_ = [("x", LONG), ("y", LONG)]
class Outline(ct.Structure): _fields_ = [("contours", ct.c_ushort), ("points", ct.c_ushort), ("point", ct.POINTER(Vector)), ("tag", ct.POINTER(ct.c_ubyte)), ("end", ct.POINTER(ct.c_ushort)), ("flags", ct.c_int)]
class Bitmap(ct.Structure): _fields_ = [("rows", ct.c_uint), ("width", ct.c_uint), ("pitch", ct.c_int), ("buffer", PTR), ("grays", ct.c_ushort), ("mode", ct.c_ubyte), ("palette_mode", ct.c_ubyte), ("palette", PTR)]
class Slot(ct.Structure): _fields_ = [("library", PTR), ("face", PTR), ("next", PTR), ("index", ct.c_uint), ("generic", Generic), ("metrics", LONG * 8), ("linear_x", LONG), ("linear_y", LONG), ("advance", Vector), ("format", ct.c_int), ("bitmap", Bitmap), ("left", ct.c_int), ("top", ct.c_int), ("outline", Outline)]
class Face(ct.Structure): _fields_ = [("faces", LONG), ("index", LONG), ("flags", LONG), ("style", LONG), ("glyphs", LONG), ("family", ct.c_char_p), ("style_name", ct.c_char_p), ("sizes", ct.c_int), ("size_list", PTR), ("charmaps", ct.c_int), ("charmap_list", PTR), ("generic", Generic), ("box", LONG * 4), ("units", ct.c_ushort), ("ascender", ct.c_short), ("descender", ct.c_short), ("height", ct.c_short), ("max_x", ct.c_short), ("max_y", ct.c_short), ("underline", ct.c_short), ("underline_size", ct.c_short), ("glyph", ct.POINTER(Slot))]
class Request(ct.Structure): _fields_ = [("type", ct.c_int), ("width", LONG), ("height", LONG), ("dpi_x", ct.c_uint), ("dpi_y", ct.c_uint)]


def check(error):
    if error:
        raise SystemExit("FreeType error %d" % error)


def read(ft, face, code):
    index = ft.FT_Get_Char_Index(face, ct.c_ulong(code))
    if code != 0xFFFF and not index:
        return None
    check(ft.FT_Load_Glyph(face, ct.c_uint(index if code != 0xFFFF else 0), ct.c_int(LIGHT)))
    slot = face.contents.glyph.contents
    o = slot.outline
    return ([(o.point[i].x, o.point[i].y, o.tag[i] & 1) for i in range(o.points)], [o.end[i] for i in range(o.contours)], slot.advance.x)


def table_glyph(points, ends):
    if not points:
        return b""
    xs, ys = [p[0] for p in points], [p[1] for p in points]
    out = struct.pack(">hhhhh", len(ends), min(xs), min(ys), max(xs), max(ys)) + struct.pack(">%dH" % len(ends), *ends) + b"\0\0"
    out += bytes(p[2] for p in points)
    for axis in (0, 1):
        last = 0
        for p in points:
            out += struct.pack(">h", p[axis] - last)
            last = p[axis]
    return out + b"\0" * (-len(out) % 4)


def font(name, size, glyphs, ascent, descent):
    """glyphs: list of (code or None, points, ends, advance in 1/64 px), sorted by code"""
    glyf, loca, hmtx = b"", [0], b""
    for _, points, ends, advance in glyphs:
        glyf += table_glyph(points, ends)
        loca.append(len(glyf))
        hmtx += struct.pack(">Hh", advance, min((p[0] for p in points), default=0))
    codes = [g[0] for g in glyphs[1:]]
    segments, start = [], 0
    for i in range(1, len(codes) + 1):
        if i == len(codes) or codes[i] != codes[i - 1] + 1:
            segments.append((codes[start], codes[i - 1], (start + 1 - codes[start]) & 0xFFFF))
            start = i
    segments.append((0xFFFF, 0xFFFF, 1))
    n = len(segments)
    power = 1 << (n.bit_length() - 1)
    pack = lambda values: struct.pack(">%dH" % n, *values)
    body = struct.pack(">HHHH", 2 * n, 2 * power, n.bit_length() - 1, 2 * (n - power)) + pack(s[1] for s in segments) + b"\0\0" + pack(s[0] for s in segments) + pack(s[2] for s in segments) + pack([0] * n)
    cmap = struct.pack(">HHHHI", 0, 1, 3, 1, 12) + struct.pack(">HHH", 4, 6 + len(body), 0) + body
    points = [p for g in glyphs for p in g[1]]
    box = (min(p[0] for p in points), min(p[1] for p in points), max(p[0] for p in points), max(p[1] for p in points))
    head = struct.pack(">IIIIHHQQhhhhHHhhh", 0x10000, 0x10000, 0, 0x5F0F3CF5, 3, size * 64, 0, 0, *box, 0, 6, 2, 1, 0)
    hhea = struct.pack(">IhhhHhhhhhhhhhhhH", 0x10000, ascent, descent, 0, max(g[3] for g in glyphs), 0, 0, box[2], 1, 0, 0, 0, 0, 0, 0, 0, len(glyphs))
    maxp = struct.pack(">IHHHHHHHHHHHHHH", 0x10000, len(glyphs), max(len(g[1]) for g in glyphs), max(len(g[2]) for g in glyphs), 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0)
    texts = {0: "Based on Inter 3.010, Copyright 2016-2020 The Inter Project Authors", 1: name, 2: "Regular", 4: name, 5: "Version 1.0", 6: name.replace(" ", ""), 13: "SIL Open Font License, Version 1.1"}
    records, store = b"", b""
    for key, text in texts.items():
        data = text.encode("utf-16-be")
        records += struct.pack(">6H", 3, 1, 0x409, key, len(data), len(store))
        store += data
    names = struct.pack(">HHH", 0, len(texts), 6 + len(records)) + records + store
    post = struct.pack(">IIhhIIIII", 0x30000, 0, 0, 0, 0, 0, 0, 0, 0)
    tables = {b"cmap": cmap, b"glyf": glyf, b"head": head, b"hhea": hhea, b"hmtx": hmtx, b"loca": struct.pack(">%dI" % len(loca), *loca), b"maxp": maxp, b"name": names, b"post": post}
    count = len(tables)
    power = 1 << (count.bit_length() - 1)
    directory, data, at = struct.pack(">IHHHH", 0x10000, count, 16 * power, count.bit_length() - 1, 16 * (count - power)), b"", 12 + 16 * count
    for tag in sorted(tables):
        raw = tables[tag] + b"\0" * (-len(tables[tag]) % 4)
        total = sum(struct.unpack(">%dI" % (len(raw) // 4), raw)) & 0xFFFFFFFF
        directory += tag + struct.pack(">III", total, at + len(data), len(tables[tag]))
        data += raw
    return directory + data


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    library = os.path.abspath(sys.argv[1])
    target = sys.argv[2] if len(sys.argv) > 2 else os.path.dirname(SOURCE)
    os.add_dll_directory(os.path.dirname(library))
    ft = ct.CDLL(library)
    ft.FT_Get_Char_Index.argtypes = [ct.POINTER(Face), ct.c_ulong]
    handle, face = PTR(), ct.POINTER(Face)()
    check(ft.FT_Init_FreeType(ct.byref(handle)))
    check(ft.FT_New_Face(handle, os.path.abspath(SOURCE).encode(), LONG(0), ct.byref(face)))
    f = face.contents
    for name, (size, spacing) in FACES.items():
        check(ft.FT_Request_Size(face, ct.byref(Request(1, 0, size * 64, 0, 0))))            # real dimensions: ascent - descent = size
        glyphs = [(None,) + read(ft, face, 0xFFFF)]
        for low, high in RANGES:
            for code in range(low, high + 1):
                got = read(ft, face, code)
                if got:
                    glyphs.append((code,) + got)
        glyphs = [(c, p, e, max(0, round(a + spacing * 64))) for c, p, e, a in glyphs]
        glyphs[1:] = sorted(glyphs[1:], key=lambda g: g[0])
        ascent = round(size * 64 * f.ascender / (f.ascender - f.descender))
        data = font("Strata %s" % name.capitalize(), size, glyphs, ascent, ascent - size * 64)
        path = os.path.join(target, "Strata-%s.ttf" % name.capitalize())
        open(path, "wb").write(data)
        print("%-24s %3d glyphs %7d bytes" % (os.path.basename(path), len(glyphs), len(data)))


if __name__ == "__main__":
    main()
