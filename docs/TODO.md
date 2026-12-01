# TODO — Corne projects

Branch `notes` holds these docs only. Each project gets its own branch and its own
findings file. One project at a time; nothing flashes without an approved test plan.

Current keyboard firmware (2026-11-30 evening): **branch `feat/mouse-host-main`**
(ZMK main@08a86e6 / Zephyr 4.1 via fork allenbina/zmk-firmware @4b63635, mouse host,
Pebble paired). Build #76. Both halves were settings_reset before this flash.
Recovery: settings_reset on BOTH halves, then the build you want on both, re-pair
computers. See `docs/recovery.md`.

Keymap (main 4575dc6 and mouse branch): default 4-way switch = BT (up 1, left 4,
center CLR, right 2, down 3); arrows layer (hold mid-left thumb) switch = LEDs;
layer 6 (hold left inner thumb) switch = mouse (up on, down off, center unpair,
right pair). Reload keymap-editor before editing (it overwrote changes twice).

## 1. Wireless flashing — `docs/wireless-flashing.md` (ON HOLD)
- [x] Left bootloader: Adafruit UF2 0.6.0, nRF52840-nicenano, S140 6.1.1
- [x] Tab+G combo → BLE update mode (v0.3.0 main only), left half
- [x] Wireless update of the left half from Windows GUI — worked (≈5 min/update)
- [ ] On ZMK main the 0xA8 reset needs a module (zmk-feature-ota-dfu / blueboot)
- [ ] High MTU speed test; CI step for the DFU zip (flasher now converts .uf2 itself)

## 2. Keymap editing workflow — `docs/keymap-editor.md`
- [ ] Switch keymap-editor to FileSystem mode on the local clone + push script

## 3. ZMK upgrade v0.3.0 → main — `docs/zmk-upgrade.md`
- [x] Built and tested; now running via the mouse branch
- [ ] Merge plan: main is still v0.3.0 (keymap-editor commits land there)

## 4. Mouse host — `docs/mouse-host.md`
- [x] Pebble M350 works through the keyboard on ZMK main (2026-11-30): legacy pairing,
      bond, HID discovery, layout rid=2 len=8B X/Y 12-bit, 3 subscriptions
- [x] v0.3.0 attempt (branch feat/mouse-host-v030) failed: characteristic discovery
      request never sent on Zephyr 3.5 (no ATT timeout); not root-caused; abandoned
- [ ] Re-pair computers; test mouse follows profile switches
- [ ] Flash normal (non-LOGGING) left build for daily use
- [ ] Decide how this reaches main (main is v0.3.0)

## 5. Later
- [ ] RGB effects: gudzpoz/zmk-rgb-matrix (MIT, ZMK main/Zephyr 4.1 only, new, 2★).
      Code reviewed 2026-11-30: solid (low-prio own workqueue, static scenes sleep,
      debounced settings, idle/sleep handling, tests pass). BLOCKER: never touches
      ext_power — "off" writes black but LEDs stay powered (~0.3–1 mA/LED est.,
      21 LEDs/half → ~6–20 mA/half). Needs &ext_power EP_TOG key or a small patch
      to toggle ext power. Check whether CONFIG_ZMK_RGB_UNDERGLOW must be off.
      21 WS2812 per half (chain-length 21). Own branch, both halves flashed.
- [ ] OLED mouse status icon
- [ ] Reconnect backoff in the mouse module (~15 lines)
- [ ] Latency measurement (direct vs through keyboard)
