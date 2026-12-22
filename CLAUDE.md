# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## QMK Firmware Overview

QMK is a keyboard firmware based on the tmk_keyboard firmware with useful features for Atmel AVR and ARM controllers. It powers custom mechanical keyboards with a focus on customization and programmability.

## Common Development Commands

### Building Firmware
- `qmk compile -kb <keyboard> -km <keymap>` - Compile firmware for specific keyboard/keymap
- `qmk compile` - Compile using configured defaults (set with `qmk config`)
- `make <keyboard>:<keymap>` - Alternative make-based build command

### Flashing Firmware
- `qmk flash -kb <keyboard> -km <keymap>` - Compile and flash in one step
- `qmk flash` - Flash using configured defaults

### Testing
- `make test:all` - Run all unit tests
- `make test:<substring>` - Run tests matching substring
- `make test:<feature>:<test>` - Run specific test for a feature

### Creating New Keyboards/Keymaps
- `qmk new-keyboard` - Create a new keyboard
- `qmk new-keymap -kb <keyboard>` - Create a new keymap for a keyboard

### Utilities
- `qmk doctor` - Check your environment setup
- `qmk clean` - Clean build artifacts
- `qmk config` - Configure default keyboard/keymap
- `qmk list-keyboards` - List all available keyboards
- `qmk info -kb <keyboard>` - Show keyboard information

## High-Level Architecture

### Core Structure
- `/quantum/` - Core QMK functionality and features
  - `quantum.c/h` - Main quantum layer handling keycodes and features
  - `keyboard.c/h` - Core keyboard task loop and matrix scanning
  - `keymap_common.c/h` - Keymap processing and layer handling
  - `/process_keycode/` - Individual feature processors (tap dance, combos, etc.)

- `/keyboards/` - Keyboard-specific code
  - Each keyboard has its structure: `/<manufacturer>/<model>/`
  - Contains `info.json` (metadata), `rules.mk` (build config), keymaps

- `/drivers/` - Hardware drivers (LED, OLED, sensors, etc.)

- `/platforms/` - Platform-specific code (AVR, ARM/ChibiOS, etc.)

- `/tmk_core/` - Original TMK core functionality

### Key Concepts
1. **Matrix Scanning**: Core loop detecting key presses by scanning rows/columns
2. **Keymaps & Layers**: Multiple keyboard layouts switchable at runtime
3. **Process Record Chain**: Extensible keycode processing pipeline
4. **Layout Macros**: C macros mapping physical layout to matrix positions

### Processing Flow
1. Main loop in `quantum/main.c` calls `keyboard_task()`
2. Matrix scanning detects key state changes
3. State changes trigger `process_record()` chain
4. Each feature processor can intercept/modify keycodes
5. Final keycode sent to host via USB

### Important Files for New Keyboards
- `keyboards/<keyboard>/info.json` - Keyboard metadata and matrix definition
- `keyboards/<keyboard>/rules.mk` - Build configuration and feature flags
- `keyboards/<keyboard>/config.h` - Hardware configuration
- `keyboards/<keyboard>/<keyboard>.c/h` - Keyboard-specific code
- `keyboards/<keyboard>/keymaps/<name>/keymap.c` - Keymap definitions

### Feature Flags (in rules.mk)
Common feature toggles:
- `BOOTMAGIC_ENABLE` - Reset keyboard to bootloader
- `MOUSEKEY_ENABLE` - Mouse keys support
- `EXTRAKEY_ENABLE` - Media keys
- `CONSOLE_ENABLE` - Debug console
- `COMMAND_ENABLE` - Command feature
- `NKRO_ENABLE` - N-Key Rollover
- `RGB_MATRIX_ENABLE` - RGB matrix lighting
- `AUDIO_ENABLE` - Audio/music features
- `OLED_ENABLE` - OLED display support
- `UNICODE_ENABLE` - Unicode character support

## Custom Keyboards in this Repository

### brusque/bortho512
A 5x12 ortholinear keyboard (60 keys) using Arduino Pro Micro (ATmega32U4).

Project docs (root): [CHANGELOG.md](CHANGELOG.md), [TODO.md](TODO.md), [DONE.md](DONE.md); README is the keyboard's own [readme.md](keyboards/brusque/bortho512/readme.md) — the root `readme.md` is upstream QMK's.

**Hardware Details:**
- Matrix: 5 rows × 12 columns = 17 pins used
- Pin constraints: Pro Micro has ~18 exposed GPIO pins
- Available for expansion: 1 pin (currently used by beeper)

**Key Features:**
- TapToggle layers with audio feedback for lock/unlock
- Audio feedback on pin B5 (speaker/buzzer)
- Status via RX/TX LEDs (B0/D5): FN lock, Num Lock, MIDI mode - planned for OLED upgrade
- Unicode symbols on Windows via Alt+Numpad macros (`UNICODE_ENABLE` is off)

**Recent Updates (2024):**
- Migrated from deprecated QMK features to modern standards
- Fixed config.h (removed config_common.h)
- Moved USB descriptors and matrix config to info.json
- Fixed keycode compatibility issues (KC_SFTENT → RSFT_T, KC_NLCK → KC_NUM)
- Added layer lock/unlock audio feedback for TapToggle
- Implemented Unicode symbols via Alt+Numpad macros (Windows-compatible, no WinCompose needed)
- Added media controls (Volume Up/Down/Mute, Print Screen) to Adjust layer

**Layer Design:**
- Base-layer 1/2/3 are mouse buttons (left/middle/right) when held; tune with `MOUSE_HOLD_TERM`. `set_mouse_button()` sends its own mouse report, so don't enable `MOUSEKEY_ENABLE` beside it: Mouse Keys keeps a separate button state and the two would overwrite each other
- Single FN layer (F-keys left, numpad right, nav keys bottom-right)
- Both thumb keys are TT(_FN) — either hand can hold or tap-toggle lock
- F1-F16 on left side (F1-F4, F5-F8, F9-F12, F13-F16 in rows)
- Numpad on right side with standard operator layout (/ * - + top to bottom)
- Navigation keys (Home/PgDn/PgUp/End) on bottom-right
- ADJUST layer activated by holding both FN keys simultaneously
- ADJUST contains: Unicode symbols, QK_BOOT, media controls (volume + playback), PrtScr, Caps Lock, Scroll Lock, MIDI toggle (bottom-right)
- MIDI layer: all 60 keys are chromatic notes, C3 top-left to B7 bottom-right (`MIDI_ADVANCED` is required — the `MI_*` note keycodes do nothing without it). Exit by holding bottom-row E7+G7+B7 (keycodes `MI_E4`/`MI_G4`/`MI_B4` — QMK's keycode octave numbers are not note names; both thumb-key positions + bottom-right); the chord is hand-rolled in `midi_exit_chord_complete()` because QMK Combos measured ~2 KB and would delay notes

**Audio Features:**
- Startup sound on power-on
- FN layer lock/unlock sounds for TapToggle
- MIDI layer enter/exit arpeggios

**LED Features:**
- RX LED (B0): Shows FN layer lock status (on when locked via TapToggle)
- TX LED (D5): Shows Num Lock status (on when Num Lock is OFF - warning indicator)
- Both blink (~2 Hz) while the MIDI layer is on
- LEDs are active-low; `housekeeping_task_user` is their only writer, recomputing both from state every loop — don't write the pins anywhere else

**Debugging from WSL:**
- `qmk flash` / `qmk console` can't reach the board (WSL has no USB). Flash with QMK Toolbox's `%LOCALAPPDATA%\QMK\Toolbox\avrdude.exe` via interop: Caterina bootloader, `-p atmega32u4 -c avr109 -P COMx`, the COM port appears only for ~8 s after reset. For console output, build with `CONSOLE_ENABLE = yes` and read the HID console (usage page 0xFF31) from Windows Python with `hidapi`
- Numpad typing nothing while Num Lock is on, yet navigating with it off, is Windows Mouse Keys, not the firmware

**Future Plans:**
- **OLED Display**: Replace RX/TX LEDs (B0/D5) with I2C OLED for layer status, WPM, and lock states. I2C needs D0/D1, now a column and a row, so those two must be rewired to B0/D5
- **6x12 Expansion**: Use the beeper pin for a 6th row, giving up audio (72 keys total, 6 rows + 12 columns = 18 pins)
- **Potential Features**: RGB underglow, rotary encoder support
- **Custom PCB**: Future consideration with integrated ATmega32U4 to eliminate pin limitations

**Current Status:**
- Firmware at 90% capacity (26086/28672, 2586 bytes free, measured 2026-12-22); MIDI support costs ~3.9 KB of that. `-e LTO_ENABLE=yes` frees more if needed

**Build Command:**
```bash
qmk compile -kb brusque/bortho512 -km default
qmk flash -kb brusque/bortho512 -km default
```

## Migration Notes for Old QMK Configs

When updating keyboards from 2022 or earlier:
1. Remove `#include "config_common.h"` - no longer exists
2. Move USB descriptors (VID, PID, etc.) to info.json
3. Move matrix pins and diode direction to info.json
4. Update deprecated keycodes (check quantum_keycodes.h)
5. Fix function signatures (e.g., shutdown_user now returns bool)
6. Remove UNUSED_PINS definition (deprecated)