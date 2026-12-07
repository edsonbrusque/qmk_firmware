# TODO

Pending work for the brusque/bortho512 firmware. Longer-range ideas live under "Future Plans" in [CLAUDE.md](CLAUDE.md).

## Tuning
- Retest with `DEBOUNCE 5` now that ghost detection is off. If no key chatters, go back to 5 ms; if chatter is board-wide, switch to `DEBOUNCE_TYPE = sym_eager_pk` instead of a longer delay; if one key chatters, fix that switch or joint.
