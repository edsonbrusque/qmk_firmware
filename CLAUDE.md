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

**Key Features:**
- TapToggle layers with audio feedback for lock/unlock
- Audio feedback on pin B5 (speaker/buzzer)
- Layer indication via RX/TX LEDs (B0/D5) - planned for OLED upgrade
- Unicode support for Windows

**Recent Updates (2024):**
- Migrated from deprecated QMK features to modern standards
- Fixed config.h (removed config_common.h)
- Moved USB descriptors and matrix config to info.json
- Fixed keycode compatibility issues (KC_SFTENT → RSFT_T, KC_NLCK → KC_NUM)
- Added layer lock/unlock audio feedback for TapToggle

**Known Issues/Plans:**
- RX/TX LEDs (B0/D5) will be replaced with I2C OLED display
- Future expansion to 6x12 layout using current audio pin (B5)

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