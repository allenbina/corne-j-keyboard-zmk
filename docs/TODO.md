# TODO — Corne projects

Branch `notes` holds these docs only. Each project gets its own branch and its own
findings file. One project at a time; nothing flashes without an approved test plan.

Current keyboard firmware: **main build #60** (ZMK v0.3.0, commit 1a84805), both halves.
Recovery (if halves stop talking): settings_reset on BOTH halves, then #60 left/right,
re-pair computers. See `docs/recovery.md`.

## 1. Wireless flashing — `docs/wireless-flashing.md` (do first; makes the rest easier)
- [x] Left bootloader: Adafruit UF2 0.6.0, nRF52840-nicenano, S140 6.1.1
- [x] Tab+G combo → BLE update mode (main eab8d38, build #67), left half
- [x] Wireless update of the left half from Windows GUI — worked 2026-11-30
- [ ] CI step that also outputs the DFU `.zip` (today it's converted by hand)
- [ ] Confirm right half bootloader (INFO_UF2.TXT) next time it's on USB
- [ ] Optional: right-half update key (needs a non-combo key on the right half)

## 2. Keymap editing workflow — `docs/keymap-editor.md`
- [ ] Switch keymap-editor to FileSystem mode on the local clone + push script
- [ ] Find out why GitHub disabled Actions (Settings → Billing); decide on local builds only if needed

## 3. ZMK upgrade v0.3.0 → main — `docs/zmk-upgrade.md`
- [x] Built and tested (branch `feat/zmk-main`, user confirmed working)
- [ ] Decide when to adopt (moves bonds? no — storage format unchanged, see file)

## 4. Mouse host (BT mouse follows keyboard) — `docs/mouse-host.md`
- [x] Root cause: Logitech M720 and Pebble M350 use LE Legacy pairing; stock ZMK is SC-only
- [x] Pebble report layout passes the module's length check (Windows HID caps)
- [ ] Choose: fork ZMK for legacy (planned one-time re-pair) vs buy an SC mouse (M650 likely)
- [ ] Branch `feat/mouse-host-legacy` (local only, stock ZMK, no bond changes) is the starting point

## 5. Later
- [ ] OLED mouse status icon (after mouse host works)
- [ ] Reconnect backoff in the mouse module (~15 lines)
- [ ] Latency measurement (direct vs through keyboard)
