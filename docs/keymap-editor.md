# Keymap editing workflow — findings (2026-11-30)

- nickcoutsos keymap-editor is discontinuing its GitHub integration (wiki
  "Discontinuing-GitHub-Integration", Oct 29 2026; server "maybe" off at year end).
  The static app stays, with Clipboard and FileSystem modes (Chromium browsers).
- It has round-tripped this keymap safely: 134 keymap-editor[bot] commits since
  2024-08; never touched HML/HMR flavor/timing/hold-trigger-key-positions.
- Plan: FileSystem mode on the local clone's `config/eyelash_corne.keymap`, then
  commit/push (small script). Existing Actions build + keymap-drawer keep working.

## Alternatives
- zmkeditor.app (ooepi/zmk-editor): new solo project (2026-09), no license, GitHub
  App with contents/workflows write + administration write, regenerates west.yml /
  build.yaml / build.yml (could drop the studio/settings_reset builds and draw.yml),
  depends on GitHub Actions. Only test on a throwaway branch.
- ZMK Studio: can assign existing behaviors (incl. `&HML LEFT_GUI A`) live over USB
  (BLE Studio is Linux-only). Cannot edit hold-tap timing/trigger positions, combos,
  tap-dance/mod-morph/macro settings, encoders, mouse settings, or add behaviors/layers.
  After use, keyboard drifts from git until "Restore Stock Settings" (no export).
- Local builds (Docker/west): removes the Actions dependency; several-GB setup.

## Open
- GitHub disabled Actions on the account (2026-11-30). Repo is public (free minutes);
  reason not yet known — check Settings → Billing and licensing.
