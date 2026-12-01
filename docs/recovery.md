# Recovery — known-good state

Known-good firmware: main build **#60** (GitHub run 46503275653, commit 1a84805
"added plus and equal to mid left thumb"). Local copy: `Downloads\firmware(6)\`.

## Halves won't talk (right-side keys dead, icons still say "connected")
The nice!view "connected" icon reflects the raw radio link only (ZMK `peripheral.c`),
not encryption. Key events need an encrypted link (`split/bluetooth/service.c`
position characteristic is READ_ENCRYPT). If one half lost its bond and the other
kept it, the half with the bond refuses re-pairing (`peer reason 0x3`; Zephyr won't
overwrite an existing unauthenticated bond).

Fix: flash `settings_reset-eyelash_corne_left-zmk.uf2` to the half that still has the
bond (works on either half — it erases the whole settings partition at 0xEC000),
then that half's normal firmware. Both halves on, close together.

## Things that ERASE stored bonds (avoid unless planned)
- `settings_reset` (intended).
- Changing `CONFIG_BT_SMP_SC_PAIR_ONLY` on a half: changes `struct bt_keys` size
  (Zephyr `keys.h` `periph_ltk`), every stored bond on that half is deleted at boot
  (`keys.c` "Invalid key length" → `bt_keys_clear()` deletes from flash). Flipping it
  back does it again. Happened 2026-11-30.
- Flashing new firmware does NOT erase settings.

## Computers after a bond wipe
Computer still lists "Eyelash Corne" but its link is dead: remove it from the
computer's Bluetooth list, select the profile on the keyboard (clear it with the
center click if needed), pair again.
