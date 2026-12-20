#include QMK_KEYBOARD_H
#include "version.h"
#include "i18n.h"
#include "os_detection.h"

#define MOON_LED_LEVEL LED_LEVEL
#ifndef ZSA_SAFE_RANGE
#define ZSA_SAFE_RANGE SAFE_RANGE
#endif

// ---------------------------------------------------------------------------
// Capas
// ---------------------------------------------------------------------------
enum layers {
    L_BASE = 0,
    L_NAV  = 1,
    L_SYM  = 2,
    L_META = 3,  // se activa manteniendo los dos pulgares interiores (tri-layer)
};

enum custom_keycodes {
    RGB_SLD = ZSA_SAFE_RANGE,

    // Modificador principal de la capa base (tecla de Bloq Mayús): el que más
    // se sostiene en cada sistema. El del gestor de ventanas en macOS
    // (Ctrl+Opt+Cmd, OmniWM) y en Ubuntu (Super, niri); Ctrl en Windows.
    U_MAIN,
    // Tecla de arriba a la derecha: Cmd en macOS, donde U_MAIN ya no lo es, y
    // Ctrl real en Ubuntu y Windows.
    U_CORNER,

    // Modificadores one-shot que dependen del host (ver os_mod()).
    U_OAPP,            // App: Cmd en macOS, Ctrl en PC
    U_OWM,             // WM: Ctrl+Opt+Cmd en macOS, Super/Win en PC

    // Edición
    U_UNDO, U_REDO, U_CUT, U_COPY, U_PASTE,

    // Movimiento de texto
    U_WLFT, U_WRGT,    // palabra izquierda / derecha
    U_LNST, U_LNEND,   // inicio / fin de línea
    U_DWBK,            // borrar palabra hacia atrás

    // Ventanas, escritorios, aplicaciones
    U_APPSW,           // conmutador de aplicaciones con modificador sostenido
    U_WINN,            // siguiente ventana de la misma aplicación
    U_DESKL, U_DESKR,  // escritorio anterior y siguiente del gestor de ventanas
    U_MSN,             // vista general: Overview de OmniWM/niri, Task View

    // Varios dependientes del host
    U_ZIN, U_ZOUT,     // zoom
    U_SHOT,            // captura de región
    U_BSLS,            // backslash
    U_EURO,            // €
    U_TILD,            // ~

    // Control manual del host detectado
    U_OSAUTO, U_OSMAC, U_OSWIN, U_OSLIN, U_OSDBG,

    // Rex (chords ctrl+alt, idénticos en los tres sistemas). En Ubuntu los
    // recibe Ghostty, configurado con los mismos chords.
    REX_PFX,                                   // prefijo ctrl+b
    REX_LEFT, REX_DOWN, REX_UP, REX_RIGHT,     // foco de panel
    REX_ZOOM, REX_SPLV, REX_SPLH, REX_CLOSE,   // paneles
    REX_NEW, REX_TABP, REX_TABN,               // pestañas
    REX_WS, REX_GOTO, REX_DETACH,              // sesión
    REX_COPY,                                  // modo copia (vim)
};

// ---------------------------------------------------------------------------
// Resolución del host
// ---------------------------------------------------------------------------
typedef enum { OSX_AUTO, OSX_MAC, OSX_WIN, OSX_LIN } os_override_t;

// Solo en RAM, a propósito: no toco el bloque EEPROM de usuario porque el
// firmware de ZSA guarda su propia configuración ahí. Al cambiar de host el
// teclado se reinicia (OS_DETECTION_KEYBOARD_RESET) y vuelve a AUTO.
static os_override_t os_override = OSX_AUTO;

static os_variant_t host_os(void) {
    switch (os_override) {
        case OSX_MAC: return OS_MACOS;
        case OSX_WIN: return OS_WINDOWS;
        case OSX_LIN: return OS_LINUX;
        default:      return detected_host_os();
    }
}

static bool host_is_mac(void) {
    os_variant_t os = host_os();
    return os == OS_MACOS || os == OS_IOS;
}

static bool host_is_win(void) {
    return host_os() == OS_WINDOWS;
}

static bool host_is_linux(void) {
    return host_os() == OS_LINUX;
}

// WM en macOS: Ctrl+Opt+Cmd, el modificador de los atajos de OmniWM. No es Hyper
// (⌃⌥⇧⌘) porque Hyper ya incluye Shift y WM+Shift (mover la ventana) llegaría
// igual que WM (mover el foco). Sostenido sin tecla va por register_mods().
#define WM_MAC_MODS (MOD_BIT(KC_LCTL) | MOD_BIT(KC_LALT) | MOD_BIT(KC_LGUI))
#define WM_MAC(kc)  LCTL(LALT(LGUI(kc)))

// Igual que os_chord(), pero para teclas que son un modificador y no un chord.
static uint8_t os_mod(uint16_t keycode) {
    const bool mac = host_is_mac();

    switch (keycode) {
        // En macOS y Ubuntu la tecla principal es la del gestor de ventanas:
        // los atajos de OmniWM y niri salen directos desde la capa base. Sin
        // host determinado se queda en Ctrl.
        case U_MAIN:
            if (host_is_linux()) return MOD_BIT(KC_LGUI);
            return mac ? WM_MAC_MODS : MOD_BIT(KC_LCTL);
        case U_CORNER: return mac ? MOD_BIT(KC_LGUI) : MOD_BIT(KC_RCTL);
        case U_OAPP:  return mac ? MOD_BIT(KC_LGUI) : MOD_BIT(KC_LCTL);
        // Gestor de ventanas: OmniWM en macOS, niri en Ubuntu, el de Windows.
        case U_OWM:   return mac ? WM_MAC_MODS      : MOD_BIT(KC_LGUI);
        case U_APPSW: return mac ? MOD_BIT(KC_LGUI) : MOD_BIT(KC_LALT);
    }
    return 0;
}

// Devuelve el chord real para un keycode semántico, o KC_NO si no aplica.
static uint16_t os_chord(uint16_t keycode) {
    const bool mac = host_is_mac();
    const bool win = host_is_win();

    switch (keycode) {
        // --- Edición ---
        case U_UNDO:  return mac ? LGUI(KC_Z)        : LCTL(KC_Z);
        case U_REDO:  return mac ? LGUI(LSFT(KC_Z))  : LCTL(LSFT(KC_Z));
        case U_CUT:   return mac ? LGUI(KC_X)        : LCTL(KC_X);
        case U_COPY:  return mac ? LGUI(KC_C)        : LCTL(KC_C);
        case U_PASTE: return mac ? LGUI(KC_V)        : LCTL(KC_V);

        // --- Movimiento de texto ---
        // En macOS el salto de palabra es Option, en PC es Ctrl.
        case U_WLFT:  return mac ? LALT(KC_LEFT)     : LCTL(KC_LEFT);
        case U_WRGT:  return mac ? LALT(KC_RIGHT)    : LCTL(KC_RIGHT);
        // En macOS, Home/End van al inicio/fin del documento, no de la línea.
        case U_LNST:  return mac ? LGUI(KC_LEFT)     : KC_HOME;
        case U_LNEND: return mac ? LGUI(KC_RIGHT)    : KC_END;
        case U_DWBK:  return mac ? LALT(KC_BSPC)     : LCTL(KC_BSPC);

        // --- Ventanas y escritorios ---
        case U_WINN:
            if (mac) return LGUI(ES_MORD);      // Cmd+` (tecla a la izquierda del 1)
            if (win) return LALT(KC_TAB);       // Windows no tiene equivalente por app
            return LALT(ES_MORD);               // GNOME: "cambiar ventanas de una aplicación"
        // OmniWM ignora los Spaces de macOS y tiene escritorios propios; se
        // configuran en WM+PgUp/PgDn (make macos-omniwm en dotmesh), igual que niri en Super.
        // niri apila los escritorios en vertical: por eso PgUp/PgDn y no ←/→.
        case U_DESKL:
            if (mac) return WM_MAC(KC_PGUP);
            if (win) return LGUI(LCTL(KC_LEFT));
            return LGUI(KC_PGUP);               // niri: focus-workspace-up
        case U_DESKR:
            if (mac) return WM_MAC(KC_PGDN);
            if (win) return LGUI(LCTL(KC_RIGHT));
            return LGUI(KC_PGDN);               // niri: focus-workspace-down
        case U_MSN:
            if (mac) return WM_MAC(KC_O);       // OmniWM: toggleOverview
            if (win) return LGUI(KC_TAB);       // Task View
            return LGUI(KC_O);                  // niri: toggle-overview

        // --- Varios ---
        case U_ZIN:   return mac ? LGUI(ES_PLUS)     : LCTL(ES_PLUS);
        case U_ZOUT:  return mac ? LGUI(ES_MINS)     : LCTL(ES_MINS);
        case U_SHOT:
            if (mac) return LGUI(LSFT(KC_4));
            if (win) return LGUI(LSFT(KC_S));
            // En GNOME la captura de región es ImprPant a secas: abre el
            // selector. Shift+ImprPant es la captura instantánea de la
            // pantalla entera, sin selección ni edición.
            return KC_PSCR;
        case U_BSLS:  return mac ? ES_BSLS_MAC       : ES_BSLS_PC;
        // En el español de macOS, Opción+5 es ∞ y el euro va en Opción+E.
        case U_EURO:  return mac ? LALT(KC_E)        : ES_EURO;
        // En PC AltGr+4 da ~. En macOS Opción+4 es ¢; ~ es Opción+ñ, y es
        // muerta, así que en mac lo resuelve process_record_user con un espacio.
        case U_TILD:  return ES_TILD;

        // --- Rex: ctrl+alt, idéntico en los tres sistemas ---
        case REX_PFX:    return LCTL(KC_B);
        case REX_LEFT:   return LCTL(LALT(KC_H));
        case REX_DOWN:   return LCTL(LALT(KC_J));
        case REX_UP:     return LCTL(LALT(KC_K));
        case REX_RIGHT:  return LCTL(LALT(KC_L));
        case REX_ZOOM:   return LCTL(LALT(KC_Z));
        case REX_SPLV:   return LCTL(LALT(KC_D));
        case REX_SPLH:   return LCTL(LALT(LSFT(KC_D)));
        case REX_CLOSE:  return LCTL(LALT(KC_X));
        case REX_NEW:    return LCTL(LALT(KC_C));
        case REX_TABP:   return LCTL(LALT(KC_P));
        case REX_TABN:   return LCTL(LALT(KC_N));
        case REX_WS:     return LCTL(LALT(KC_W));
        case REX_GOTO:   return LCTL(LALT(KC_G));
        case REX_DETACH: return LCTL(LALT(KC_Q));
        case REX_COPY:   return LCTL(LALT(KC_V));
    }
    return KC_NO;
}

// ---------------------------------------------------------------------------
// Keymap
// ---------------------------------------------------------------------------
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

  // BASE. La tecla de Bloq Mayús es U_MAIN (WM en mac, Super en Ubuntu, Ctrl
  // en Windows) y la de arriba a la derecha es U_CORNER (Cmd en mac, Ctrl de
  // verdad en Ubuntu y Windows).
  // Nav y Sym solo están activas mientras se sostienen.
  [L_BASE] = LAYOUT_voyager(
    KC_ESCAPE,      KC_1,           KC_2,           KC_3,           KC_4,           KC_5,                                           KC_6,           KC_7,           KC_8,           KC_9,           KC_0,           U_CORNER,
    KC_TAB,         KC_Q,           KC_W,           KC_E,           KC_R,           KC_T,                                           KC_Y,           KC_U,           KC_I,           KC_O,           KC_P,           KC_ENTER,
    U_MAIN,          KC_A,           KC_S,           KC_D,           KC_F,           KC_G,                                           KC_H,           KC_J,           KC_K,           KC_L,           ES_NTIL,        ES_ACUT,
    KC_LEFT_SHIFT,  KC_Z,           KC_X,           KC_C,           KC_V,           KC_B,                                           KC_N,           KC_M,           KC_COMMA,       KC_DOT,         ES_MINS,        KC_RIGHT_SHIFT,
                                                    KC_BSPC,        MO(L_NAV),                                      MO(L_SYM),      KC_SPACE
  ),

  // NAV. Mano izquierda: lo que se usa con el ratón en la derecha. Fila
  // superior para moverse entre apps, pestañas y escritorios; fila de inicio
  // con modificadores one-shot; fila inferior para editar.
  // Mano derecha: movimiento dentro del texto, y debajo lo que no se usa con
  // el ratón en la mano (zoom, captura, ventana, vista general).
  // La columna exterior izquierda es transparente en Bloq Mayús y Shift: el
  // modificador principal y Shift hacen lo mismo que en BASE, se pulsen antes
  // o después que Nav (Super+Nav+flechas en niri no depende del orden).
  [L_NAV] = LAYOUT_voyager(
    KC_ESCAPE,      KC_F1,          KC_F2,          KC_F3,          KC_F4,          KC_F5,                                          KC_F6,          KC_F7,          KC_F8,          KC_F9,          KC_F10,         KC_F11,
    KC_TAB,         U_APPSW,        LCTL(LSFT(KC_TAB)),LCTL(KC_TAB),U_DESKL,        U_DESKR,                                        U_LNST,         KC_PAGE_UP,     KC_UP,          KC_PGDN,        U_LNEND,        KC_ENTER,
    KC_TRANSPARENT, U_OAPP,         OSM(MOD_LALT),  OSM(MOD_LCTL),  OSM(MOD_LSFT),  U_OWM,                                          U_WLFT,         KC_LEFT,        KC_DOWN,        KC_RIGHT,       U_WRGT,         KC_DELETE,
    KC_TRANSPARENT, U_UNDO,         U_CUT,          U_COPY,         U_PASTE,        U_REDO,                                         U_ZOUT,         U_ZIN,          U_SHOT,         U_WINN,         U_MSN,          KC_TRANSPARENT,
                                                    U_DWBK,         KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_SPACE
  ),

  // SYM. Izquierda: aperturas en la fila de inicio y cierres debajo.
  // Derecha: en la fila de inicio lo que más se teclea al programar.
  [L_SYM] = LAYOUT_voyager(
    KC_TRANSPARENT, ES_IEXL,        ES_IQUE,        ES_QUOT,        ES_QUES,        ES_GRV,                                         U_EURO,         ES_DQUO,        ES_PERC,        ES_DLR,         ES_UNDS,        KC_TRANSPARENT,
    KC_TRANSPARENT, ES_PIPE,        ES_AT,          ES_HASH,        U_TILD,         ES_AMPR,                                        ES_PLUS,        ES_MINS,        ES_SLSH,        ES_ASTR,        ES_MORD,        KC_ENTER,
    KC_TRANSPARENT, ES_LCBR,        ES_LBRC,        ES_LPRN,        ES_LABK,        ES_EQL,                                         ES_SCLN,        ES_COLN,        ES_EQL,         ES_EXLM,        ES_QUES,        KC_TRANSPARENT,
    KC_TRANSPARENT, ES_RCBR,        ES_RBRC,        ES_RPRN,        ES_RABK,        U_BSLS,                                         ES_CIRC,        ES_DIAE,        KC_TRANSPARENT, KC_TRANSPARENT, ES_CCED,        KC_TRANSPARENT,
                                                    KC_BSPC,        KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_SPACE
  ),

  // META. Mantén los dos pulgares interiores a la vez.
  // Izquierda: multimedia, host, LEDs. Derecha: Rex sobre h/j/k/l reales.
  [L_META] = LAYOUT_voyager(
    QK_BOOT,        KC_AUDIO_VOL_DOWN,KC_AUDIO_VOL_UP,KC_AUDIO_MUTE,KC_MEDIA_PLAY_PAUSE,KC_MEDIA_NEXT_TRACK,                                       REX_COPY,          KC_NO,          KC_NO,          KC_NO,          KC_NO,          KC_NO,
    KC_NO,          U_OSAUTO,       U_OSMAC,        U_OSWIN,        U_OSLIN,        U_OSDBG,                                        REX_SPLH,       REX_SPLV,       REX_NEW,        REX_TABP,       REX_TABN,       KC_ENTER,
    KC_NO,          RM_TOGG,        RM_NEXT,        RM_HUEU,        RM_VALU,        TOGGLE_LAYER_COLOR,                             REX_LEFT,       REX_DOWN,       REX_UP,         REX_RIGHT,      REX_ZOOM,       KC_NO,
    KC_NO,          EE_CLR,         RGB_SLD,        RM_HUED,        RM_VALD,        KC_MEDIA_PREV_TRACK,                                       REX_PFX,        REX_CLOSE,      REX_DETACH,     REX_WS,         REX_GOTO,       KC_NO,
                                                    KC_NO,          KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_NO
  ),
};

// META se alcanza manteniendo NAV y SYM a la vez. No gasta ninguna tecla.
layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, L_NAV, L_SYM, L_META);
}

// ---------------------------------------------------------------------------
// Conmutador de aplicaciones con modificador sostenido
// ---------------------------------------------------------------------------
// Cmd+Tab (mac) o Alt+Tab (PC) solo sirven si el modificador se mantiene entre
// pulsaciones. Aquí se mantiene durante APPSW_TIMEOUT ms tras el último toque,
// para poder recorrer la lista con toques repetidos.
#define APPSW_TIMEOUT 900

static bool     appsw_active = false;
static uint16_t appsw_timer  = 0;
static uint8_t  appsw_mod    = 0;

static void appsw_tap(void) {
    if (!appsw_active) {
        appsw_mod = os_mod(U_APPSW);
        register_mods(appsw_mod);
        appsw_active = true;
    }
    appsw_timer = timer_read();
    tap_code(KC_TAB);
}

static void appsw_task(void) {
    if (appsw_active && timer_elapsed(appsw_timer) > APPSW_TIMEOUT) {
        unregister_mods(appsw_mod);
        appsw_active = false;
    }
}

// ---------------------------------------------------------------------------
// One-shot con modificador según el host
// ---------------------------------------------------------------------------
// OSM() fija el modificador al compilar, así que App y WM, que cambian con el
// host, imitan aquí su comportamiento: un toque aplica el modificador a la
// siguiente tecla (y se encadena con los OSM nativos); sostenido actúa como
// modificador normal en cuanto se pulsa otra tecla o pasa TAPPING_TERM, para
// que también sirva con clics de ratón.
typedef struct {
    bool     down;   // la tecla está pulsada
    bool     held;   // ya actúa como modificador sostenido
    uint8_t  mods;   // los registrados en la pulsación, por si cambia el host
    uint16_t timer;
} osm_state_t;

static osm_state_t osm[2];  // 0: U_OAPP, 1: U_OWM

static void osm_hold_all(void) {
    for (int i = 0; i < 2; i++) {
        if (osm[i].down && !osm[i].held) {
            register_mods(osm[i].mods);
            osm[i].held = true;
        }
    }
}

static void osm_event(uint16_t keycode, bool pressed) {
    osm_state_t *o = &osm[keycode == U_OWM];
    if (pressed) {
        *o = (osm_state_t){.down = true, .mods = os_mod(keycode), .timer = timer_read()};
    } else if (o->down) {
        if (o->held) {
            unregister_mods(o->mods);
        } else {
            add_oneshot_mods(o->mods);
        }
        o->down = false;
    }
}

static void osm_task(void) {
    for (int i = 0; i < 2; i++) {
        if (osm[i].down && !osm[i].held && timer_elapsed(osm[i].timer) > TAPPING_TERM) {
            register_mods(osm[i].mods);
            osm[i].held = true;
        }
    }
}

// ---------------------------------------------------------------------------
// process_record_user
// ---------------------------------------------------------------------------
static uint8_t u_main_mod = 0;
static uint8_t u_corner_mod = 0;

// Pausa entre el modificador y la tecla en los símbolos con modificador.
#define MOD_KEY_DELAY 10

// QK_MODS guarda los modificadores en 5 bits (bit 4 = mano derecha); los
// informes HID usan 8 bits, uno por modificador.
static bool is_left_hand(uint8_t kc) {
    switch (kc) {
    case KC_GRV: case KC_1 ... KC_5:
    case KC_Q: case KC_W: case KC_E: case KC_R: case KC_T:
    case KC_A: case KC_S: case KC_D: case KC_F: case KC_G:
    case KC_NUBS: case KC_Z: case KC_X: case KC_C: case KC_V: case KC_B:
        return true;
    default:
        return false;
    }
}

static uint8_t mods5_to_mods8(uint8_t m) {
    return (m & 0x10) ? (uint8_t)((m & 0x0F) << 4) : (uint8_t)(m & 0x0F);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // Otra tecla pulsada con un one-shot propio abajo: el one-shot pasa a
    // modificador sostenido antes de que se procese esa tecla.
    if (record->event.pressed && keycode != U_OAPP && keycode != U_OWM) {
        osm_hold_all();
    }

    switch (keycode) {
    case QK_MODS ... QK_MODS_MAX:
        // Las teclas de consumo (volumen, media) con modificadores se
        // comportan de forma distinta en cada sistema; esto asegura que el
        // modificador se aplique a la tecla pulsada.
        if (IS_CONSUMER_KEYCODE(QK_MODS_GET_BASIC_KEYCODE(keycode))) {
            if (record->event.pressed) {
                add_mods(QK_MODS_GET_MODS(keycode));
                send_keyboard_report();
                wait_ms(2);
                register_code(QK_MODS_GET_BASIC_KEYCODE(keycode));
                return false;
            } else {
                wait_ms(2);
                del_mods(QK_MODS_GET_MODS(keycode));
            }
            break;
        }
        // Resto de símbolos con modificador (" = Shift+2, { = AltGr+´…). QMK
        // manda el modificador y la tecla con menos de 1 ms de diferencia, y
        // algunos editores web (SurveyMonkey con las comillas dobles) pierden
        // la pulsación. Se separan como lo haría un Shift pulsado a mano.
        {
            uint8_t mods = mods5_to_mods8(QK_MODS_GET_MODS(keycode));
            uint8_t kc   = QK_MODS_GET_BASIC_KEYCODE(keycode);
            // Shift del lado contrario a la tecla, como al teclear a dos
            // manos. Monkeytype, con «opposite shift mode», descarta el
            // carácter si llega Shift izquierdo con una tecla izquierda (las
            // comillas de Sym son Shift+2).
            if (mods == MOD_BIT(KC_LSFT) && is_left_hand(kc)) {
                mods = MOD_BIT(KC_RSFT);
            }
            if (record->event.pressed) {
                add_weak_mods(mods);
                send_keyboard_report();
                wait_ms(MOD_KEY_DELAY);
                register_code(kc);
            } else {
                unregister_code(kc);
                wait_ms(MOD_KEY_DELAY);
                del_weak_mods(mods);
                send_keyboard_report();
            }
            return false;
        }

    case RGB_SLD:
        if (record->event.pressed) {
            rgblight_mode(1);
        }
        return false;

    // Modificador principal. Se recuerda qué modificador se registró en la
    // pulsación para liberar el mismo al soltar, aunque el host cambie.
    case U_MAIN:
        if (record->event.pressed) {
            u_main_mod = os_mod(U_MAIN);
            register_mods(u_main_mod);
        } else {
            unregister_mods(u_main_mod);
            u_main_mod = 0;
        }
        return false;

    case U_CORNER:
        if (record->event.pressed) {
            u_corner_mod = os_mod(U_CORNER);
            register_mods(u_corner_mod);
        } else {
            unregister_mods(u_corner_mod);
            u_corner_mod = 0;
        }
        return false;

    case U_OAPP:
    case U_OWM:
        osm_event(keycode, record->event.pressed);
        return false;

    case U_APPSW:
        if (record->event.pressed) {
            appsw_tap();
        }
        return false;

    // Control manual del host, por si la detección falla detrás del KVM.
    case U_OSAUTO: if (record->event.pressed) os_override = OSX_AUTO; return false;
    case U_OSMAC:  if (record->event.pressed) os_override = OSX_MAC;  return false;
    case U_OSWIN:  if (record->event.pressed) os_override = OSX_WIN;  return false;
    case U_OSLIN:  if (record->event.pressed) os_override = OSX_LIN;  return false;

    // SEND_STRING escribe como si el host tuviera layout inglés. Con el
    // español, ':' sale como 'Ñ' y '/' como '-', así que el texto usa solo
    // letras, espacios y comas, que coinciden en los dos.
    case U_OSDBG:
        if (record->event.pressed) {
            switch (detected_host_os()) {
                case OS_MACOS:   SEND_STRING("detectado macOS"); break;
                case OS_IOS:     SEND_STRING("detectado iOS"); break;
                case OS_WINDOWS: SEND_STRING("detectado Windows"); break;
                case OS_LINUX:   SEND_STRING("detectado Linux"); break;
                default:         SEND_STRING("detectado sin determinar"); break;
            }
            switch (os_override) {
                case OSX_MAC: SEND_STRING(", forzado macOS"); break;
                case OSX_WIN: SEND_STRING(", forzado Windows"); break;
                case OSX_LIN: SEND_STRING(", forzado Linux"); break;
                default:      SEND_STRING(", forzado no"); break;
            }
        }
        return false;

    case U_TILD:
        if (host_is_mac()) {
            if (record->event.pressed) {
                tap_code16(LALT(ES_NTIL));
                tap_code(KC_SPACE);
            }
            return false;
        }
        break;

    default: {
        // Todos los keycodes semánticos pasan por aquí. Se usa
        // register/unregister en lugar de tap para que mantener la tecla
        // repita (flechas de palabra, cambio de escritorio, etc.).
        uint16_t chord = os_chord(keycode);
        if (chord != KC_NO) {
            if (record->event.pressed) {
                register_code16(chord);
            } else {
                unregister_code16(chord);
            }
            return false;
        }
        break;
    }
    }
    return true;
}

void matrix_scan_user(void) {
    appsw_task();
    osm_task();
}

// ---------------------------------------------------------------------------
// LEDs
// ---------------------------------------------------------------------------
extern rgb_config_t rgb_matrix_config;

RGB hsv_to_rgb_with_value(HSV hsv) {
    RGB   rgb = hsv_to_rgb(hsv);
    float f   = (float)rgb_matrix_config.hsv.v / UINT8_MAX;
    return (RGB){f * rgb.r, f * rgb.g, f * rgb.b};
}

void keyboard_post_init_user(void) {
    rgb_matrix_enable();
    // Los OSM() de Nav dependen de un interruptor de QMK guardado en la EEPROM
    // de configuración (no en el bloque de usuario). Una EEPROM escrita por un
    // firmware anterior puede tenerlo apagado, y entonces Shift/Alt/Ctrl 1×
    // actúan como modificadores normales. U_OAPP/U_OWM no dependen de él.
    if (!is_oneshot_enabled()) {
        oneshot_enable();
    }
}

// El color de la capa BASE indica el host detectado, para que sepas de un
// vistazo qué semántica de modificadores está activa tras conmutar el KVM.
//   macOS   -> violeta   Windows -> azul violáceo
//   Linux   -> lima      sin determinar -> verde
// Son los colores que se veían antes de corregir los canales (ver
// set_layer_color): se conservan para que la capa base no cambie.
static uint8_t base_hue(void) {
    switch (host_os()) {
        case OS_MACOS:
        case OS_IOS:     return 213;
        case OS_WINDOWS: return 181;
        case OS_LINUX:   return 65;
        default:         return 85;
    }
}

#include "ledmap.h"

void set_layer_color(int layer) {
    for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        HSV hsv;
        if (layer == L_BASE) {
            uint8_t l = pgm_read_byte(&ledmap[L_BASE][i][2]);
            if (!l) {
                rgb_matrix_set_color(i, 0, 0, 0);
                continue;
            }
            // Las dos teclas modificadoras cambian de significado según el
            // host, así que se marcan con un tono desplazado.
            uint8_t h = pgm_read_byte(&ledmap[L_BASE][i][0]);
            hsv = (HSV){.h = (uint8_t)(base_hue() + h), .s = pgm_read_byte(&ledmap[L_BASE][i][1]), .v = l};
        } else {
            hsv = (HSV){
                .h = pgm_read_byte(&ledmap[layer][i][0]),
                .s = pgm_read_byte(&ledmap[layer][i][1]),
                .v = pgm_read_byte(&ledmap[layer][i][2]),
            };
        }
        if (!hsv.h && !hsv.s && !hsv.v) {
            rgb_matrix_set_color(i, 0, 0, 0);
        } else {
            // Los LEDs de este Voyager reciben el rojo y el verde cambiados:
            // un rojo se ve verde. Se cruzan aquí para que el HSV de ledmap.h
            // sea el color que se ve.
            RGB rgb = hsv_to_rgb_with_value(hsv);
            rgb_matrix_set_color(i, rgb.g, rgb.r, rgb.b);
        }
    }
}

bool rgb_matrix_indicators_user(void) {
    if (rawhid_state.rgb_control) {
        return false;
    }
    if (!keyboard_config.disable_layer_led) {
        switch (biton32(layer_state)) {
            case L_BASE: set_layer_color(L_BASE); break;
            case L_NAV:  set_layer_color(L_NAV);  break;
            case L_SYM:  set_layer_color(L_SYM);  break;
            case L_META: set_layer_color(L_META); break;
            default:
                if (rgb_matrix_get_flags() == LED_FLAG_NONE) {
                    rgb_matrix_set_color_all(0, 0, 0);
                }
        }
    } else {
        if (rgb_matrix_get_flags() == LED_FLAG_NONE) {
            rgb_matrix_set_color_all(0, 0, 0);
        }
    }
    return true;
}
