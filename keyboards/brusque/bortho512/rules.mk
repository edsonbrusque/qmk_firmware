# Build Options
#   change yes to no to disable
#
BOOTMAGIC_ENABLE = yes      # Virtual DIP switch configuration
MOUSEKEY_ENABLE = no        # Mouse keys
MOUSE_ENABLE = yes          # USB mouse report only, for the hold-1/2/3 mouse buttons
EXTRAKEY_ENABLE = yes       # Audio control and System control (needed for volume keys)
CONSOLE_ENABLE = no         # Console for debug (disabled to save ~3-4KB)
COMMAND_ENABLE = no         # Commands for debug and configuration (disabled to save ~2KB)
# Do not enable SLEEP_LED_ENABLE. it uses the same timer as BACKLIGHT_ENABLE
SLEEP_LED_ENABLE = no       # Breathing sleep LED during USB suspend
# if this doesn't work, see here: https://github.com/tmk/tmk_keyboard/wiki/FAQ#nkro-doesnt-work
NKRO_ENABLE = no            # USB Nkey Rollover
BACKLIGHT_ENABLE = no       # Enable keyboard backlight functionality
MIDI_ENABLE = yes           # MIDI controls
UNICODE_ENABLE = no         # Unicode (disabled - using Alt+Numpad macros instead)
BLUETOOTH_ENABLE = no       # Enable Bluetooth with the Adafruit EZ-Key HID
AUDIO_ENABLE = yes          # Audio output on port B5 (layer feedback sounds)