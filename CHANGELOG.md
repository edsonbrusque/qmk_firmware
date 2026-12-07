# Changelog

All notable changes to the brusque/bortho512 firmware in this QMK fork are documented here. The format follows [Keep a Changelog](https://keepachangelog.com/). The firmware has no releases yet; history before this file is in `git log`.

## [Unreleased]

### Added
- Added a MIDI layer: toggle it from the ADJUST layer (both FN keys + bottom-right key); all 60 keys play chromatic notes from C3 (top-left) to B7 (bottom-right). Hold E7 + G7 + B7 (both thumb keys + bottom-right) to leave it.
- Added rising/falling tones when entering and leaving the MIDI layer.
- Added both status LEDs blinking (~2 Hz) while the MIDI layer is on.

### Changed
- Raised key debounce from 5 ms to 15 ms.
- Disabled ghost-key detection, so chords of three or more keys on the same rows/columns are no longer blocked.
- The Num Lock warning LED now lights from power-up until the computer reports its Num Lock state, instead of staying dark until then.
