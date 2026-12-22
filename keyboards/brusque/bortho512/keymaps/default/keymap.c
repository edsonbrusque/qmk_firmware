#include QMK_KEYBOARD_H

#define _QWERTY 0
#define _FN 1
#define _ADJUST 2
#define _MIDI 3

enum custom_keycodes {
  QWERTY = SAFE_RANGE,
  // Unicode symbols via Alt+Numpad
  DEG_SYM,  // ° Degree symbol
  SUP_ONE,  // ¹ Superscript 1
  SUP_TWO,  // ² Superscript 2
  SUP_THR,  // ³ Superscript 3
  ORD_MAS,  // º Masculine ordinal
  ORD_FEM   // ª Feminine ordinal
};

#define XFN TT(_FN)
#define ALT_F4 LALT(KC_F4)
#define XSHIFT OSM(MOD_LSFT)
#define XENTER RSFT_T(KC_ENT)  // Right Shift when held, Enter when tapped
#define XESC MT(MOD_LSFT, KC_ESC)

// Digit when tapped, mouse button while held (pan/orbit in design software).
// LT(0, ...) only borrows QMK's tap-hold timing: process_record_user replaces its hold action.
#define ONE_LMB LT(0, KC_1)
#define TWO_MMB LT(0, KC_2)
#define THR_RMB LT(0, KC_3)
#define MOUSE_HOLD_TERM 150  // ms before a held digit becomes a mouse button

// Forward declare startup_user for AUDIO_ENABLE
#ifdef AUDIO_ENABLE
void startup_user(void);
#endif


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

// Qwerty (hold 1/2/3 for left/middle/right mouse button)
// ,-----------------------------------------------------------------------------------.
// |  Esc |   1  |   2  |   3  |   4  |   5  |   6  |   7  |   8  |   9  |   0  |   -  |
// |------+------+------+------+------+------+------+------+------+------+------+------|
// |  Tab |   Q  |   W  |   E  |   R  |   T  |   Y  |   U  |   I  |   O  |   P  |   =  |
// |------+------+------+------+------+-------------+------+------+------+------+------|
// |   `  |   A  |   S  |   D  |   F  |   G  |   H  |   J  |   K  |   L  |   ;  |   '  |
// |------+------+------+------+------+------|------+------+------+------+------+------|
// | Shift|   Z  |   X  |   C  |   V  |   B  |   N  |   M  |   ,  |   .  |   /  |SftEnt|
// |------+------+------+------+------+------+------+------+------+------+------+------|
// | Ctrl |  GUI |  Alt |   \  |  FN  | Bksp | Space|  FN  | Left | Down |  Up  | Right|
// `-----------------------------------------------------------------------------------'

  [_QWERTY] = LAYOUT(
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
       XESC, ONE_LMB, TWO_MMB, THR_RMB,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0, KC_MINS,
//|--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------|
     KC_TAB,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,  KC_EQL,
//|--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------|
     KC_GRV,    KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L, KC_SCLN, KC_QUOT,
//|--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------|
     XSHIFT,    KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M, KC_COMM,  KC_DOT, KC_SLSH,  XENTER,
//|--------+--------+--------+--------+--------+-----------------+--------+--------+--------+--------+--------|
    KC_LCTL, KC_LGUI, KC_LALT, KC_BSLS,     XFN, KC_BSPC,  KC_SPC,     XFN, KC_LEFT, KC_DOWN,   KC_UP, KC_RGHT
//`--------+--------+--------+--------+--------+-----------------+--------+--------+--------+--------+--------'
),

// FN
// ,-----------------------------------------------------------------------------------.
// |  Esc |  F1  |  F2  |  F3  |  F4  |   [  |   ]  |   7  |   8  |   9  |   /  | Bksp |
// |------+------+------+------+------+------+------+------+------+------+------+------|
// |  Tab |  F5  |  F6  |  F7  |  F8  |   {  |   }  |   4  |   5  |   6  |   *  |   =  |
// |------+------+------+------+------+-------------+------+------+------+------+------|
// | Close|  F9  |  F10 |  F11 |  F12 |      |      |   1  |   2  |   3  |   -  |      |
// |------+------+------+------+------+------|------+------+------+------+------+------|
// | Shift|  F13 |  F14 |  F15 |  F16 |      |      |   0  |   ,  |   .  |   +  |PEnter|
// |------+------+------+------+------+------+------+------+------+------+------+------|
// | RCtrl| RGUI | RAlt | Nlock|  FN  |  Del |  Ins |  FN  | Home | PgDn | PgUp |  End |
// `-----------------------------------------------------------------------------------'

[_FN] = LAYOUT(
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
     KC_ESC,   KC_F1,   KC_F2,   KC_F3,   KC_F4, KC_LBRC, KC_RBRC,   KC_P7,   KC_P8,   KC_P9, KC_PSLS, KC_BSPC,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
     KC_TAB,   KC_F5,   KC_F6,   KC_F7,   KC_F8, KC_LCBR, KC_RCBR,   KC_P4,   KC_P5,   KC_P6, KC_PAST,  KC_EQL,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
     ALT_F4,   KC_F9,  KC_F10,  KC_F11,  KC_F12, XXXXXXX, XXXXXXX,   KC_P1,   KC_P2,   KC_P3, KC_PMNS, XXXXXXX,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    KC_LSFT,  KC_F13,  KC_F14,  KC_F15,  KC_F16, XXXXXXX, XXXXXXX,   KC_P0, KC_PCMM, KC_PDOT, KC_PPLS, KC_PENT,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    KC_RCTL, KC_RGUI, KC_RALT,  KC_NUM, _______,  KC_DEL,  KC_INS, _______, KC_HOME, KC_PGDN, KC_PGUP,  KC_END
//`--------+--------+--------+--------+--------+-----------------+--------+--------+--------+--------+--------'
),

// Adjust (both FN keys held)
// ,-----------------------------------------------------------------------------------.
// |      |   ¹  |   ²  |   ³  |      |      |      |      |      |      |   °  | RESET|
// |------+------+------+------+------+------+------+------+------+------+------+------|
// |      |      |      |      |      |      |      |      |      |   º  | PrtSc|      |
// |------+------+------+------+------+-------------+------+------+------+------+------|
// |      |   ª  | ScrLk|      |      |      |      |      |      |      |      |      |
// |------+------+------+------+------+------|------+------+------+------+------+------|
// |      |      |      | Caps |      |      |      |      |  Stop|  Prev|  Next| Play |
// |------+------+------+------+------+------+------+------+------+------+------+------|
// |      |      |      |      |      |      |      |      |  Mute| VolDn| VolUp| MIDI |
// `-----------------------------------------------------------------------------------'

[_ADJUST] = LAYOUT(
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    XXXXXXX, SUP_ONE, SUP_TWO, SUP_THR, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, DEG_SYM, QK_BOOT,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, ORD_MAS, KC_PSCR, XXXXXXX,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    XXXXXXX, ORD_FEM, KC_SCRL, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    XXXXXXX, XXXXXXX, XXXXXXX, KC_CAPS, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_MSTP, KC_MPRV, KC_MNXT, KC_MPLY,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______, XXXXXXX, XXXXXXX, _______, KC_MUTE, KC_VOLD, KC_VOLU, TG(_MIDI)
//`--------+--------+--------+--------+--------+-----------------+--------+--------+--------+--------+--------'
),

// MIDI (enter from Adjust layer, exit by pressing bottom-row E7+G7+B7 simultaneously)
// Notes laid out sequentially: top-left = C3, ascending left to right, top to bottom
// ,-----------------------------------------------------------------------------------.
// |  C3  |  C#3 |  D3  |  D#3 |  E3  |  F3  |  F#3 |  G3  |  G#3 |  A3  |  A#3 |  B3  |
// |------+------+------+------+------+------+------+------+------+------+------+------|
// |  C4  |  C#4 |  D4  |  D#4 |  E4  |  F4  |  F#4 |  G4  |  G#4 |  A4  |  A#4 |  B4  |
// |------+------+------+------+------+------+------+------+------+------+------+------|
// |  C5  |  C#5 |  D5  |  D#5 |  E5  |  F5  |  F#5 |  G5  |  G#5 |  A5  |  A#5 |  B5  |
// |------+------+------+------+------+------+------+------+------+------+------+------|
// |  C6  |  C#6 |  D6  |  D#6 |  E6  |  F6  |  F#6 |  G6  |  G#6 |  A6  |  A#6 |  B6  |
// |------+------+------+------+------+------+------+------+------+------+------+------|
// |  C7  |  C#7 |  D7  |  D#7 |  E7  |  F7  |  F#7 |  G7  |  G#7 |  A7  |  A#7 |  B7  |
// `-----------------------------------------------------------------------------------'

[_MIDI] = LAYOUT(
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
      MI_C,   MI_Cs,    MI_D,   MI_Ds,    MI_E,    MI_F,   MI_Fs,    MI_G,   MI_Gs,    MI_A,   MI_As,    MI_B,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
     MI_C1,  MI_Cs1,   MI_D1,  MI_Ds1,   MI_E1,   MI_F1,  MI_Fs1,   MI_G1,  MI_Gs1,   MI_A1,  MI_As1,   MI_B1,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
     MI_C2,  MI_Cs2,   MI_D2,  MI_Ds2,   MI_E2,   MI_F2,  MI_Fs2,   MI_G2,  MI_Gs2,   MI_A2,  MI_As2,   MI_B2,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
     MI_C3,  MI_Cs3,   MI_D3,  MI_Ds3,   MI_E3,   MI_F3,  MI_Fs3,   MI_G3,  MI_Gs3,   MI_A3,  MI_As3,   MI_B3,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
     MI_C4,  MI_Cs4,   MI_D4,  MI_Ds4,   MI_E4,   MI_F4,  MI_Fs4,   MI_G4,  MI_Gs4,   MI_A4,  MI_As4,   MI_B4
//`--------+--------+--------+--------+--------+-----------------+--------+--------+--------+--------+--------'
)

};

#ifdef AUDIO_ENABLE
// More noticeable startup sound
float tone_startup[][2] = {
  {NOTE_E6, 10},
  {NOTE_G6, 10},
  {NOTE_E7, 10},
  {NOTE_C7, 10},
  {NOTE_D7, 10},
  {NOTE_G7, 10}
};

float tone_goodbye[][2] = SONG(GOODBYE_SOUND);

// Layer LOCKED sounds (for TapToggle)
float tone_fn_locked[][2] = {
  {NOTE_C5, 15},
  {NOTE_E5, 15},
  {NOTE_G5, 15},
  {NOTE_C6, 30}  // Higher ending note for "locked"
};

float tone_fn_unlocked[][2] = {
  {NOTE_C6, 15},
  {NOTE_G5, 15},
  {NOTE_E5, 15},
  {NOTE_C5, 30}  // Lower ending note for "unlocked"
};

// MIDI layer enter/exit sounds
float tone_midi_on[][2] = {
  {NOTE_C5, 8},
  {NOTE_E5, 8},
  {NOTE_G5, 8},
  {NOTE_C6, 8},
  {NOTE_E6, 16}
};

float tone_midi_off[][2] = {
  {NOTE_E6, 8},
  {NOTE_C6, 8},
  {NOTE_G5, 8},
  {NOTE_E5, 8},
  {NOTE_C5, 16}
};

// Keep these for potential use
float tone_qwerty[][2] = SONG(QWERTY_SOUND);
float music_scale[][2] = SONG(MUSIC_SCALE_SOUND);
#endif

void persistent_default_layer_set(uint16_t default_layer) {
  eeconfig_update_default_layer(default_layer);
  default_layer_set(default_layer);
}

// Status LEDs (RX = B0, TX = D5) are active-low
#define LED_ON  false
#define LED_OFF true
// Timer bit that flips every 256 ms: ~2 Hz blink without a division in the scan loop
#define MIDI_BLINK_TIMER_BIT 0x100

// Global variable to track FN lock state for LED
static bool fn_locked = false;
// Track how many FN keys are held for ADJUST activation
static uint8_t fn_keys_held = 0;

// MIDI exit chord: bottom-row E7+G7+B7 (keycodes MI_E4/MI_G4/MI_B4) held together leaves the MIDI layer
#define MIDI_EXIT_E4    (1 << 0)
#define MIDI_EXIT_G4    (1 << 1)
#define MIDI_EXIT_B4    (1 << 2)
#define MIDI_EXIT_CHORD (MIDI_EXIT_E4 | MIDI_EXIT_G4 | MIDI_EXIT_B4)
static uint8_t midi_exit_held = 0;

// Returns true when this event completes the exit chord
static bool midi_exit_chord_complete(uint16_t keycode, bool pressed) {
  uint8_t bit;
  switch (keycode) {
    case MI_E4: {
      bit = MIDI_EXIT_E4;
      break;
    }
    case MI_G4: {
      bit = MIDI_EXIT_G4;
      break;
    }
    case MI_B4: {
      bit = MIDI_EXIT_B4;
      break;
    }
    default: {
      return false;
    }
  }
  if (pressed) {
    midi_exit_held |= bit;
  } else {
    midi_exit_held &= ~bit;
  }
  if (midi_exit_held == MIDI_EXIT_CHORD) {
    midi_exit_held = 0;
    return true;
  }
  return false;
}

// Mouse button a tap-hold digit acts as while held, or 0 for any other key.
// HID button order is left, right, middle.
static uint8_t mouse_hold_button(uint16_t keycode) {
  switch (keycode) {
    case ONE_LMB: {
      return MOUSE_BTN1;
    }
    case TWO_MMB: {
      return MOUSE_BTN3;
    }
    case THR_RMB: {
      return MOUSE_BTN2;
    }
    default: {
      return 0;
    }
  }
}

// Sends the report directly: MOUSEKEY_ENABLE would add ~1.4 KB of cursor/wheel code
static void set_mouse_button(uint8_t button, bool pressed) {
  static report_mouse_t report = {0};
  if (pressed) {
    report.buttons |= button;
  } else {
    report.buttons &= ~button;
  }
  host_mouse_send(&report);
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
  return mouse_hold_button(keycode) ? MOUSE_HOLD_TERM : TAPPING_TERM;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  uint8_t mouse_button = mouse_hold_button(keycode);
  if (mouse_button && record->tap.count == 0) {
    set_mouse_button(mouse_button, record->event.pressed);
    return false;  // Held: skip the LT layer action
  }

  if (layer_state_is(_MIDI) && midi_exit_chord_complete(keycode, record->event.pressed)) {
    layer_off(_MIDI);
    return false;  // Swallow the chord's last note
  }

  // Handle TapToggle layer lock state and sounds (LED follows in housekeeping_task_user)
  if (keycode == XFN) {
    if (record->event.pressed) {
      fn_keys_held++;
      if (fn_keys_held >= 2) {
        layer_on(_ADJUST);
      }
    } else {
      if (fn_keys_held > 0) fn_keys_held--;
      layer_off(_ADJUST);
    }

    if (record->event.pressed && record->tap.count == TAPPING_TOGGLE) {
      fn_locked = !fn_locked;

      #ifdef AUDIO_ENABLE
      if (fn_locked) {
        PLAY_SONG(tone_fn_locked);
      } else {
        PLAY_SONG(tone_fn_unlocked);
      }
      #endif
    }
  }

  switch (keycode) {
        case QWERTY:
          if (record->event.pressed) {
            #ifdef AUDIO_ENABLE
              PLAY_SONG(tone_qwerty);
            #endif
            persistent_default_layer_set(1UL<<_QWERTY);
          }
          return false;
          break;

        // Unicode symbols using Alt+Numpad codes
        case DEG_SYM:  // ° Degree symbol (Alt+0176)
          if (record->event.pressed) {
            register_code(KC_LALT);
            tap_code(KC_KP_0);
            tap_code(KC_KP_1);
            tap_code(KC_KP_7);
            tap_code(KC_KP_6);
            unregister_code(KC_LALT);
          }
          return false;

        case SUP_ONE:  // ¹ Superscript 1 (Alt+0185)
          if (record->event.pressed) {
            register_code(KC_LALT);
            tap_code(KC_KP_0);
            tap_code(KC_KP_1);
            tap_code(KC_KP_8);
            tap_code(KC_KP_5);
            unregister_code(KC_LALT);
          }
          return false;

        case SUP_TWO:  // ² Superscript 2 (Alt+0178)
          if (record->event.pressed) {
            register_code(KC_LALT);
            tap_code(KC_KP_0);
            tap_code(KC_KP_1);
            tap_code(KC_KP_7);
            tap_code(KC_KP_8);
            unregister_code(KC_LALT);
          }
          return false;

        case SUP_THR:  // ³ Superscript 3 (Alt+0179)
          if (record->event.pressed) {
            register_code(KC_LALT);
            tap_code(KC_KP_0);
            tap_code(KC_KP_1);
            tap_code(KC_KP_7);
            tap_code(KC_KP_9);
            unregister_code(KC_LALT);
          }
          return false;

        case ORD_MAS:  // º Masculine ordinal (Alt+0186)
          if (record->event.pressed) {
            register_code(KC_LALT);
            tap_code(KC_KP_0);
            tap_code(KC_KP_1);
            tap_code(KC_KP_8);
            tap_code(KC_KP_6);
            unregister_code(KC_LALT);
          }
          return false;

        case ORD_FEM:  // ª Feminine ordinal (Alt+0170)
          if (record->event.pressed) {
            register_code(KC_LALT);
            tap_code(KC_KP_0);
            tap_code(KC_KP_1);
            tap_code(KC_KP_7);
            tap_code(KC_KP_0);
            unregister_code(KC_LALT);
          }
          return false;
      }
    return true;
};

void matrix_init_user(void) {
    #ifdef AUDIO_ENABLE
        startup_user();
    #endif
}

#ifdef AUDIO_ENABLE

void startup_user(void) {
    _delay_ms(500); // Wait for audio system to initialize
    PLAY_SONG(tone_startup);
}

bool shutdown_user(bool jump_to_bootloader) {
    PLAY_SONG(tone_goodbye);
    _delay_ms(150);
    stop_all_notes();
    return true;
}

void music_on_user(void)
{
    music_scale_user();
}

void music_scale_user(void)
{
    PLAY_SONG(music_scale);
}

#endif


// Play enter/exit tones when the MIDI layer turns on or off.
// layer_state still holds the previous state while this runs.
layer_state_t layer_state_set_user(layer_state_t state) {
#ifdef AUDIO_ENABLE
    bool midi_now = layer_state_cmp(state, _MIDI);
    if (midi_now != layer_state_is(_MIDI)) {
        if (midi_now) {
            PLAY_SONG(tone_midi_on);
        } else {
            PLAY_SONG(tone_midi_off);
        }
    }
#endif
    return state;
}

void keyboard_post_init_user(void) {
    gpio_set_pin_output(B0);
    gpio_set_pin_output(D5);
    gpio_write_pin(B0, LED_OFF);
    gpio_write_pin(D5, LED_OFF);
}

// Single owner of both status LEDs, recomputed every loop:
// MIDI layer -> both blink; otherwise RX = FN locked, TX = Num Lock OFF warning
void housekeeping_task_user(void) {
    if (layer_state_is(_MIDI)) {
        bool blink = timer_read() & MIDI_BLINK_TIMER_BIT;
        gpio_write_pin(B0, blink ? LED_ON : LED_OFF);
        gpio_write_pin(D5, blink ? LED_ON : LED_OFF);
        return;
    }
    gpio_write_pin(B0, fn_locked ? LED_ON : LED_OFF);
    gpio_write_pin(D5, host_keyboard_led_state().num_lock ? LED_OFF : LED_ON);
}
