# Keyball39 universal keymap

This single keymap is intended for both the Windows PC and the Mac. Modifier holds use the standard roles: `KC_LGUI` is the Windows key on Windows and Command on macOS; `KC_LALT` is Alt on Windows and Option on macOS. The same firmware image should be written to both Pro Micros.

QMK host OS detection is not enabled because these standard modifier roles do not need different keycodes. If OS-specific shortcut macros are added later, host detection can be added for those actions.

Layer 0 uses Mod-Tap for letter keys that act as modifiers when held, and Tap Dance for keys with single-tap, double-tap, and hold behaviors. On a 101-key US layout, shifted symbols are sent using the corresponding QMK keycodes. Tap Dance waits for the tap window to distinguish a single tap from a double tap; hold actions are released when the key is released.

Layer 1 is the Auto Mouse target. It provides left click (`KC_MS_BTN1`), middle click (`KC_MS_BTN3`), right click (`KC_MS_BTN2`), back (`KC_MS_BTN4`), and forward (`KC_MS_BTN5`). Layer 2 is the manual scroll layer: hold the double-quote key to enable it, then moving the trackball scrolls instead of moving the pointer. Layer 3 provides arrow keys on W/A/S/D and H/J/K/L. Layer 4 is the numeric/keypad layer, activated by holding Space. Holding Enter activates Layer 3. Hold Delete to repeat Delete. Auto Mouse is enabled after Keyball's EEPROM settings load so its saved disabled state cannot prevent automatic layer activation.

Build from the QMK 0.22.14 checkout after linking the Keyball keyboard folder:

```sh
make SKIP_GIT=yes keyball/keyball39:universal
```

This is a compile target only. Flashing either Pro Micro requires a separate user-approved step.

## Keyboard Layout Studio

KLS JSON export conventions are documented in [KLS_JSON_RULES.md](KLS_JSON_RULES.md). Generate a separate visual JSON for every layer after keymap changes.

## Visualizing the keymap

VIA is disabled for this keymap. Use the tracked per-layer Keyboard Layout Studio JSON files in [`kls/`](kls/) to view or print the layout. Deliverable copies are also kept in the task's `outputs/kls` directory. Treat `keymap.c` as the source of truth; key changes require rebuilding and flashing the firmware.
