# Voyager: layout multiplataforma (Windows / Ubuntu / macOS)

Reescritura del layout `mXGVj/6aMO7E` para que el mismo firmware se comporte
bien en los tres sistemas que conmutas con el ATEN, con capa dedicada para
Rex, el multiplexor de terminal.

El layout actual es la versión 3 (diciembre de 2026). La versión 2 concentró
en la mano izquierda de Nav lo que antes pedía soltar el ratón, hizo sus
modificadores de un toque y adoptó OmniWM en macOS y niri en Ubuntu. La
versión 3 pone Super en la capa base de Ubuntu. La sección 5 resume qué cambió
en cada versión.

---

## 1. Los dos errores que había

**El swap de Cmd y Ctrl en macOS es la causa de tu bug de pestañas.** macOS
aplica el remapeo de modificadores por dispositivo, a nivel HID, así que afecta
a todo lo que envía el Voyager. Tu tecla de siguiente pestaña era
`LCTL(KC_TAB)`; con el swap llega al sistema como Cmd+Tab, que es el conmutador
de aplicaciones. No es que la tecla esté mal: es que el swap la reescribe.

El mismo swap rompe otras cosas, y esto importa más con un multiplexor de
terminal que vive en `ctrl`:

| Lo que quieres pulsar | Lo que llega a macOS con el swap |
|---|---|
| Ctrl+B (prefijo de Rex) | Cmd+B |
| Ctrl+Alt+H (chord directo de Rex) | Cmd+Alt+H |
| Ctrl+←/→ (cambiar de Space) | Cmd+←/→ |
| Ctrl+A, Ctrl+C, Ctrl+R en terminal | Cmd+A, Cmd+C, Cmd+R |

**El backslash solo funcionaba en macOS.** Tu tecla de `\` era `ES_BSLS_MAC`,
que Oryx define como AltGr+6. En el layout español de PC, AltGr+6 es `¬`.
Verificado contra `quantum/keymap_extras/keymap_spanish.h` de QMK, que define
`ES_NOT = ALGR(ES_6)` y `ES_BSLS = ALGR(ES_MORD)`. En Windows y Ubuntu esa
tecla te escribía `¬`.

---

## 2. Paso obligatorio antes de flashear

Quita el intercambio de Cmd y Ctrl en macOS:

    Ajustes del Sistema → Teclado → Atajos de teclado → Teclas modificadoras
    → selecciona el Voyager en el desplegable → deja todo en el valor por defecto

Si no lo quitas, este firmware se comportará al revés en macOS. El swap ahora
lo hace el teclado, no el sistema, y solo donde hace falta.

---

## 3. Cómo funciona ahora

El firmware detecta el sistema anfitrión (`OS_DETECTION_ENABLE`, disponible en
la rama `firmware24` del fork de ZSA) y resuelve cada atajo en tiempo de
ejecución. Hay tres piezas:

**Un modificador principal.** La tecla de Bloq Mayús es `U_MAIN`: manda el
modificador que más se sostiene en cada sistema. En macOS y Ubuntu es el del
gestor de ventanas: Ctrl+Opt+Cmd (OmniWM) en macOS y Super (niri) en Ubuntu,
así sus atajos salen directos desde la capa base (WM+Espacio, WM+1…9,
WM+Nav+flechas). En Windows es Ctrl, la tecla de copiar, pegar, guardar y
buscar.

**La tecla de arriba a la derecha** es `U_CORNER`: Cmd en macOS, para los
atajos de aplicación, y Ctrl real en Ubuntu y Windows, donde la usan el
prefijo de Rex, Ctrl+A y Ctrl+C en terminal y los atajos de shell y editor.
Está en la mano derecha a propósito: casi todos esos atajos (Ctrl+A, B, C,
D, E, R, W, Z o Cmd+C, V, X, Z, W) son letras de la mano izquierda. En macOS,
Ctrl queda en `Ctrl 1×` de Nav, y el prefijo de Rex tiene tecla propia en
Meta. Los atajos de aplicación también salen con `App 1×` de Nav o con las
teclas de edición de Nav (copiar, pegar, cortar, deshacer).

**Modificadores de un toque en Nav.** La fila de inicio izquierda de Nav tiene
App, Alt, Ctrl, Shift y WM como modificadores one-shot. Un toque aplica el
modificador a la siguiente tecla, y varios toques seguidos se suman: Ctrl,
Shift y luego P manda Ctrl+Shift+P. Sostenido, cada uno funciona como un
modificador normal, también para hacer clic con el ratón. App manda Cmd en
macOS y Ctrl en PC, también en Ubuntu, donde la tecla de Bloq Mayús es Super.
WM es el modificador del
gestor de ventanas: Ctrl+Opt+Cmd en macOS, Super en Ubuntu y Win en Windows.
No es Hyper (⌃⌥⇧⌘) porque Hyper ya incluye Shift, y WM+Shift tiene que llegar
distinto de WM. Con WM y las flechas se mueve el foco entre ventanas; con WM, Shift y
las flechas se mueve la ventana, también a la otra pantalla.

La columna exterior izquierda de Nav es transparente: Bloq Mayús y Shift hacen
lo mismo que en la capa base, se pulsen antes o después que Nav. WM+flechas
(Super en Ubuntu, Ctrl+Opt+Cmd en macOS) es Bloq Mayús, Nav y la flecha, en
cualquier orden.

El reparto de modificadores es el mismo en los tres sistemas:

| Uso | macOS | Ubuntu | Windows |
|---|---|---|---|
| Atajos de aplicación (App) | Cmd | Ctrl | Ctrl |
| Gestor de ventanas (WM) | Ctrl+Opt+Cmd | Super | Win |
| Paneles y pestañas del terminal | Ctrl+Opt | Ctrl+Alt | Ctrl+Alt |
| Shell y editor | Ctrl | Ctrl | Ctrl |
| Componer caracteres | Opt | AltGr | AltGr |

Opción queda solo para componer caracteres porque en el layout español de mac
escribe `|`, `@` y `#`, y porque Opt+←/→ es el salto de palabra. Por eso los
atajos de OmniWM, que por defecto usan Opción, se pasan a Ctrl+Opt+Cmd (sección 7).

**Keycodes semánticos.** Donde el atajo no es "el mismo con otro modificador"
sino un chord distinto, hay un keycode propio que se resuelve por sistema:

| Tecla | macOS (OmniWM) | Windows | Ubuntu (niri) |
|---|---|---|---|
| Inicio / Fin de línea | Cmd+←/→ | Home / End | Home / End |
| Palabra izq./der. | Opt+←/→ | Ctrl+←/→ | Ctrl+←/→ |
| Borrar palabra atrás | Opt+Retroceso | Ctrl+Retroceso | Ctrl+Retroceso |
| Escritorio ant./sig. | Ctrl+Opt+Cmd+PgUp/PgDn | Win+Ctrl+←/→ | Super+PgUp/PgDn |
| Siguiente ventana de la app | Cmd+º | Alt+Tab | Alt+º |
| Vista general | Ctrl+Opt+Cmd+O | Win+Tab | Super+O |
| Captura de región | Cmd+Shift+4 | Win+Shift+S | ImprPant |
| Backslash | AltGr+6 | AltGr+º | AltGr+º |

El caso de Inicio/Fin es el que más se nota al escribir: en macOS, Home y End
van al principio y al final del documento, no de la línea. Ahora la misma tecla
hace lo mismo en los tres sistemas.

**Conmutador de aplicaciones que funciona.** `App↹` mantiene el modificador
(Cmd en mac, Alt en PC) durante 900 ms tras el último toque, así que puedes
recorrer la lista con toques repetidos en vez de que se cierre al soltar. Es lo
que no puede hacer un simple `LGUI(KC_TAB)`.

**El color de la capa base indica el host.** Al conmutar el ATEN el teclado se
reinicia y vuelve a detectar. El color te dice qué semántica está activa:
violeta para macOS, azul violáceo para Windows, lima para Linux y verde si no ha
podido determinarlo. Las dos teclas modificadoras salen en otro tono (teal en
macOS).

**Las demás capas tienen un color de fondo y uno de acento.** El acento marca
las pocas teclas que hay que encontrar sin mirar:

| Capa | Fondo | Acento | Teclas con acento |
|---|---|---|---|
| Nav | naranja | azul | WM, Ctrl, cambio de app y captura |
| Sym | gris | verde | `¿`, `/`, `~` y el `?` de la mano derecha |
| Meta | frambuesa | dorado | flashear, cerrar panel e ir a |

Los LEDs de este Voyager reciben el rojo y el verde cambiados. `set_layer_color()`
los cruza al enviarlos, de modo que el HSV de `ledmap.h` y la chuleta es el
color que se ve.

---

## 4. Las cuatro capas

`★` marca las teclas cuyo comportamiento depende del host.
`·` es transparente (pasa a la capa de abajo). Los huecos están apagados.

### BASE

```
       Esc           1           2           3           4           5   ║            6           7           8           9           0   Ctrl-real
       Tab           Q           W           E           R           T   ║            Y           U           I           O           P       Enter
      Mod★           A           S           D           F           G   ║            H           J           K           L           ñ           ´
     Shift           Z           X           C           V           B   ║            N           M           ,           .           -       Shift
                                                      Retr        →NAV   ║         →SYM     Espacio
```

Nav y Sym solo están activas mientras se sostiene su pulgar.

### NAV

```
       Esc          F1          F2          F3          F4          F5   ║           F6          F7          F8          F9         F10         F11
       Tab        App↹       Pest←       Pest→       Escr←       Escr→   ║       Inicio        PgUp           ↑        PgDn         Fin       Enter
         ·     App 1×★      Alt 1×     Ctrl 1×    Shift 1×      WM 1×★   ║         ⇤pal           ←           ↓           →        pal⇥        Supr
         ·        Undo      Cortar      Copiar       Pegar        Redo   ║        Zoom−       Zoom+     Captura    Ventana→       Vista           ·
                                                 Borra-pal           ·   ║            ·     Espacio
```

Mano izquierda: arriba, moverse entre aplicaciones, pestañas y escritorios; en
la fila de inicio, los modificadores de un toque; abajo, edición. Es lo que se
usa con el ratón en la mano derecha, así que no hace falta soltarlo. Mano
derecha: movimiento dentro del texto, y en la fila inferior lo que no se usa
con el ratón en la mano. AltGr no está en Nav: los símbolos que lo necesitan
tienen tecla propia en Sym.

### SYM

```
         ·           ·           ·           ¿           ?           `   ║            €           ·           ·           '           ¡           ·
         ·           |           @           #           ~           &   ║            +           -           /           *           º       Enter
         ·           {           [           (           <           =   ║            ;           :           =           !           ?           ·
         ·           }           ]           )           >           \   ║            ^           ¨           ·           ·           ç           ·
                                                      Retr           ·   ║            ·     Espacio
```

Mano izquierda: aperturas en la fila de inicio y cierres justo debajo. Mano
derecha: en la fila de inicio, lo que más se teclea al programar. El `=` está
en las dos manos a propósito.

### META

```
     FLASH        Vol−        Vol+        Mute        Play         Sig   ║                                                                         
               OS:auto      OS:mac      OS:win      OS:lin     OS:info   ║       R:splh      R:splv       R:new      R:tabp      R:tabn       Enter
                LED on    LED modo       Tono+     Brillo+    LED capa   ║       R:left      R:down        R:up     R:right      R:zoom            
              Borra EE    LED fijo       Tono−     Brillo−         Ant   ║        R:pfx     R:close    R:detach        R:ws      R:goto            
                                                                     ·   ║            ·            
```

**META se enciende al sostener NAV y SYM a la vez.** No consume ninguna tecla:
es un tri-layer, y se apaga al soltar cualquiera de los dos pulgares.

Mano izquierda de META: multimedia, forzar el sistema detectado, LEDs, y
`FLASH` para entrar en modo bootloader. Mano derecha: Rex, con el foco de
panel sobre las teclas h j k l reales.

`OS:info` escribe en pantalla el sistema detectado y si hay override manual.
Úsala cuando algo se comporte raro tras conmutar el KVM.

---

## 5. Qué cambió en cada versión

### Versión 1: respecto al layout de Oryx

| Antes | Ahora | Motivo |
|---|---|---|
| Bloq Mayús = `KC_LEFT_CTRL` | `U_APP` | Cmd en mac, Ctrl en PC |
| Arriba dcha. = `KC_DELETE` | `KC_RIGHT_CTRL` | Delete sigue en NAV, y hacía falta un Ctrl real |
| `ES_BSLS_MAC` | `U_BSLS` | escribía `¬` en Windows y Ubuntu |
| Pestañas en NAV fila 4 (M y `,`) | NAV fila 2 (Q y W) | libera la fila 4 para ventanas y escritorios |
| `KC_HOME` / `KC_END` | `U_LNST` / `U_LNEND` | en macOS Home y End van al documento |
| `LCTL(KC_Z/X/C/V)` | `U_UNDO` / `U_CUT` / `U_COPY` / `U_PASTE` | en macOS usan Cmd |
| `LCTL(ES_PLUS/ES_MINS)` | `U_ZIN` / `U_ZOUT` | igual |
| `LALT(LGUI(LCTL(KC_4)))` | `U_SHOT` | enviaba Alt+Cmd+Ctrl+4, que no es la captura por defecto de macOS |
| `!` y `?` duplicados en SYM | `€ " % $ _` | ya estaban en la mano izquierda de la misma capa |
| Fila 4 derecha de SYM vacía | `^ ¨ ; : ç` | `¨` hace falta para ü |
| `TAPPING_TOGGLE` 5 (por defecto) | 1 | un toque fija la capa, otro la quita; mantener sigue dando momentánea |
| LEDs uniformes por capa | por tecla, y color según el host | las capas se aprenden mirándolas |
| 3 capas | 4, la nueva por tri-layer | multiplexor de terminal y control del sistema |

Las pestañas siguen siendo `LCTL(KC_TAB)`, sin condicional. Ctrl+Tab funciona
igual en Chrome, Brave y Safari en los tres sistemas. El bug era el swap, no la
tecla.

### Versión 2: diciembre de 2026

| Antes | Ahora | Motivo |
|---|---|---|
| `TT(L_NAV)` / `TT(L_SYM)` con `TAPPING_TOGGLE 1` | `MO(L_NAV)` / `MO(L_SYM)` | un roce del pulgar fijaba la capa y las letras dejaban de escribir |
| Cluster Gui, Alt, Ctrl, Shift, AltGr en NAV | App, Alt, Ctrl, Shift y WM de un toque; AltGr en la columna exterior | los atajos de movilidad pedían las dos manos, y faltaban modificadores |
| App↹, escritorios y pestañas repartidos entre las dos manos | fila superior izquierda de NAV | se usan con el ratón en la mano derecha |
| Zoom y captura en la mano izquierda | fila inferior derecha de NAV | no se usan con el ratón en la mano |
| Multimedia en la fila de inicio derecha de SYM | `; : = ! ?` en SYM; multimedia en META | son los símbolos más frecuentes al programar |
| `Pant←` / `Pant→` en META (Rectangle) | WM+Shift+flechas | OmniWM y niri mueven la ventana de pantalla con la misma tecla |
| Escritorios de macOS en Ctrl+←/→ (Spaces) | Ctrl+Opt+Cmd+PgUp/PgDn | OmniWM tiene escritorios propios y no usa los Spaces |
| Exposé / Actividades | Vista general (Overview de OmniWM y niri) | cambio de gestor de ventanas |
| `HRD_*` (Herdr) | `REX_*` (Rex), los mismos chords | Rex sustituye a Herdr |

No cambian las letras, los dígitos, la mano izquierda de SYM, las flechas y la
edición de NAV, ni los chords de la mano derecha de META.

### Versión 3: Super en la capa base de Ubuntu

| Antes | Ahora | Motivo |
|---|---|---|
| Bloq Mayús = `U_APP` (Cmd en mac, Ctrl en PC) | `U_MAIN` (Cmd en mac, Super en Ubuntu, Ctrl en Windows) | en niri, Super solo estaba en Nav como one-shot y los atajos con letras, dígitos o Espacio pedían dos pasos |
| AltGr en la posición de Bloq Mayús de NAV | transparente | Super+Nav+flechas fallaba si Nav se pulsaba antes que Bloq Mayús; los símbolos de AltGr ya están en SYM |

### Versión 4: WM en la capa base de macOS

| Antes | Ahora | Motivo |
|---|---|---|
| Bloq Mayús en macOS = Cmd | Ctrl+Opt+Cmd (WM de OmniWM) | lo mismo que Super en Ubuntu: los atajos de OmniWM salen directos desde la capa base, sin el one-shot de Nav |
| Arriba dcha. = `KC_RIGHT_CTRL` | `U_CORNER` (Cmd en macOS, Ctrl en PC) | en macOS Cmd tenía que seguir en la capa base; Ctrl pasa a `Ctrl 1×` de Nav |

---

## 6. Compilar y flashear

### Montar el entorno

Tres avisos que cuestan una tarde si los descubres por tu cuenta. Valen para los
tres sistemas; los comandos concretos van después, uno por sistema.

**El CLI de QMK tiene que correr sobre Python 3.11.** `lib/python/qmk/math.py`
usa `ast.Num`, que Python eliminó en la 3.12. Con una versión más nueva la
compilación muere en `Platform not defined` tras un
`AttributeError: module 'ast' has no attribute 'Num'`, que no dice nada útil.

**El toolchain de ARM va con la versión fija.** Se usa el prebuilt oficial de
Arm 13.3.rel1 y no el del gestor de paquetes de cada sistema: un toolchain
distinto produce un binario distinto, y con firmware conviene que eso sea una
decisión y no un efecto de lo que haya en el disco. Además trae newlib, que es
lo que le falta al `arm-none-eabi-gcc` de Homebrew; sin ella no encuentra
`stdint.h` y la compilación muere en el primer fichero de ChibiOS.

El `Makefile` lo antepone al PATH si lo encuentra bajo `~/toolchains`. Compone
el nombre del directorio con `uname`, porque Arm publica un tarball por host:
`darwin-arm64` en el Mac y `x86_64` en Ubuntu. Para usar otra versión,
descomprímela al lado y pásala por variable:

    make compile ARM_TOOLCHAIN=$HOME/toolchains/<otra-version>/bin

Si te quedas con la nueva, cambia `ARM_VERSION` en el `Makefile` y anótala aquí.

**`qmk doctor` se queja de AVR.** Falta `avr-gcc`, `avrdude` y compañía, y lo
marca como problema grave. El Voyager es ARM (STM32F303): no aplica.

#### macOS

    brew install python@3.11 hidapi dfu-util
    pipx install --python /opt/homebrew/opt/python@3.11/bin/python3.11 qmk
    qmk setup -b firmware24 -y zsa/qmk_firmware
    pipx inject qmk -r ~/qmk_firmware/requirements.txt

    mkdir -p ~/toolchains && cd ~/toolchains
    curl -fLO https://developer.arm.com/-/media/Files/downloads/gnu/13.3.rel1/binrel/arm-gnu-toolchain-13.3.rel1-darwin-arm64-arm-none-eabi.tar.xz
    tar -xf arm-gnu-toolchain-13.3.rel1-darwin-arm64-arm-none-eabi.tar.xz

Se instala el CLI con `pipx` y no con `brew install qmk/qmk/qmk` porque la
fórmula del tap de QMK arrastra `arm-none-eabi-gcc@8` desde `osx-cross/arm`, un
segundo tap de terceros. `hidapi` lo necesita el módulo `hid` de Python;
`dfu-util` es lo que flashea el Voyager.

#### Ubuntu

Comprobado en Ubuntu 24.04 sobre x86_64.

    sudo apt install dfu-util

    uv python install 3.11
    pipx install --python "$(uv python find 3.11)" qmk

    git clone --recurse-submodules -b firmware24 \
      https://github.com/zsa/qmk_firmware.git ~/qmk_firmware
    qmk config user.qmk_home=$HOME/qmk_firmware
    pipx inject qmk $(grep -vE '^\s*#|^\s*$' ~/qmk_firmware/requirements.txt | tr '\n' ' ')

    mkdir -p ~/toolchains && cd ~/toolchains
    curl -fLO https://developer.arm.com/-/media/Files/downloads/gnu/13.3.rel1/binrel/arm-gnu-toolchain-13.3.rel1-x86_64-arm-none-eabi.tar.xz
    tar -xf arm-gnu-toolchain-13.3.rel1-x86_64-arm-none-eabi.tar.xz

Cuatro diferencias con macOS, todas de empaquetado:

- Ubuntu 24.04 no trae Python 3.11, solo el 3.12 del sistema. Arriba se coge
  con `uv`, que no pide sudo; el PPA `deadsnakes` sirve igual.
- `pipx inject -r` no existe hasta pipx 1.5 y Ubuntu 24.04 empaqueta la 1.4.3,
  que solo acepta la lista de paquetes en línea. De ahí el `grep`.
- `dfu-util` hace falta para compilar, no solo para flashear. El paquete trae
  `dfu-suffix`, y `builddefs/common_rules.mk` lo llama al generar el `.bin`
  porque `keyboards/zsa/voyager/rules.mk` define `DFU_SUFFIX_ARGS`. Sin él el
  firmware enlaza y luego muere con `dfu-suffix: not found`.
- En vez de `qmk setup` basta clonar el fork y apuntar `user.qmk_home`.

Para flashear hacen falta además las reglas de udev de ZSA. Las de QMK
(`util/udev/50-qmk.rules`) no sirven: cubren el DFU genérico de STM32
(`0483:df11`), y el bootloader del Voyager es `3297:0791`, como se ve en el
`DFU_ARGS` de `keyboards/zsa/voyager/rules.mk`. Copia el bloque del
[wiki de ZSA](https://github.com/zsa/wally/wiki/Linux-install) a
`/etc/udev/rules.d/50-zsa.rules` y recarga:

    sudo udevadm control --reload-rules && sudo udevadm trigger

Tienes que estar en el grupo `plugdev`. Compruébalo con `id -nG`; si no
aparece, `sudo usermod -aG plugdev $USER` y vuelve a iniciar sesión.

### El bucle de trabajo

Una vez montado QMK, el bucle de trabajo es un comando:

    make flash          # verifica, regenera, compila y flashea
    make check          # solo verifica, sin tocar el teclado
    make chuleta        # regenera la chuleta y la abre

`make check` comprueba antes de compilar que cada capa tiene 52 teclas, que
ningún keycode propio quedó sin resolver, que todos tienen etiqueta en la
chuleta, y que el fichero compila contra stubs de la API de QMK. Una coma
perdida en el array la acepta el compilador de QMK y te deja el teclado con
las teclas corridas; esto la caza en un segundo.

Si tu `qmk_firmware` no está en `~/qmk_firmware`:

    make flash QMK=/ruta/a/qmk_firmware

A mano, si prefieres:

    cd qmk_firmware
    mkdir -p keyboards/zsa/voyager/keymaps/keymesh
    cp keymap.c config.h rules.mk i18n.h ledmap.h \
       keyboards/zsa/voyager/keymaps/keymesh/
    qmk compile -kb zsa/voyager -km keymesh
    qmk flash -kb zsa/voyager -km keymesh

Sobre el fork: `os_detection` está en la rama `firmware24` del fork de ZSA, así
que compila contra ella. Si usas QMK mainline tendrás que ajustar
`TOGGLE_LAYER_COLOR`, `keyboard_config` y `rawhid_state`, que son de ZSA.

Comprobado: los cuatro `LAYOUT_voyager` tienen 52 teclas, los 42 keycodes
personalizados están declarados y resueltos, y el fichero pasa
`gcc -fsyntax-only -Wall -Wextra` contra stubs de la API de QMK.

El orden de los LEDs está verificado contra `keyboard.json` del Voyager, y no
es el de `LAYOUT_voyager`: el keymap enumera fila por fila alternando mitades y
el índice de LED recorre una mitad entera y luego la otra. `ledmap.h` se emite
ya permutado; la tabla está en `tools/led_order.py` y `make check` la contrasta
con la definición del teclado cuando encuentra `qmk_firmware`.

La compilación real también está hecha, contra la rama `firmware24` del fork de
ZSA con el toolchain de Arm 13.3.rel1: enlaza sin un solo aviso y produce un
binario de 54 478 bytes en la revisión en que se escribió esto. Es decir, todos
los keycodes del keymap existen de verdad en esa rama, no solo en los stubs; el
tamaño se mueve en cuanto tocas el keymap y no es un valor a defender.

Repetida después en Ubuntu 24.04 sobre x86_64, con la misma rama y la misma
versión del toolchain: enlaza igual de limpia y da 54 472 bytes, más los 16 del
sufijo DFU que añade `dfu-suffix`. Lo que sigue sin verificar es el
comportamiento en hardware: para eso está el protocolo de la sección 9.

Aviso: en `firmware24` los keycodes `RGB_TOG`, `RGB_MOD`, `RGB_HUI` y compañía
ya no existen. QMK los renombró a `RM_TOGG`, `RM_NEXT`, `RM_HUEU`, `RM_HUED`,
`RM_VALU`, `RM_VALD`, y en esa rama no quedan alias. El keymap usa los nombres
nuevos. Si copias trozos de layouts antiguos, te dará error de compilación ahí.

---

## 7. Ajustes en cada sistema

Varias teclas mandan atajos que el gestor de ventanas o el terminal no traen
de fábrica. dotmesh los da de alta en OmniWM, Rex y Ghostty; niri queda a mano
hasta que Ubuntu lo use. La tabla dice qué escucha cada sistema:

| Acción | macOS | Ubuntu | Windows |
|---|---|---|---|
| Foco entre ventanas | Ctrl+Opt+Cmd+flechas en OmniWM | Super+flechas, por defecto en niri | Win+flechas, nativo |
| Mover la ventana | Ctrl+Opt+Shift+Cmd+flechas en OmniWM | Super+Shift+flechas en niri (por defecto usa Ctrl) | Win+Shift+flechas, nativo |
| Escritorio ant./sig. | Ctrl+Opt+Cmd+PgUp/PgDn en OmniWM | Super+PgUp/PgDn, por defecto en niri | nativo |
| Vista general | Ctrl+Opt+Cmd+O en OmniWM | Super+O, por defecto en niri | nativo |
| Panel del terminal con flechas | Ctrl+Opt+flechas en Rex | Ctrl+Alt+flechas en Ghostty | Ctrl+Alt+flechas en Rex |

**macOS.** Quita el swap de modificadores (sección 2). Los atajos de OmniWM
los reasigna `make macos-omniwm` en dotmesh: pasa a Ctrl+Opt+Cmd los que OmniWM
trae en Opción, que chocan con `|`, `@`, `#` y con el salto de palabra, y los de
Ctrl+Opción+letra, que chocan con los paneles de Rex. Solo toca el campo
`binding` de `~/.config/omniwm/settings.luau`; el detalle está en
`docs/TECLADO.md` de dotmesh. OmniWM rechaza el fichero entero si no reconoce
algo, así que comprueba que ha cargado la configuración tras cada cambio.
Rectangle ya no hace falta: OmniWM mueve las ventanas entre pantallas.

**Ubuntu.** niri se configura en `~/.config/niri/config.kdl`, con Super como
modificador; `docs/TECLADO.md` de dotmesh tiene el fragmento de binds. Sus valores por defecto ya cubren el foco, los escritorios y la
vista general; falta mover la ventana con Super+Shift+flechas. Ghostty hace de
terminal mientras Rex no tenga cliente de escritorio en Linux: configúralo con
los mismos chords `ctrl+alt` que Rex para paneles y pestañas, y con Ctrl+C
que copia si hay selección y, si no, interrumpe.

Mira también las extensiones de GNOME Shell, no solo los atajos del sistema. La
extensión gTile ata por defecto las cuatro teclas `ctrl+alt+h/j/k/l` de foco de panel, que en Ubuntu usa Ghostty:

    action-contract-left    ['<Ctrl><Alt>h']
    action-contract-bottom  ['<Ctrl><Alt>j']
    action-contract-top     ['<Ctrl><Alt>k']
    action-contract-right   ['<Ctrl><Alt>l']

El síntoma es que el foco de panel de Meta encoge la ventana del terminal en vez de
mover el foco de panel. Se arregla vaciando esas cuatro:

    d=~/.local/share/gnome-shell/extensions/gTile@vibou/schemas
    for k in left right top bottom; do
      GSETTINGS_SCHEMA_DIR="$d" \
        gsettings set org.gnome.shell.extensions.gtile action-contract-$k "[]"
    done

Cómo buscar estas colisiones, porque cuesta: `gsettings list-recursively` no
lista los esquemas de las extensiones, que viven fuera de la ruta por defecto, y
`dconf dump` solo guarda lo que se aparta del valor por defecto. Una extensión
con su atajo sin tocar es invisible para las dos herramientas. Hay que leer el
`.gschema.xml` de la extensión.


**Windows.** El sistema no necesita ajustes. Ctrl+Alt equivale a AltGr en
Windows, así que un chord `ctrl+alt` sobre una letra que compone carácter en
el layout español (Ctrl+Alt+E escribe `€`) no llegaría a Rex. Las letras que
usa la capa META (h j k l z d x c n p w g q) no deberían componer nada, pero no
está verificado.

---

## 8. Rex

Rex sustituye a Herdr como multiplexor de terminal. Su configuración, en
`~/.config/rex/init.lua` (paquete `rex/` de dotmesh), replica los chords que usaba Herdr: el prefijo
`ctrl+b` y los chords directos `ctrl+alt+h/j/k/l/z/d/x/c/n/p/w/g`, que son los
de la mano derecha de META. También tiene `ctrl+alt+flechas` para el foco de
panel, que se alcanza con los modificadores de un toque de NAV.
`herdr-config.toml` se conserva como histórico.

La familia `ctrl+alt` no es una elección arbitraria. La documentación de Herdr
0.8.2 explica que mapearon los atajos por defecto de diez terminales (Ghostty,
iTerm2, Terminal.app, kitty, WezTerm, Alacritty, Warp, Windows Terminal, GNOME
Terminal, Konsole) más los atajos globales de GNOME y KDE, y que `ctrl+alt` es
la única familia de modificadores que queda casi libre en todas partes: los
terminales no la tocan, no le afecta la composición de la tecla Option en
macOS, y se transmite incluso en terminales sin protocolo de teclado moderno.

Consecuencia práctica: la capa del multiplexor son los mismos chords en los
tres sistemas, sin una sola condicional en el firmware.

`R:pfx` manda el prefijo `ctrl+b` a secas, para llegar a cualquier acción que
no esté en la capa.

---

## 9. Protocolo de prueba

Hazlo en los tres sistemas. Son quince minutos y cierran el 90 % de los
problemas de portabilidad.

**Símbolos.** Abre un editor de texto plano y teclea desde la capa SYM:

    \ | @ # ~ { } [ ] < > º ç ¡ ¿ ? ` € ^ ¨ ' + - / * = & ; :

Todos deben salir correctos. Los candidatos a fallar son `\`, `{`, `}`, `[`,
`]`, `@`, `#` y `~`, porque dependen de AltGr y el layout español de macOS no
coincide con el de PC en todos ellos. He verificado el backslash contra el
header de QMK; el resto los da Oryx por buenos, pero no he podido confirmar el
layout español de macOS con una fuente fiable, así que compruébalos. Si alguno
falla solo en macOS, dímelo con qué escribe en su lugar y lo convierto en
keycode condicional igual que el backslash.

**Acentos.** `´` + `a` debe dar `á`. `¨` (capa SYM) + `u` debe dar `ü`.

**Modificadores.** Con `U_MAIN` en Windows y con `U_CORNER` en macOS: copiar,
pegar y guardar en cualquier aplicación. En Ubuntu, `U_MAIN`+Espacio abre el
lanzador de niri; en macOS, la paleta de OmniWM. `U_MAIN`+Nav+flechas mueve el
foco, pulses antes Nav o `U_MAIN`. Con `U_CORNER` en un terminal de Ubuntu o
Windows (o `Ctrl 1×` en macOS): Ctrl+A al inicio de línea, Ctrl+C interrumpe.
Si en macOS `U_CORNER`+C no copia, es que no quitaste el swap del sistema.

**Detección.** Conmuta el ATEN a cada máquina y pulsa `OS:info` en un campo de
texto. Debe escribir el sistema correcto. Si sale "sin determinar" o el que no
es, fuerza con `OS:mac` / `OS:win` / `OS:lin` y dímelo: hay parámetros que
ajustar (`OS_DETECTION_DEBOUNCE`, ahora en 250 ms).

**Modificadores de un toque.** En NAV, toca `Ctrl 1×`, suelta NAV y pulsa
`A` en un terminal: debe ir al inicio de línea. Toca `Ctrl 1×` y `Shift 1×`
seguidos y luego una letra: deben llegar los dos. Sostén `App 1×` y haz clic
en un enlace: debe abrirse en otra pestaña.

**Navegación.** Pestaña siguiente y anterior en Brave. Cambio de escritorio.
Conmutador de aplicaciones con toques repetidos sin soltar la capa. Vista
general. Con `WM 1×` y las flechas, mover el foco entre ventanas; con `WM 1×`,
`Shift 1×` y una flecha, llevar una ventana del LG DualUp al otro monitor.

**Rex.** Con Rex abierto: `R:left` a `R:right` mueven el foco de panel,
`R:new` abre pestaña, `R:splv` divide. Con `Ctrl 1×`, `Alt 1×` y una flecha
también debe moverse el foco. Si un chord no hace nada, lo consumió el
terminal o el escritorio antes de llegar a Rex.

---

## 10. Decisiones que quizá quieras cambiar

**`Ctrl-real` está arriba a la derecha, que es un estiramiento del meñique.**
Lo puse ahí porque es una tecla de uso deliberado, no continuo: el Ctrl de un
toque de NAV y la capa META cubren el Ctrl de alta frecuencia. Si te resulta incómoda, la alternativa es
convertir Enter en mod-tap. En `keymap.c`, capa `L_BASE`, cambia `KC_ENTER` por
`RCTL_T(KC_ENTER)` y devuelve `KC_DELETE` a la posición de arriba a la derecha.
No lo hice por defecto porque estás aprendiendo mecanografía y los mod-tap
producen fallos difíciles de diagnosticar mientras la pulsación aún no es
regular.

**No hay home-row mods.** En la versión 1 se descartaron porque la
mecanografía aún no era regular. En la versión 2 se volvió a plantear y se
eligieron los modificadores de un toque en NAV: dan cualquier modificador sin
mantener nada y no añaden retardo a las letras de la capa base.

**No hay tecla para fijar NAV o SYM.** Si echas de menos dejar una capa activa,
por ejemplo para recorrer un documento largo con las flechas, se puede añadir
un `TG(L_NAV)` en META sin volver a `TT()`.

**No hay teclado numérico.** La mano derecha de SYM podría ser uno, con los
operadores ya colocados al lado. Lo dejé fuera porque implica reaprender la capa
que acabas de memorizar. Si quieres, es un cambio de diez minutos.

**El override manual de OS no se guarda en EEPROM.** El firmware de ZSA usa su
propio bloque de configuración de usuario y no quise arriesgar un conflicto. El
override vive en RAM y se pierde al conmutar de máquina, que es justo cuando la
detección automática vuelve a ejecutarse. Si la detección resulta poco fiable
detrás del ATEN, esto habrá que replantearlo.

**`ctrl+alt+l` está asignado al foco de panel derecho de Rex.** La
documentación de Herdr lo marca como bloqueo de pantalla en KDE. En niri,
Windows y macOS está libre, así que en tu caso no molesta.
