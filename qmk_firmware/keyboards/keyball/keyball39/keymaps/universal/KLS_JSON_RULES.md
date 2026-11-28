# Keyboard Layout Studio JSON rules

Apply these rules whenever `keymap.c` is created or changed. The QMK `keymap.c` is the source of truth; KLS JSON files are visual references and must not replace or modify firmware behavior.

## Files

- Generate one Keyboard Layout Studio JSON file per QMK layer.
- Keep the canonical generated files in this keymap directory's `kls/` subdirectory and copy them to the task's `outputs/kls` directory. Use `Keyball39-universal-layerN-kls.json` (for example, `layer0`).
- Each file contains one layer (`layerCount: 1`) and its `keycodes` map uses the local layer key `"0"`.
- Keep the Keyball39 physical geometry, matrix coordinates, IDs, and rotations consistent with the supplied Keyball39 KLS layout JSON. Include only physical keys present in that layout.
- Keep legends and keycodes synchronized with the current `keymap.c`, and validate that every JSON file parses and contains the expected keys.

## Legends

- Single tap: `topLeft`.
- Shift + single tap: `topRight`.
- Double tap: `center`.
- Hold: `bottomRight`, with the held action enclosed in square brackets (for example, `[Sft]` or `[L3]`).
- Abbreviate modifiers using three characters: Shift as `Sft`, Control as `Ctl`, Alt as `Alt`, and GUI as `GUI`. Backspace is the exception and is labeled `BS`. Abbreviate Space as `Spc` and Layer as `L` followed by its number (for example, Layer 1 is `L1`). Apply square brackets when these labels describe a hold action.

- Show the result of Shift + comma (`<`) at `topRight` of the comma key. Show the result of Shift + period (`>`) at `topRight` of the period key.
- Label Backspace as `BS` in all KLS legends.
- Use concise, readable labels for other keys (for example, `▽`, `Home`, `End`, `BTN1`, `F1`, and `KP +`).
- Represent transparent keys (`KC_TRNS`) as `▽`.

## Scope

KLS JSON documents the visual layout and QMK keycode expressions. Custom Tap Dance callbacks, Auto Mouse behavior, and trackball scroll behavior still live in firmware and should be described in metadata or accompanying documentation when useful. Do not imply KLS JSON alone implements those behaviors.
