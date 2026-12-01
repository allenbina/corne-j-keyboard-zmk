# ZMK upgrade v0.3.0 → main — findings

Branch `feat/zmk-main` (commit c5097ed). Built green, flashed, user confirmed working.

- ZMK main @08a86e6 (Zephyr 4.1); build workflow pinned to the same commit.
- eyelash_corne vendored as a shield on `nice_nano//zmk` from the vendor's
  a741725193/zmk-new_corne@904bf0d ("Dev1" board→shield change of 2026-06-05),
  minus includes/options that only exist in the vendor's cormoran ZMK fork.
  Pins identical to the old in-repo board.
- Removed old HWMv1 board dir (unsupported on Zephyr 4.x); removed
  `CONFIG_WS2812_STRIP` (gone in Zephyr 4.x).
- Settings/bond storage: same partition (0xEC000) and same `struct bt_keys` as v0.3.0
  (SC-only both), so switching between v0.3.0 and this branch should not wipe bonds.
- Why the repo was pinned to v0.3.0 (2026-06-18): the vendor's board→shield change
  plus ZMK main moving to Zephyr 4.x broke the build.
- Not merged to main. Keymap-editor commits land on main; rebase/merge before adopting.
