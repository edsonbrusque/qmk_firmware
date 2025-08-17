#include QMK_KEYBOARD_H

// Each layer gets a name for readability, which is then used in the keymap matrix below.
// The underscores don't mean anything - you can have a layer called STUFF or any other name.
// Layer names don't all need to be of the same length, obviously, and you can also skip them
// entirely and just use numbers.
#define _QWERTY 0
#define _LOWER 1
#define _RAISE 2
#define _ADJUST 3

enum custom_keycodes {
  QWERTY = SAFE_RANGE,
  LOWER,
  RAISE,
  ADJUST,
  // Unicode symbols via Alt+Numpad
  DEG_SYM,  // ° Degree symbol
  SUP_ONE,  // ¹ Superscript 1
  SUP_TWO,  // ² Superscript 2  
  SUP_THR,  // ³ Superscript 3
  ORD_MAS,  // º Masculine ordinal
  ORD_FEM   // ª Feminine ordinal
};

#define XLOWER TT(_LOWER)
#define XRAISE TT(_RAISE)
#define ALT_F4 LALT(KC_F4)
#define XTAB LT(_RAISE, KC_TAB)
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
// | Ctrl |  GUI |  Alt |   \  | LOWER| Bksp | Space| RAISE| Left | Down |  Up  | Right|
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
    KC_LCTL, KC_LGUI, KC_LALT, KC_BSLS,  XLOWER, KC_BSPC,  KC_SPC,   RAISE, KC_LEFT, KC_DOWN,   KC_UP, KC_RGHT
//`--------+--------+--------+--------+--------+-----------------+--------+--------+--------+--------+--------'
),

// Lower
// ,-----------------------------------------------------------------------------------.
// |  Esc |  F1  |  F2  |  F3  |  F4  |   [  |   ]  |   7  |   8  |   9  |   *  |   (  |
// |------+------+------+------+------+------+------+------+------+------+------+------|
// |  Tab |  F5  |  F6  |  F7  |  F8  |   {  |   }  |   4  |   5  |   6  |   -  |   )  |
// |------+------+------+------+------+-------------+------+------+------+------+------|
// | Close|  F9  |  F10 |  F11 |  F12 |      |      |   1  |   2  |   3  |   +  | Enter|
// |------+------+------+------+------+------|------+------+------+------+------+------|
// | Shift|   °  |   ¹  |   ²  |   ³  |   º  |   ª  |   0  |   ,  |   .  |   /  |   =  |
// |------+------+------+------+------+------+------+------+------+------+------+------|
// | RCtrl| RGUI | RAlt | Nlock| LOWER|  Del |  Ins | RAISE| Left | Down |  Up  | Right|
// `-----------------------------------------------------------------------------------'
// 
// Unicode symbols - using Alt+Numpad method
// These will be handled as macros in process_record_user


[_LOWER] = LAYOUT(
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
     KC_ESC,   KC_F1,   KC_F2,   KC_F3,   KC_F4, KC_LBRC, KC_RBRC,   KC_P7,   KC_P8,   KC_P9, KC_PAST, KC_BSPC,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
     KC_TAB,   KC_F5,   KC_F6,   KC_F7,   KC_F8, KC_LCBR, KC_RCBR,   KC_P4,   KC_P5,   KC_P6, KC_PMNS,  KC_EQL,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
     ALT_F4,   KC_F9,  KC_F10,  KC_F11,  KC_F12, XXXXXXX, XXXXXXX,   KC_P1,   KC_P2,   KC_P3, KC_PPLS, XXXXXXX,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    KC_LSFT, DEG_SYM, SUP_ONE, SUP_TWO, SUP_THR, ORD_FEM, ORD_MAS,   KC_P0, KC_COMM,  KC_DOT, KC_PSLS, KC_PENT,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    KC_RCTL, KC_RGUI, KC_RALT,  KC_NUM, _______,  KC_DEL,  KC_INS, _______, KC_LEFT, KC_DOWN,   KC_UP, KC_RGHT 
//`--------+--------+--------+--------+--------+-----------------+--------+--------+--------+--------+--------'
),


[_RAISE] = LAYOUT(
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
     KC_ESC,   KC_F1,   KC_F2,   KC_F3,   KC_F4, KC_LBRC, KC_RBRC,   KC_P7,   KC_P8,   KC_P9, KC_PAST, KC_BSPC,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
     KC_TAB,   KC_F5,   KC_F6,   KC_F7,   KC_F8, KC_LCBR, KC_RCBR,   KC_P4,   KC_P5,   KC_P6, KC_PMNS,  KC_EQL,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
     ALT_F4,   KC_F9,  KC_F10,  KC_F11,  KC_F12, XXXXXXX, XXXXXXX,   KC_P1,   KC_P2,   KC_P3, KC_PPLS, XXXXXXX,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    KC_LSFT, DEG_SYM, SUP_ONE, SUP_TWO, SUP_THR, ORD_FEM, ORD_MAS,   KC_P0, KC_COMM,  KC_DOT, KC_PSLS, KC_PENT,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    KC_RCTL, KC_RGUI, KC_RALT,  KC_NUM, _______,  KC_DEL,  KC_INS, _______, KC_HOME, KC_PGDN, KC_PGUP,  KC_END
//`--------+--------+--------+--------+--------+-----------------+--------+--------+--------+--------+--------'
),


// Adjust (Lower + Raise)
// ,-----------------------------------------------------------------------------------.
// |      |   ¹  |   ²  |   ³  |      |      |      |      |      |      |   °  | RESET|
// |------+------+------+------+------+------+------+------+------+------+------+------|
// |      |      |      |      |      |      |      |      |      |   º  |PrtScr|      |
// |------+------+------+------+------+-------------+------+------+------+------+------|
// |      |   ª  |      |      |      |      |      |      |      |      |      |      |
// |------+------+------+------+------+------|------+------+------+------+------+------|
// |      |      |      |      |      |      |      |      |      |      |      |      |
// |------+------+------+------+------+------+------+------+------+------+------+------|
// |      |      |      |      |      |      |      |      |  Mute| VolUp| VolDn|      |
// `-----------------------------------------------------------------------------------'

[_ADJUST] = LAYOUT(
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    XXXXXXX, SUP_ONE, SUP_TWO, SUP_THR, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, DEG_SYM, QK_BOOT,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, ORD_MAS, KC_PRINT_SCREEN, XXXXXXX,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    XXXXXXX, ORD_FEM, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
//,--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------+--------.
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,  ALT_F4, XXXXXXX, _______, KC_MUTE, KC_VOLD, KC_VOLU, XXXXXXX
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
float tone_lower_locked[][2] = {
  {NOTE_C5, 15},
  {NOTE_E5, 15},
  {NOTE_G5, 15},
  {NOTE_C6, 30}  // Higher ending note for "locked"
};

float tone_lower_unlocked[][2] = {
  {NOTE_C6, 15},
  {NOTE_G5, 15},
  {NOTE_E5, 15},
  {NOTE_C5, 30}  // Lower ending note for "unlocked"
};

// Keep adjust sound for when both are held
float tone_adjust[][2] = {
  {NOTE_C6, 10},
  {NOTE_E6, 10},
  {NOTE_G6, 10},
  {NOTE_C7, 20}
};

// Caps Lock sounds
float tone_caps_on[][2] = {
  {NOTE_D5, 10},
  {NOTE_E5, 10},
  {NOTE_F5, 10}
};

float tone_caps_off[][2] = {
  {NOTE_F5, 10},
  {NOTE_E5, 10},
  {NOTE_D5, 10}
};

// Keep these for potential use
float tone_qwerty[][2] = SONG(QWERTY_SOUND);
float music_scale[][2] = SONG(MUSIC_SCALE_SOUND);
#endif

void persistent_default_layer_set(uint16_t default_layer) {
  eeconfig_update_default_layer(default_layer);
  default_layer_set(default_layer);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  // Handle TapToggle layer lock sounds
  #ifdef AUDIO_ENABLE
  static bool lower_locked = false;
  
  // Check if LOWER layer got locked/unlocked via TapToggle
  if (keycode == XLOWER) {
    if (record->event.pressed && record->tap.count == TAPPING_TOGGLE) {
      // Layer is being locked/unlocked
      if (!lower_locked) {
        PLAY_SONG(tone_lower_locked);
        lower_locked = true;
      } else {
        PLAY_SONG(tone_lower_unlocked);
        lower_locked = false;
      }
    }
  }
  #endif
  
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
        case LOWER:
          if (record->event.pressed) {
            // No sound for manual LOWER press - only for TapToggle
            layer_on(_LOWER);
            update_tri_layer(_LOWER, _RAISE, _ADJUST);
          } else {
            layer_off(_LOWER);
            update_tri_layer(_LOWER, _RAISE, _ADJUST);
          }
          return false;
          break;
        case RAISE:
          if (record->event.pressed) {
            // No sound for manual RAISE press - only for TapToggle
            layer_on(_RAISE);
            update_tri_layer(_LOWER, _RAISE, _ADJUST);
          } else {
            layer_off(_RAISE);
            update_tri_layer(_LOWER, _RAISE, _ADJUST);
          }
          return false;
          break;
        case ADJUST:
          if (record->event.pressed) {
            register_code(KC_RSFT);
            #ifdef BACKLIGHT_ENABLE
              backlight_step();
            #endif
          } else {
            unregister_code(KC_RSFT);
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


// Use RX/TX LEDs for layer indication instead of lock states
// This avoids conflicts with USB communication
layer_state_t layer_state_set_user(layer_state_t state) {
    // Turn on LED for Lower layer
    writePin(B0, !(state & (1<<_LOWER)));
    // Turn on LED for Raise layer  
    writePin(D5, !(state & (1<<_RAISE)));
    
    // Only play sound for ADJUST layer (when both are held)
    #ifdef AUDIO_ENABLE
    static bool adjust_played = false;
    if ((state & (1<<_ADJUST)) && !adjust_played) {
        PLAY_SONG(tone_adjust);
        adjust_played = true;
    } else if (!(state & (1<<_ADJUST))) {
        adjust_played = false;
    }
    #endif
    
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

// Handle Caps Lock audio feedback
bool led_update_user(led_t led_state) {
    #ifdef AUDIO_ENABLE
    static bool caps_state = false;
    if (led_state.caps_lock != caps_state) {
        caps_state = led_state.caps_lock;
        // Add a small delay to ensure audio is ready
        _delay_ms(10);
        if (caps_state) {
            PLAY_SONG(tone_caps_on);
        } else {
            PLAY_SONG(tone_caps_off);
        }
    }
    #endif
    return true;
}

