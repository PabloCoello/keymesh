# Instrucciones para trabajar en Keymesh

Keymesh es el firmware QMK de un ZSA Voyager dividido de 52 teclas. Un
conmutador KVM ATEN conecta el teclado a macOS, Ubuntu con GNOME y Windows.
Los tres equipos usan español ISO. El cambio de ventanas entre pantallas y los
atajos de Rex forman parte del uso habitual.

Consulta el [README](README.md) para instalar el entorno, configurar cada
sistema y probar el teclado. [CLAUDE.md](CLAUDE.md) recoge los antecedentes
técnicos. [SPEC.md](SPEC.md) define los requisitos y [ROADMAP.md](ROADMAP.md)
ordena el trabajo pendiente.

## Fuentes y cambios

- Usa [keymap.c](keymap.c) como fuente de verdad del layout. Oryx exporta el
  código y carece de importación y de entrada de keycodes arbitrarios. Su
  copia `mXGVj/6aMO7E` queda congelada como respaldo. Keymapp y typ.ing
  muestran esa copia. Consulta la chuleta para ver el layout vigente.
- Define en `os_chord()` las combinaciones de los atajos semánticos por
  sistema, y en `os_mod()` los modificadores que cambian de sistema (principal, App, WM). Usa un keycode propio para cada acción nueva y actualiza su etiqueta
  en `CHORDS` o `REX` de [tools/labels.py](tools/labels.py). Revisa la
  correspondencia a mano porque la comprobación automática solo verifica que la
  etiqueta exista.
- Mantén en [i18n.h](i18n.h) las definiciones del español de PC. Resuelve en
  `os_chord()` las diferencias de macOS, como la barra inversa de `U_BSLS`.
- Regenera `ledmap.h` y `chuleta.html` con `make` tras cambiar el layout y
  versiona el resultado. Edita sus fuentes. La permutación de
  [tools/led_order.py](tools/led_order.py) es la única que traduce entre
  `LAYOUT_voyager` y el orden físico de los LED. El generador de la chuleta
  aplica la permutación inversa.
- Escribe los comentarios de código en español y explica las decisiones que
  el código por sí solo no deja claras.

## Invariantes del Voyager

- Mantén desactivado el intercambio de Cmd y Ctrl en los ajustes de macOS.
  `U_MAIN` actúa como WM (Ctrl+Opt+Cmd) en macOS, Super en Ubuntu y Ctrl en
  Windows; `U_CORNER` es Cmd en macOS y Ctrl en PC; `U_OAPP` sigue siendo Cmd
  en macOS y Ctrl en PC. Conserva el acceso a Ctrl real (en macOS, `Ctrl 1×`
  de Nav), incluido el prefijo Ctrl+B de Rex.
- Conserva el reinicio al conmutar el KVM, la estabilización de 250 ms y la
  propagación del sistema detectado a la otra mitad. El ajuste manual del
  sistema vive en RAM y el reinicio devuelve el teclado a modo automático.
  Reserva el bloque EEPROM de usuario para la configuración de ZSA.
- Conserva NAV y SYM momentáneas con `MO()`. META se activa al mantener ambas
  y se desactiva al soltar cualquiera. Los modificadores viven en la fila de
  inicio de NAV como one-shot; evita los home-row mods en la capa base. Valora un mod-tap solo si
  resuelve un caso concreto y se puede comprobar su efecto al escribir.
  Las dificultades históricas en B, Y, F y J motivan esa cautela.
- Mantén la rama `firmware24` del fork de ZSA para la detección del sistema.
  Usa los keycodes RGB de esa rama (`RM_TOGG`, `RM_NEXT`, `RM_HUEU`,
  `RM_VALU`, `RM_HUED`, `RM_VALD`).

## Verificación y datos privados

- Ejecuta `make check` para comprobar 52 teclas por capa, keycodes propios,
  etiquetas y sintaxis C contra stubs de QMK. También comprueba la permutación
  de los LED si está disponible la copia de QMK. La integración continua
  ejecuta `make check` y verifica los ficheros generados. Para compilar el
  firmware real usa `make compile`.
- Ejecuta el CLI de QMK con Python 3.11. Usa el toolchain oficial de Arm
  `13.3.rel1` con newlib y el paquete `dfu-util`, que aporta `dfu-suffix`
  para compilar. En Ubuntu, `make flash` requiere además las reglas udev de ZSA
  para el bootloader `3297:0791`. Los avisos de herramientas AVR no afectan
  al Voyager.
- Mantén fuera del repositorio los CSV y los resultados personales de
  Monkeytype, las exportaciones de uso y cualquier otro dato recogido en el
  teclado. Usa datos sintéticos en ejemplos y pruebas versionados.
