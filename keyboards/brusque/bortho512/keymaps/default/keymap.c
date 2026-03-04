#include QMK_KEYBOARD_H

#define _QWERTY 0
#define _FN 1
#define _ADJUST 2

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

// Forward declare startup_user for AUDIO_ENABLE
#ifdef AUDIO_ENABLE
void startup_user(void);
#endif


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

// Qwerty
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
       XESC,    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0, KC_MINS,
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
// |      |      |      |      |      |      |      |      |  Mute| VolDn| VolUp|      |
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
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______, XXXXXXX, XXXXXXX, _______, KC_MUTE, KC_VOLD, KC_VOLU, XXXXXXX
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

// Keep these for potential use
float tone_qwerty[][2] = SONG(QWERTY_SOUND);
float music_scale[][2] = SONG(MUSIC_SCALE_SOUND);
#endif

void persistent_default_layer_set(uint16_t default_layer) {
  eeconfig_update_default_layer(default_layer);
  default_layer_set(default_layer);
}

// Global variable to track FN lock state for LED
static bool fn_locked = false;
// Track how many FN keys are held for ADJUST activation
static uint8_t fn_keys_held = 0;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  // Handle TapToggle layer lock sounds and LED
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

      // Update RX LED to show lock status
      writePin(B0, !fn_locked);  // LED on when locked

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


// Use RX LED for FN lock status, TX LED for Num Lock status
layer_state_t layer_state_set_user(layer_state_t state) {
    return state;
}

// Initialize LED pins
void keyboard_post_init_user(void) {
    // Set LED pins as output
    setPinOutput(B0);
    setPinOutput(D5);
    // Turn LEDs off initially (high = off for these LEDs)
    writePin(B0, true);
    writePin(D5, true);
}

// Handle Num Lock LED status (reverse logic)
bool led_update_user(led_t led_state) {
    // Use TX LED (D5) to show Num Lock status (LED on when Num Lock is OFF)
    writePin(D5, led_state.num_lock);  // LED on when Num Lock is off

    return true;
}
