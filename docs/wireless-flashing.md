# Wireless (BLE OTA) flashing — findings

Status: **WORKING for the left half** (2026-11-30). Bootloader 0.6.0 unchanged.

## How it's set up
- `main` commit eab8d38: `&ota` = `zmk,behavior-reset` `type = <0xA8>`; combo
  **Tab + G** (positions 13 18). Combos run on the central → left half only.
  Right half would need a non-combo key physically on the right (combo.c sets
  source LOCAL; reset is event-source local). Right half rarely needs updating
  (keymap changes only need the left).
- In update mode the left half advertises as `AdaDFU`, address = keyboard address + 1
  (`D0:97:17:27:B6:C0` vs normal `…B6:BF`), service 00001530-….
- Windows tool: `Downloads\corne-wireless-flash\` — "Open Flasher.cmd" runs
  recrof/nrf_dfu_py `dfu_gui.py` (source copy + own venv), patched to append its log
  to `logs\flasher-YYYY-MM-DD.log`. HOWTO.txt has the steps.
- Package: CI .uf2 → hex (UF2 blocks, family 0xADA52840, app 0x26000–0x7EDFF for
  build #67) → `adafruit-nrfutil dfu genpkg --dev-type 0x0052 --sd-req 0x00B6
  --application x.hex x-dfu.zip`. Currently done by hand; TODO: CI step.

## Gotchas seen
- Selecting the normal "Eyelash Corne" (…BF) makes the tool try a "buttonless jump"
  (characteristic 1531 not found) and fail — press Tab+G FIRST, then scan, then pick …C0.
- Picking a GitHub artifact zip fails ("Could not auto-detect firmware files") —
  needs the DFU package zip.

## Likely path (no bootloader change)
- nice!nano-class Adafruit nRF52 bootloader has BLE OTA DFU built in: GPREGRET
  `0xA8` (`DFU_MAGIC_OTA_RESET`) → bootloader advertises as a legacy Nordic DFU target
  (adafruit/Adafruit_nRF52_Bootloader `src/main.c` ~L106-110, L248). PRN must be ≤ 8.
- ZMK v0.3.0: a devicetree node `compatible = "zmk,behavior-reset"; type = <0xA8>;`
  reaches it with no code (`sys_arch_reboot` writes GPREGRET). Suggested by a ZMK
  maintainer: zmkfirmware/zmk#3226.
- ZMK main: magic value isn't settable from .conf; needs a small module
  (lionexile-cpu/zmk-feature-ota-dfu or te9no/zmk-feature-blueboot, both tiny/new).
- Split: reset behaviors are event-source local → a key on the right half reboots the
  right half; laptop connects to that half's bootloader directly. One half at a time.
- Bonds should survive: single-bank DFU stays below the 0xEC000 settings partition
  (inferred from addresses, untested).
- Windows push: recrof/nrf_dfu_py (Bleak) — untested with ZMK. Phone fallback:
  nRF Device Firmware Update app. ESPHome uses this exact mechanism for nice!nano.
- CI only builds .uf2; need `adafruit-nrfutil dfu genpkg --dev-type 0x0052
  --application zmk.hex out.zip` (SoftDevice requirement must match bootloader).

## Probably why Func+C `&bootloader` "didn't work"
UF2 mode (0x57) returns to the app if USB doesn't enumerate within 3 s
(bootloader `main.c` ~L338). On battery without a cable that looks like a reset.
Unconfirmed for this board.

## Bootloader check (INFO_UF2.TXT)
- LEFT half (2026-11-30): `UF2 Bootloader 0.6.0`, Model nice!nano,
  Board-ID `nRF52840-nicenano`, SoftDevice S140 6.1.1, Date Jun 19 2021.
  → Adafruit bootloader with OTA (0xA8) path; Board-ID matches official nice!nano
  update files. Old: 0.11.0 is current; pre-0.10 reportedly flaky over OTA
  (third-party claim, unverified).
- RIGHT half: not checked yet (assumed identical).

## Recovery
Interrupted transfer → bootloader stays in DFU, retry. No valid app → USB UF2 as
today. Bootloader itself is never touched on this path (SWD only needed if it were).

## Other methods considered
MCUboot/MCUmgr: needs SWD bootloader swap, not in ZMK — no. Web Bluetooth: DFU UUID
blocklisted in Chrome — no. Bootloader update to 0.11.0: possible later, medium risk.
