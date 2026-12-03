## CURRENT STATE (2026-12-02): main is back on ZMK v0.3.0
Work-laptop pairing failed on every ZMK-main build (even stock main@08a86e6; USB log:
link dies ~1 ms after the laptop's SMP public key, reason 0x23). Reverted main to
ZMK v0.3.0 + the old eyelash_corne board + current keymap; confirmed working on the
work laptop. Shift keys D/K use balanced hold-taps (HMLS/HMRS) so ? = D+/ works.
The mouse host (Pebble) and the ZMK-main/Zephyr 4.1 work are NOT on main; they live in
tag `mouse-build-pre-zmk-main` and the rest of this file below describes that history.
Recovery notes in recovery.md still apply (same bond format).

# TODO — Corne projects

Everything lives on `main` (docs in `docs/`). Work on a feature branch, merge to main.
One project at a time; nothing flashes without an approved test plan.

Current firmware (2026-11-30): **main** (build #77+): ZMK main@08a86e6 / Zephyr 4.1 via
fork allenbina/zmk-firmware @4b63635 (legacy pairing for the mouse, left only), BLE mouse
host (Pebble paired). Archived dead end: tag `archive/mouse-host-v030`.
Recovery: settings_reset on BOTH halves, then main's left/right builds, re-pair
computers. See `docs/recovery.md`.

Keymap: layer 0 4-way switch = BT (up 1, left 4, center CLR, right 2, down 3); layer 3
(hold right thumb/Delete) = mouse keys IJKL + S/D/F clicks; layer 4 (hold mid-left
thumb) switch = LEDs; layer 6 (hold left inner thumb/Enter) switch = Pebble (up on,
down off, center unpair, right pair). Reload keymap-editor before editing.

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
- [x] main is on ZMK main since the mouse-host merge

## 4. Mouse host — `docs/mouse-host.md`
- [x] Pebble M350 works through the keyboard on ZMK main (2026-11-30): legacy pairing,
      bond, HID discovery, layout rid=2 len=8B X/Y 12-bit, 3 subscriptions
- [x] v0.3.0 attempt (branch feat/mouse-host-v030) failed: characteristic discovery
      request never sent on Zephyr 3.5 (no ATT timeout); not root-caused; abandoned
- [x] Re-pair computers; test mouse follows profile switches (works, 2026-11-30)
- [x] Flash normal (non-LOGGING) left build for daily use (confirmed via USB: no COM port)
- [x] Merged to main (2026-11-30)
- [ ] **Work-laptop pairing breaks on the mouse build** (2026-12-02): stock ZMK works,
      our changes break it; suspect BT_SMP_SC_PAIR_ONLY=n (untested). Details and bisect
      branches in docs/mouse-host.md. Keyboard currently on the stock test build (no mouse).

## 5. Later
- [ ] Output switch key (USB vs Bluetooth): the old `&out OUT_BLE` (layer 2, X; and
      `&out OUT_USB` on Z back in 2024) was overwritten by F2 in the 5af56d6 keymap-editor
      save, and the settings resets erased the saved "prefer BLE" choice � so when plugged
      into a computer by USB it now always types over USB. Add `&out OUT_TOG` (e.g. layer 4
      switch left, free) or OUT_BLE/OUT_USB, press once (choice persists until a reset).
      Workaround: unplug, or charge from a charger (not a computer).
- [ ] Layer 3 mouse speed (planned 2026-11-30, stock ZMK input-listener layer overrides):
      remove F keys from layer 3 (all on layer 2); 3 left thumb keys on layer 3 = &mo SNIPER
      (new empty layer; overrides on &mmv_input_listener AND mouse_host_listener scale to
      ~1/4 � note mmv base scaler is 2/1, an override replaces it unless process-next);
      U = slower / O = faster (left/right of I = up): toggles (&tog SLOW 1/2, &tog FAST 2x)
      vs hold � undecided; speeds adjustable. Stepwise DPI would need a module
      (cormoran/zmk-module-runtime-input-processor, unreviewed).
- [ ] RGB effects: gudzpoz/zmk-rgb-matrix (MIT, ZMK main/Zephyr 4.1 only, new, 2★).
      Code reviewed 2026-11-30: solid (low-prio own workqueue, static scenes sleep,
      debounced settings, idle/sleep handling, tests pass). BLOCKER: never touches
      ext_power — "off" writes black but LEDs stay powered (~0.3–1 mA/LED est.,
      21 LEDs/half → ~6–20 mA/half). Needs &ext_power EP_TOG key or a small patch
      to toggle ext power. Check whether CONFIG_ZMK_RGB_UNDERGLOW must be off.
      21 WS2812 per half (chain-length 21). Own branch, both halves flashed.
- [ ] Mouse status on the RIGHT nice!view (replace the static balloon art): large mouse
      icon/text for OFF / ON-not-connected / PAIRING / CONNECTED. State lives on the left
      (central): needs (a) a small patch/fork of zmk-ble-mouse-host to publish its state
      (no public getter/event today; &mhost only knows on/off) and (b) left->right sync,
      e.g. a custom behavior invoked on the peripheral via zmk_split_central_invoke_behavior
      (same mechanism zmk-rgb-matrix uses), re-sent on split reconnect. Custom peripheral
      status screen keeps battery/link. Memory LCD: redraw only on change, ~no battery cost.
      Both halves flashed. Est. 1-2 days, low risk (display only).
      Icon design chosen: see docs/mouse-status-icons.md (off = dotted outline, on/not
      connected = X inside, connected = hollow outline, pairing = outline with plus).
- [ ] (After the right-screen mouse status) Bongo Cat on the right screen, animating with
      typing speed. WPM is computed on the left; send it over the same left->right link
      (~1/s while typing). Frames: mctechnology17/zmk-nice-oled (505 stars, has a Bongo Cat
      WPM widget for the central screen; check ZMK main compatibility). Small extra battery
      while typing (redraws). Est. +1 day once the screen and link exist.
- [ ] Reconnect backoff in the mouse module (~15 lines)
- [ ] Latency measurement (direct vs through keyboard)
