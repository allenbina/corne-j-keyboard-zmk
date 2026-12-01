# Mouse host (BT mouse follows the keyboard) — findings

Goal: pair a BT mouse to the left (central) half via tadakado/zmk-ble-mouse-host so
it follows the keyboard's active computer; runtime on/off; later OLED status.

Branch `feat/mouse-host-legacy` (local, not pushed) @ a177120: ZMK main + module
pinned 7ee4784 + `&mhost` on/off/pair/unpair (src/behavior_mouse_host_toggle.c,
default OFF at boot) + keys on arrows layer (hold middle-left thumb + 4-way switch:
up on, down off, center unpair, right pair) + USB logging build. Stock ZMK — does not
touch bonds.

## Confirmed
- Module builds on ZMK main after a global include of ZMK `app/include`
  (ZMK main scopes headers PRIVATE to `app`).
- On/off and keys work (USB log: `mouse host ON`, `PAIR: pairing trigger`). The 4-way
  switch is on the RIGHT half, so these keys need the split link encrypted.
- Keyboard finds and connects to the M720 (appearance 0x03C2, HID service 0x1812).
- **Pairing fails: M720 does LE Legacy only** (SMP rsp `auth_req 0x01`, no SC bit);
  ZMK forces `BT_SMP_SC_PAIR_ONLY` (`app/Kconfig` `select`), Zephyr returns
  AUTH_REQUIREMENTS. Not fixable from a module or .conf.
- **Pebble M350 (1st gen) is also LE Legacy**: Windows' stored LE key has non-zero
  EDIV/ERand (29822 / …); controls: Corne 0/0 (SC), M720 non-zero (legacy).
- **Pebble report layout passes the module's exact-length gate**: mouse report ID 2 =
  16 buttons + X12 + Y12 + wheel8 + pan8 = 7 bytes + ID = 8 = Windows
  InputReportByteLength 8. HID++ report (ID 17, 20 B) is ignored by length.
- Module author's devices (M650, MX Ergo) work on stock SC-only ZMK → they support SC
  (inference).

## Legacy path (if keeping M720/Pebble)
- Needs ZMK modified: `select BT_SMP_SC_PAIR_ONLY` made conditional, plus
  `CONFIG_BT_SMP_SC_PAIR_ONLY=n` (Zephyr default is y) on the LEFT half only, plus a
  hook in `ble.c auth_pairing_accept` rejecting non-SC pairing from computers.
  Fork exists: allenbina/zmk-firmware branch `mouse-host-legacy-pair` @4b63635.
- **Turning SC-only off erases all bonds on that half once** (see recovery.md).
  Plan: left = fork build, right = settings_reset + normal firmware, re-pair computers
  AFTER the mouse works. Left must then stay on legacy-enabled firmware.
- Maintenance: rebase one small commit when updating ZMK.

## Remaining unknowns
- Module's report-map parser on the real Pebble descriptor (log prints `layout:`).
- Latency (estimate +5–15 ms vs direct; mouse link 11.25–15 ms interval).
- Module has no reconnect backoff (retries immediately after each 3 s timeout).

## Process lessons (2026-11-30)
- Verify the compiled artifact for the effect you need (e.g. `legacy_pairing_rsp`
  string), not just that your edit is present.
- Check storage-format side effects of any Bluetooth security option before flashing.
- The nice!view "connected" icon is not proof the split link works.
