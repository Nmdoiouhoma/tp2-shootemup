"""Génère les sprites du jeu en PNG à partir de grilles de caractères.

Chaque caractère d'une grille est un pixel ; la palette donne sa couleur.
L'image est agrandie (chaque pixel devient un carré de `scale` × `scale`)
pour avoir directement la taille utilisée dans le jeu.

Utilisation, depuis la racine du projet :
    python3 tools/generate_sprites.py

N'utilise que la bibliothèque standard de Python.
"""

import random
import struct
import zlib
from pathlib import Path

OUTPUT_DIR = Path(__file__).resolve().parent.parent / "assets"

# Couleurs : rouge, vert, bleu, alpha (0 = transparent, 255 = opaque)
PALETTE = {
    ".": (0, 0, 0, 0),           # transparent
    "X": (200, 205, 220, 255),   # coque du vaisseau
    "D": (110, 115, 135, 255),   # coque sombre
    "C": (60, 220, 255, 255),    # cyan (cockpit, tirs)
    "W": (255, 255, 255, 255),   # blanc
    "O": (255, 150, 30, 255),    # orange (flamme, bonus vitesse)
    "o": (255, 220, 80, 255),    # jaune orangé (cœur de la flamme)
    "G": (90, 200, 90, 255),     # vert (petit ennemi)
    "P": (160, 90, 210, 255),    # violet (ennemi moyen)
    "B": (190, 70, 60, 255),     # rouge brique (gros ennemi)
    "b": (120, 40, 35, 255),     # rouge brique sombre
    "Y": (240, 220, 40, 255),    # jaune (yeux, bonus tir triple)
    "R": (220, 40, 40, 255),     # rouge (bonus vie)
    "K": (70, 70, 80, 255),      # gris foncé (bombe)
    "M": (240, 90, 200, 255),    # magenta (bonus tir à 5)
    "V": (120, 160, 255, 255),   # bleu lavande (bonus ralenti)
}

# Vaisseau du joueur : 10 × 10 pixels, agrandi 5 fois → 50 × 50
PLAYER = [
    "....XX....",
    "...XCCX...",
    "...XCCX...",
    "..XXXXXX..",
    ".DXXXXXXD.",
    "DXXXXXXXXD",
    "DX.XXXX.XD",
    "D..DXXD..D",
    "...OooO...",
    "....OO....",
]

# Petit ennemi : 5 × 5, agrandi 5 fois → 25 × 25
SMALL_ENEMY = [
    "G...G",
    ".GGG.",
    "GYGYG",
    ".GGG.",
    "G.G.G",
]

# Ennemi moyen : 8 × 8, agrandi 5 fois → 40 × 40
MEDIUM_ENEMY = [
    "..PPPP..",
    ".PPPPPP.",
    "PPYPPYPP",
    "PPPPPPPP",
    ".PPPPPP.",
    "..P..P..",
    ".P.PP.P.",
    "P......P",
]

# Gros ennemi : 12 × 12, agrandi 5 fois → 60 × 60
BIG_ENEMY = [
    "...BBBBBB...",
    "..BBBBBBBB..",
    ".BBbBBBBbBB.",
    "BBBYYBBYYBBB",
    "BBBYYBBYYBBB",
    "BBBBBBBBBBBB",
    "BBbBBBBBBbBB",
    ".BBBbbbbBBB.",
    "..BBBBBBBB..",
    ".BB.BBBB.BB.",
    "BB..B..B..BB",
    "B....BB....B",
]

# Tir : 1 × 3, agrandi 5 fois → 5 × 15
PROJECTILE = [
    "W",
    "C",
    "C",
]

# Bonus vie (cœur) : 5 × 5, agrandi 4 fois → 20 × 20
EXTRA_LIFE = [
    ".R.R.",
    "RRRRR",
    "RRRRR",
    ".RRR.",
    "..R..",
]

# Bonus tir triple (trois traits) : 5 × 5, agrandi 4 fois → 20 × 20
TRIPLE_SHOT = [
    "Y.Y.Y",
    "Y.Y.Y",
    "Y.Y.Y",
    ".....",
    "YYYYY",
]

# Bonus bouclier (écusson) : 5 × 5, agrandi 4 fois → 20 × 20
SHIELD = [
    "CCCCC",
    "CWCWC",
    "CCWCC",
    ".CCC.",
    "..C..",
]

# Bonus tir à 5 (cinq traits en éventail) : 5 × 5, agrandi 4 fois → 20 × 20
FIVE_SHOT = [
    "M.M.M",
    "MMMMM",
    ".MMM.",
    "..M..",
    "MMMMM",
]

# Bonus vitesse (double flèche vers le haut) : 5 × 5, agrandi 4 fois → 20 × 20
SPEED = [
    "..O..",
    ".OOO.",
    "O.O.O",
    ".OOO.",
    "O.O.O",
]

# Bonus bombe (boule avec mèche) : 5 × 5, agrandi 4 fois → 20 × 20
BOMB = [
    "...Y.",
    "..K..",
    ".KKK.",
    "KKWKK",
    ".KKK.",
]

# Bonus ralenti (sablier) : 5 × 5, agrandi 4 fois → 20 × 20
SLOW = [
    "VVVVV",
    ".VWV.",
    "..V..",
    ".VWV.",
    "VVVVV",
]

# Nom du fichier, grille, facteur d'agrandissement
SPRITES = [
    ("player.png", PLAYER, 5),
    ("small_enemy.png", SMALL_ENEMY, 5),
    ("medium_enemy.png", MEDIUM_ENEMY, 5),
    ("big_enemy.png", BIG_ENEMY, 5),
    ("projectile.png", PROJECTILE, 5),
    ("extra_life.png", EXTRA_LIFE, 4),
    ("triple_shot.png", TRIPLE_SHOT, 4),
    ("shield.png", SHIELD, 4),
    ("five_shot.png", FIVE_SHOT, 4),
    ("speed.png", SPEED, 4),
    ("bomb.png", BOMB, 4),
    ("slow.png", SLOW, 4),
]

# Fond étoilé : 160 × 120 pixels, agrandi 5 fois → 800 × 600
BACKGROUND_WIDTH = 160
BACKGROUND_HEIGHT = 120
BACKGROUND_COLOR = (8, 8, 24, 255)
STAR_COLORS = [(255, 255, 255, 255), (150, 160, 190, 255), (90, 100, 130, 255)]
STAR_DENSITY = 0.015

# Fond du menu : dégradé violet, étoiles, planète à anneau et petite lune
MENU_TOP_COLOR = (14, 8, 36)
MENU_BOTTOM_COLOR = (58, 18, 70)
PLANET_CENTER = (132, 98)
PLANET_RADIUS = 26
PLANET_LIGHT = (255, 170, 90)
PLANET_DARK = (120, 45, 60)
RING_COLOR = (230, 200, 150, 255)
MOON_CENTER = (24, 22)
MOON_RADIUS = 6
MOON_LIGHT = (200, 200, 215)
MOON_DARK = (90, 90, 110)


def write_png(path, pixels):
    """Écrit une image PNG en RGBA. `pixels` est une liste de lignes de tuples (r, g, b, a)."""
    height = len(pixels)
    width = len(pixels[0])

    def chunk(kind, data):
        return (struct.pack(">I", len(data)) + kind + data
                + struct.pack(">I", zlib.crc32(kind + data)))

    # Chaque ligne commence par l'octet de filtre 0 (aucun filtre)
    raw = b"".join(
        b"\x00" + b"".join(bytes(color) for color in row) for row in pixels
    )
    header = struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0)  # 8 bits, RGBA
    png = (b"\x89PNG\r\n\x1a\n"
           + chunk(b"IHDR", header)
           + chunk(b"IDAT", zlib.compress(raw, 9))
           + chunk(b"IEND", b""))
    path.write_bytes(png)


def grid_to_pixels(grid, scale):
    """Transforme une grille de caractères en pixels agrandis `scale` fois."""
    width = len(grid[0])
    for line in grid:
        if len(line) != width:
            raise ValueError(f"ligne de longueur différente : {line!r}")

    pixels = []
    for line in grid:
        row = []
        for character in line:
            row.extend([PALETTE[character]] * scale)
        pixels.extend([row] * scale)
    return pixels


def background_pixels(scale):
    """Fond étoilé ; graine fixe pour obtenir toujours la même image."""
    generator = random.Random(42)
    grid = []
    for _ in range(BACKGROUND_HEIGHT):
        line = []
        for _ in range(BACKGROUND_WIDTH):
            if generator.random() < STAR_DENSITY:
                line.append(generator.choice(STAR_COLORS))
            else:
                line.append(BACKGROUND_COLOR)
        grid.append(line)

    pixels = []
    for line in grid:
        row = []
        for color in line:
            row.extend([color] * scale)
        pixels.extend([row] * scale)
    return pixels


def mix(first, second, ratio):
    """Mélange deux couleurs RGB : ratio 0 donne `first`, ratio 1 donne `second`."""
    return tuple(round(a + (b - a) * ratio) for a, b in zip(first, second))


def shaded_sphere(x, y, center, radius, light, dark):
    """Couleur d'une sphère éclairée en haut à gauche, ou None hors de la sphère."""
    dx = x - center[0]
    dy = y - center[1]
    if dx * dx + dy * dy > (radius - 0.5) ** 2:
        return None
    # Plus le point est loin du coin éclairé, plus il est sombre
    light_x = center[0] - radius * 0.5
    light_y = center[1] - radius * 0.5
    distance = ((x - light_x) ** 2 + (y - light_y) ** 2) ** 0.5
    ratio = min(distance / (radius * 1.6), 1.0)
    return mix(light, dark, ratio) + (255,)


def menu_background_pixels(scale):
    """Fond du menu ; graine fixe pour obtenir toujours la même image."""
    generator = random.Random(7)
    grid = []
    for y in range(BACKGROUND_HEIGHT):
        base = mix(MENU_TOP_COLOR, MENU_BOTTOM_COLOR, y / (BACKGROUND_HEIGHT - 1)) + (255,)
        line = []
        for x in range(BACKGROUND_WIDTH):
            color = base
            if generator.random() < STAR_DENSITY * 1.5:
                color = generator.choice(STAR_COLORS)

            # Anneau de la planète : ellipse aplatie, cachée derrière la planète en haut
            ring_x = (x - PLANET_CENTER[0]) / (PLANET_RADIUS * 1.8)
            ring_y = (y - PLANET_CENTER[1]) / (PLANET_RADIUS * 0.45)
            ring_distance = ring_x * ring_x + ring_y * ring_y
            on_ring = 0.75 < ring_distance < 1.0

            planet = shaded_sphere(x, y, PLANET_CENTER, PLANET_RADIUS, PLANET_LIGHT, PLANET_DARK)
            moon = shaded_sphere(x, y, MOON_CENTER, MOON_RADIUS, MOON_LIGHT, MOON_DARK)

            if on_ring and (planet is None or y > PLANET_CENTER[1]):
                color = RING_COLOR
            elif planet is not None:
                color = planet
            elif moon is not None:
                color = moon
            line.append(color)
        grid.append(line)

    pixels = []
    for line in grid:
        row = []
        for color in line:
            row.extend([color] * scale)
        pixels.extend([row] * scale)
    return pixels


def main():
    OUTPUT_DIR.mkdir(exist_ok=True)
    for file_name, grid, scale in SPRITES:
        write_png(OUTPUT_DIR / file_name, grid_to_pixels(grid, scale))
        print(f"{file_name} : {len(grid[0]) * scale} × {len(grid) * scale}")
    write_png(OUTPUT_DIR / "background.png", background_pixels(5))
    print(f"background.png : {BACKGROUND_WIDTH * 5} × {BACKGROUND_HEIGHT * 5}")
    write_png(OUTPUT_DIR / "menu_background.png", menu_background_pixels(5))
    print(f"menu_background.png : {BACKGROUND_WIDTH * 5} × {BACKGROUND_HEIGHT * 5}")


if __name__ == "__main__":
    main()
