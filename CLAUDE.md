# Layout del ZSA Voyager

Firmware QMK para un ZSA Voyager que se usa en tres sistemas a través de un
conmutador KVM ATEN. El firmware detecta el anfitrión y resuelve cada atajo en
tiempo de ejecución, para que la misma tecla haga lo mismo en Windows, Ubuntu y
macOS aunque el chord que envía sea distinto.

## Contexto de hardware y entorno

- Teclado: ZSA Voyager, 52 teclas, split. Layout de Oryx `mXGVj/6aMO7E`.
- Tres equipos conmutados con un ATEN: macOS, Ubuntu y Windows.
- Gestor de ventanas: OmniWM en macOS (Ctrl+Opt+Cmd) y niri en Ubuntu (Super).
  Sus atajos de escritorio y vista general los fija `os_chord()`; los aplican
  `make macos-omniwm` y el fragmento de niri de `docs/TECLADO.md` en dotmesh,
  que tienen que reflejarlos.
- Los tres anfitriones usan el layout de teclado **español ISO**.
- Monitores: un LG DualUp más un segundo monitor. Mover ventanas entre
  pantallas es un caso de uso real, no teórico.
- Multiplexor de terminal: Rex en macOS y Windows; en Ubuntu, Ghostty con los
  mismos chords `ctrl+alt` para paneles y pestañas. `herdr-config.toml` queda
  como histórico.

## Cómo se trabaja en este repo

    make check      verifica keymap.c sin tocar el teclado
    make            check + regenera ledmap.h y chuleta.html
    make chuleta    lo anterior y abre la chuleta en el navegador
    make compile    lo anterior + compila el firmware
    make flash      lo anterior + flashea

`make check` corre siempre antes de compilar. Comprueba cuatro cosas:

1. Cada capa tiene exactamente 52 teclas. Una coma perdida en el array la
   acepta el compilador de QMK y deja el teclado con las teclas corridas.
2. Ningún keycode propio queda declarado sin tratar ni usado sin declarar.
3. Toda tecla colocada en una capa tiene etiqueta en `tools/labels.py`.
4. `keymap.c` compila con `-Wall -Wextra` contra stubs de la API de QMK.
5. La permutación de `tools/led_order.py` sigue coincidiendo con la definición
   del teclado, si `qmk_firmware` está disponible.

### Entorno de compilación

`make compile` y `make flash` necesitan tres cosas fuera de lo obvio, todas
documentadas en la sección 6 del README:

- **El CLI de QMK tiene que correr sobre Python 3.11.** `lib/python/qmk/math.py`
  de `firmware24` usa `ast.Num`, eliminado en Python 3.12. El síntoma es
  `Platform not defined` precedido de un `AttributeError` sobre `ast`, que no
  apunta a la causa.
- **El toolchain de ARM es el prebuilt oficial de Arm en `~/toolchains/`**, con
  la versión fija en `ARM_VERSION`. El `Makefile` lo antepone al PATH y compone
  el nombre del directorio con `uname`, porque Arm publica un tarball por host:
  `darwin-arm64` y `x86_64`. El `arm-none-eabi-gcc` de Homebrew no vale, viene
  sin newlib y no encuentra `stdint.h`.
- **`dfu-util` hace falta ya para compilar**, no solo para flashear. El paquete
  trae `dfu-suffix`, y la regla del `.bin` en `builddefs/common_rules.mk` lo
  llama porque el `rules.mk` del Voyager define `DFU_SUFFIX_ARGS`.

En Ubuntu, `qmk flash` necesita además las reglas de udev de ZSA en
`/etc/udev/rules.d/50-zsa.rules`. Las de QMK no sirven: cubren el DFU genérico
de STM32 (`0483:df11`) y el bootloader del Voyager es `3297:0791`.

Los avisos de `qmk doctor` sobre `avr-gcc`, `avrdude` y `dfu-programmer` no
aplican: el Voyager es ARM.

## Ficheros generados: no editar a mano

- `ledmap.h` lo genera `tools/gen_ledmap.py` desde las capas de `keymap.c`.
- `chuleta.html` lo genera `tools/gen_cheatsheet.py` desde `keymap.c`,
  `ledmap.h` y `tools/labels.py`.

Ambos se versionan a propósito, para poder consultar la chuleta desde una
máquina sin Python. Si editas `keymap.c`, ejecuta `make` antes de commitear.

## Invariantes: no romper sin hablarlo

**El swap de Cmd y Ctrl de macOS tiene que estar desactivado en Ajustes del
Sistema.** El firmware asume que recibe keycodes honestos. macOS aplica ese
remapeo por dispositivo a nivel HID, así que afecta a todo lo que manda el
teclado, incluido el prefijo `ctrl+b` de Rex y las cadenas `ctrl+alt`. Fue el
origen del bug que motivó esta reescritura.

**`os_chord()` y `os_mod()` en `keymap.c` son la única fuente de verdad de las
diferencias entre sistemas.** Si un atajo difiere entre anfitriones, se añade
un keycode propio y se resuelve en `os_chord()`; si es un modificador (el
principal de Bloq Mayús, App, WM, el del conmutador de apps), en `os_mod()`.
El principal (`U_MAIN`) es WM (Ctrl+Opt+Cmd) en macOS, Super en Ubuntu y Ctrl en
Windows; la tecla de arriba a la derecha (`U_CORNER`) es Cmd en macOS y Ctrl en PC. No metas condicionales de
sistema en otros sitios.

**`CHORDS` y `REX` en `tools/labels.py` duplican lo que dice `os_chord()`.**
Es duplicación consciente: la chuleta necesita el texto legible. `make check`
falla si aparece un keycode sin etiqueta, pero **no** puede detectar que el
texto de la etiqueta miente. Si cambias un chord en `os_chord()`, cambia
también su entrada en `labels.py`.

**Rama `firmware24` del fork de ZSA.** `os_detection` está ahí. En esa rama los
keycodes `RGB_TOG`, `RGB_MOD`, `RGB_HUI`, `RGB_VAI`, `RGB_HUD` y `RGB_VAD` **ya
no existen**: QMK los renombró a `RM_TOGG`, `RM_NEXT`, `RM_HUEU`, `RM_VALU`,
`RM_HUED` y `RM_VALD`, sin alias. Si copias fragmentos de layouts antiguos, ese
es el primer error de compilación que verás.

**`i18n.h` describe solo el layout español de PC.** Los símbolos que difieren en
macOS no van ahí: se resuelven en `os_chord()`. Ahora mismo el único conocido es
el backslash (`U_BSLS`). Si aparecen más, siguen el mismo patrón.

**El orden de los LEDs no es el de `LAYOUT_voyager`.** El keymap enumera fila
por fila alternando mitades; el índice de LED recorre la mitad izquierda entera
y luego la derecha. `set_layer_color()` indexa por LED, así que `ledmap.h` se
emite permutado y la chuleta lo deshace al leerlo. La tabla vive en
`tools/led_order.py` y es la única fuente: no la dupliques ni reordenes
`ledmap.h` a mano. Sin ella, 44 de las 52 teclas se iluminan del color de otra,
que es un fallo que solo se ve con el teclado en la mano.

**No usar el bloque EEPROM de usuario.** El firmware de ZSA guarda su propia
configuración ahí y no se ha verificado que no colisione. El override manual de
sistema vive en RAM y se pierde al conmutar de máquina, que es justo cuando la
detección automática vuelve a ejecutarse.

**Nada de home-row mods ni de capas fijables.** Los modificadores viven en la
fila de inicio de Nav como one-shot: un toque aplica el modificador a la
siguiente tecla y sostenido actúa como modificador normal. Nav y Sym son
`MO()`: activas solo mientras se sostienen, sin `TT()` ni `TAPPING_TOGGLE`,
porque fijar una capa con un roce del pulgar deja de escribir letras. Decidido
en la revisión del layout v2 (diciembre de 2026).

**WM en macOS es Ctrl+Opt+Cmd, no Hyper.** Hyper (⌃⌥⇧⌘) ya incluye Shift, y
WM+Shift (mover la ventana) llegaría igual que WM (mover el foco). Un
modificador sostenido va por `register_mods()`; los chords con tecla
(`WM_MAC(KC_O)`) van por `register_code16()` desde `os_chord()`. Los one-shot de App y WM son propios
(`U_OAPP`, `U_OWM`) porque `OSM()` fija el modificador al compilar.

**Oryx es unidireccional.** Exporta código fuente, no lo importa, y no tiene
casilla para escribir un keycode arbitrario. `keymap.c` es la fuente de verdad;
el layout de Oryx queda congelado como copia de seguridad. Consecuencia
práctica: Keymapp y typ.ing muestran el layout viejo, porque lo descargan de
Oryx usando el ID que va en el firmware. Para eso está la chuleta.

## Estilo

Español neutro o de España. Nada de español rioplatense: sin voseo ni modismos
argentinos.

Comentarios en el código en español, y solo donde expliquen un *por qué* que no
se deduzca del código. Los chords de `os_chord()` llevan comentario cuando el
atajo no es obvio (por ejemplo que niri apila los escritorios en vertical y por
eso cambia con Super+PgUp/PgDn y no con flechas).
