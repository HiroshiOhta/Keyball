# Keyball39 universal keymap guidance

When creating or changing `keymap.c`, also update the Keyboard Layout Studio JSON references, one file per layer, in this keymap directory's `kls/` folder and the task's `outputs/kls` directory. Follow [KLS_JSON_RULES.md](KLS_JSON_RULES.md), including the `BS` label for Backspace.

Follow the legend positions in `KLS_JSON_RULES.md`: tap top-left, Shift+tap top-right, double tap center, and hold bottom-right enclosed in square brackets. Use three-character modifier labels (`Sft`, `Ctl`, `Alt`, `GUI`), `Spc`, and `L1` etc.; label Backspace `BS` and transparent keys `▽`.
