#!/usr/bin/env python3
"""Genera ledmap.h a partir de las capas definidas en keymap.c.

Las teclas transparentes o vacías quedan apagadas, para que cada capa
ilumine solo lo que realmente hace.
"""
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
import re

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from led_order import to_led_order

SRC = os.path.join(ROOT, "keymap.c")
DST = os.path.join(ROOT, "ledmap.h")

LED_COUNT = 52

text = open(SRC, encoding="utf-8").read()

# Extrae los bloques LAYOUT_voyager(...) en orden de aparición.
blocks = []
for m in re.finditer(r"\[(L_\w+)\]\s*=\s*LAYOUT_voyager\(", text):
    name = m.group(1)
    i = text.index("(", m.end() - 1)
    depth = 0
    for j in range(i, len(text)):
        if text[j] == "(":
            depth += 1
        elif text[j] == ")":
            depth -= 1
            if depth == 0:
                blocks.append((name, text[i + 1:j]))
                break

layers = []
for name, body in blocks:
    body = re.sub(r"//[^\n]*", "", body)
    keys, depth, cur = [], 0, ""
    for ch in body:
        if ch == "(":
            depth += 1
            cur += ch
        elif ch == ")":
            depth -= 1
            cur += ch
        elif ch == "," and depth == 0:
            keys.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        keys.append(cur.strip())
    keys = [k for k in keys if k]
    if len(keys) != LED_COUNT:
        sys.exit(f"{name}: se esperaban {LED_COUNT} teclas, se encontraron {len(keys)}")
    layers.append((name, keys))

OFF = (0, 0, 0)

# Paletas por capa. h, s, v en el rango 0-255 de QMK. Cada capa tiene un
# fondo y un acento; el acento marca las pocas teclas que hay que encontrar
# sin mirar. Los LEDs lavan los tonos pastel, así que los de la paleta de
# dotmesh se usan con su tono y más saturación.
LETTER   = (0, 190, 150)    # h se suma a base_hue() en la capa BASE
MODSHIFT = (160, 255, 230)  # teclas cuyo significado depende del host (-96)

NAV_BG    = (15, 235, 210)    # naranja de dotmesh (#FFAA7A)
NAV_ACC   = (152, 200, 220)   # azul de dotmesh (#8FB4E3)
NAV_HL    = ("U_OWM", "OSM(MOD_LCTL)", "U_APPSW", "U_SHOT")

SYM_BG    = (0, 0, 140)       # gris
SYM_ACC   = (75, 220, 195)    # verde
SYM_HL    = ("ES_IQUE", "ES_SLSH", "ES_QUES@R", "U_TILD")   # ? de la mano derecha

META_BG   = (242, 230, 190)   # frambuesa
META_ACC  = (30, 230, 230)    # dorado
META_HL   = ("REX_CLOSE", "QK_BOOT", "REX_GOTO")

def is_blank(k):
    return k in ("KC_TRANSPARENT", "KC_NO", "KC_TRNS")

def color_base(k):
    if k in ("U_MAIN", "U_CORNER"):
        return MODSHIFT
    return LETTER

def hand(idx):
    """'L' o 'R' según la mano; los cuatro pulgares van al final."""
    if idx >= 48:
        return "L" if idx < 50 else "R"
    return "L" if idx % 12 < 6 else "R"

def accented(idx, k, highlights):
    return k in highlights or f"{k}@{hand(idx)}" in highlights

PALETTES = {
    "L_NAV":  (NAV_BG, NAV_ACC, NAV_HL),
    "L_SYM":  (SYM_BG, SYM_ACC, SYM_HL),
    "L_META": (META_BG, META_ACC, META_HL),
}

# Cada acento tiene que existir en su capa: un nombre mal escrito dejaría la
# tecla con el color de fondo sin avisar.
for name, keys in layers:
    if name not in PALETTES:
        continue
    for hl in PALETTES[name][2]:
        if not any(accented(i, k, (hl,)) for i, k in enumerate(keys)):
            sys.exit(f"{name}: el acento {hl} no está en la capa")

out = []
out.append("// GENERADO por gen_ledmap.py. No editar a mano.")
out.append("// Cada capa ilumina solo las teclas que hace algo. En la capa BASE el")
out.append("// campo de tono se SUMA a base_hue(), que depende del host detectado.")
out.append("//")
out.append("// Las entradas van en orden de INDICE DE LED, que no es el de")
out.append("// LAYOUT_voyager. La permutacion esta en tools/led_order.py.")
out.append("#pragma once")
out.append("")
out.append("const uint8_t PROGMEM ledmap[][RGB_MATRIX_LED_COUNT][3] = {")

for name, keys in layers:
    rows = []
    for idx, k in enumerate(keys):
        if is_blank(k):
            c = OFF
        elif name == "L_BASE":
            c = color_base(k)
        else:
            bg, acc, hl = PALETTES[name]
            c = acc if accented(idx, k, hl) else bg
        rows.append(c)
    # rows va en orden de keymap; el firmware indexa por LED. Ver led_order.py.
    body = ", ".join("{%d,%d,%d}" % c for c in to_led_order(rows))
    out.append(f"    [{name}] = {{ {body} }},")
    out.append("")

out.append("};")
out.append("")

open(DST, "w", encoding="utf-8").write("\n".join(out))
print(f"escrito {DST}: {len(layers)} capas x {LED_COUNT} LEDs")
for name, keys in layers:
    lit = sum(1 for k in keys if not is_blank(k))
    print(f"  {name}: {lit} teclas encendidas, {LED_COUNT - lit} apagadas")
