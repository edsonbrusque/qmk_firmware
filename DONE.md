# Done

Engineering record of shipped bortho512 work, newest first. Earlier history is in `git log`.

## 2026-12-07 13:26 UTC — MIDI layer and single-owner status LEDs

Added a `_MIDI` layer (layer 3) toggled by `TG(_MIDI)` on the ADJUST layer, with every key a chromatic note `MI_C`…`MI_B4`. QMK's default advanced-MIDI octave makes `MI_C` note 48, so the grid runs C3–B7 (C4 = 60 convention). `MIDI_ADVANCED` is required: in this tree the `MI_*` note keycodes are handled only by `process_midi()` under that define, and `MIDI_BASIC` only feeds music mode. MIDI support as a whole costs about 3.9 KB of flash and 340 B of RAM (measured by building with and without `MIDI_ENABLE`); `MIDI_ADVANCED` is about 1.2 KB of that, which could be recovered by sending notes from `process_record_user` directly if the OLED work needs it.

The exit chord (bottom-row E7+G7+B7, keycodes `MI_E4`/`MI_G4`/`MI_B4`) is hand-rolled in `midi_exit_chord_complete()` as a three-bit mask rather than using QMK Combos: a test build with one combo measured about +2 KB, two thirds of the free flash, and combos would hold back note-on for up to `COMBO_TERM`. The chord's last key is swallowed so it never sounds; the other two still get note-off because QMK's source-layer cache resolves their releases to the MIDI keycodes after the layer is gone.

The two status LEDs (active-low, B0 and D5) were written from the FN-lock handler in `process_record_user`, from `keyboard_post_init_user` and from `led_update_user`; adding a MIDI blink would have needed a guard in each event-driven writer. Instead `housekeeping_task_user` is now the only writer after init and recomputes both from `fn_locked`, the host Num Lock state and the MIDI layer every loop, so `led_update_user` and the FN-lock pin write are gone. Side effect: before the host's first LED report the Num Lock state reads as off, so the TX warning LED is lit from power-up. The blink tests `timer_read() & 0x100` (256 ms half-period) rather than using a modulo, which keeps a 16-bit division out of the scan loop and has no phase jump when the timer wraps at 65536. MIDI enter/exit tones detect the transition in `layer_state_set_user` by comparing the new state with `layer_state`, which `layer_state_set()` assigns only after the callback returns, so no mirror variable is kept. Pin access moved to `gpio_*` from the deprecated `writePin`/`setPinOutput` shims.

Flashed and tested on the board 2026-12-07: the MIDI layer, exit chord and LEDs work as described (tested by the builder).

`config.h` raises `DEBOUNCE` from 5 to 15 and comments out `MATRIX_HAS_GHOST` because the board has per-key diodes (confirmed by the builder). The debounce increase was not measured, and whether 15 ms is still needed once ghost detection is off is untested (see TODO.md).
