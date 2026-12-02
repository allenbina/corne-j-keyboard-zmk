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

## Reset BOTH halves together (2026-12-02)
Resetting only the left half (settings_reset) leaves the right half holding the old
left-right bond: the right half then refuses to re-pair and its keys are dead. Fix:
settings_reset on the RIGHT half, then its normal firmware, both halves on and close.
No keymap shortcut can do this: the right half only forwards key positions to the left
(central), which runs the keymap, so nothing on the right works while disconnected.
Do settings_reset on both halves whenever one is reset, or whenever bond format changes.

## Reading the keyboard's Bluetooth log from the PC
Flash the logging build (`eyelash_corne_left_LOGGING.uf2`) to the left half and plug it
in. Windows shows an extra serial port (COM12 on victus); the normal build has no COM
port (also how to tell which build is running). Read it at 115200 with DTR on, then try
pairing from another device; plugging in USB does not stop Bluetooth pairing, it only
sends typing over USB. Flash the normal build back for daily use (logging costs battery).

## Old firmware (ZMK v0.3.0) in Downloads
Files named `nice_view-eyelash_corne_*-zmk.uf2` are v0.3.0 (firmware(6)=#60 oldest,
corne-main-67-ota/firmware(1)=#67 with Tab+G update, firmware(2)/(3) after the
keymap-editor save that dropped BT keys). `...nice_nano__zmk-zmk.uf2` is ZMK main.
