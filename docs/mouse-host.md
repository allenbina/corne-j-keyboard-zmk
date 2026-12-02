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

## Work-laptop pairing failure on the mouse build (2026-12-02)
Symptom: with the main/mouse firmware (fork 4b63635 + left.conf), the work laptop
connects, then Windows says "Try connecting your device again". Home laptop (victus)
paired fine. Both laptops worked the day before (2026-12-01).

Left-half USB log (logging build, 2 attempts, identical): laptop connects and sends
SMP pairing request with Secure Connections (auth_req 0x2D); keyboard accepts (rsp
auth_req 0x09); laptop sends its public key (SMP 0x0c); link dies 1-62 ms later:
`Disconnected ... reason 0x23`, `Security failed ... err 9`. Keyboard never rejects.
The "reject host pairing without SC" check in the fork did NOT fire. (Also logged,
probably harmless: `Advertising failed to start (err -120)`.)

Bisect results (same keyboard, same laptops):
- Old firmware (ZMK v0.3.0, e.g. build #60/#67): works on both laptops.
- Mouse build on ZMK main + fork + left.conf: FAILS on work laptop.
- Stock ZMK main@08a86e6, no fork, no mouse module, no left.conf (branch
  `test/zmk-main-no-mouse`, eeac4eb): works on both laptops. So newer ZMK / Zephyr 4.1
  itself is fine; one of OUR mouse-related changes breaks it.
- Branch `test/zmk-main-conn-counts` (87dcf0b): stock ZMK + only BT_MAX_CONN=7,
  BT_MAX_PAIRED=8, BT_ATT_TX_COUNT=8. Built, NOT tested.

Suspect (unconfirmed; owner says "almost 100%"): the fork's
`BT_SMP_SC_PAIR_ONLY=n`. It is a stack-wide switch (changes SMP pairing for every
connection, including computers), not per-device, even though it was meant only for the
mouse. Not yet shown by a test; confirming build = stock ZMK + fork + that option only,
no counts, no mouse module.
Consequence: the Pebble/M720 need legacy pairing, so any fix is a trade-off against
laptop pairing on the same half. Not decided.

Searches (no ZMK-specific report found): reason 0x23 = LL procedure collision;
Nordic forum cases with Windows laptops were fixed by a laptop Bluetooth driver update;
ZMK docs mention `CONFIG_ZMK_BLE_PASSKEY_ENTRY=y` and `CONFIG_BT_CTLR_PHY_2M=n` for
some Windows machines. v0.3.0 and the fork have the same PHY_2M default.
