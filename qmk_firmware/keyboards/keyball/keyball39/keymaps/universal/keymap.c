#include QMK_KEYBOARD_H
#include "quantum.h"

enum layers {
    _BASE,
    _MOUSE,
    _SCROLL,
    _SYMBOL,
    _NUM,
};

typedef enum {
    TD_HOLD_NONE,
    TD_HOLD_MOD,
    TD_HOLD_LAYER,
    TD_HOLD_KEY,
} tap_dance_hold_kind_t;

typedef struct {
    uint16_t tap_keycode;
    uint16_t double_tap_keycode;
    tap_dance_hold_kind_t hold_kind;
    uint16_t hold_value;
    bool hold_active;
} tap_dance_config_t;

enum tap_dances {
    TD_D_UNDERSCORE,
    TD_F_F2,
    TD_ESC_TAB,
    TD_DOLLAR_HASH,
    TD_OPEN_CLOSE_BRACE,
    TD_DOUBLE_QUOTE_SINGLE_QUOTE,
    TD_DELETE_TILDE_SCROLL,
    TD_J_F4,
    TD_K_MINUS,
    TD_BSPC_AT,
    TD_G_END,
    TD_H_HOME,
};

static void custom_tap_dance_finished(tap_dance_state_t *state, void *user_data);
static void custom_tap_dance_reset(tap_dance_state_t *state, void *user_data);

#define CUSTOM_TAP_DANCE(config) \
    { .fn = {NULL, custom_tap_dance_finished, custom_tap_dance_reset}, .user_data = &(config) }

static tap_dance_config_t td_d_underscore = {KC_D, S(KC_MINS), TD_HOLD_MOD, MOD_LCTL, false};
static tap_dance_config_t td_f_f2         = {KC_F, KC_F2, TD_HOLD_MOD, MOD_LSFT, false};
static tap_dance_config_t td_esc_tab      = {KC_TAB, KC_ESC, TD_HOLD_NONE, 0, false};
static tap_dance_config_t td_dollar_hash  = {S(KC_4), S(KC_3), TD_HOLD_NONE, 0, false}; // tap $, double #
static tap_dance_config_t td_open_close_brace   = {S(KC_LBRC), S(KC_RBRC), TD_HOLD_NONE, 0, false}; // tap {, double }
static tap_dance_config_t td_double_quote_single_quote   = {S(KC_QUOT), KC_QUOT, TD_HOLD_LAYER, _SCROLL, false}; // tap double quote, double single quote, hold Layer 2
static tap_dance_config_t td_delete_tilde_scroll   = {KC_DEL, S(KC_GRV), TD_HOLD_KEY, KC_DEL, false}; // tap Delete, double ~, hold Delete
static tap_dance_config_t td_j_f4         = {KC_J, KC_F4, TD_HOLD_MOD, MOD_LSFT, false};
static tap_dance_config_t td_k_minus      = {KC_K, KC_MINS, TD_HOLD_MOD, MOD_LCTL, false};
static tap_dance_config_t td_bspc_at      = {KC_BSPC, S(KC_2), TD_HOLD_KEY, KC_BSPC, false};
static tap_dance_config_t td_g_end        = {KC_G, KC_END, TD_HOLD_NONE, 0, false};
static tap_dance_config_t td_h_home       = {KC_H, KC_HOME, TD_HOLD_NONE, 0, false};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // Layer 0
    [_BASE] = LAYOUT_universal(
        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                         KC_Y,    KC_U,    KC_I,       KC_O,       KC_P,
        MT(MOD_LGUI, KC_A), MT(MOD_LALT, KC_S), TD(TD_D_UNDERSCORE), TD(TD_F_F2), TD(TD_G_END),
                                                                         TD(TD_H_HOME), TD(TD_J_F4), TD(TD_K_MINUS), MT(MOD_LALT, KC_L), MT(MOD_LGUI, KC_SCLN),
        KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,                         KC_N,    KC_M,    KC_COMM,    KC_DOT,     KC_SLSH,
        TD(TD_ESC_TAB), TD(TD_DOLLAR_HASH), TD(TD_OPEN_CLOSE_BRACE), TD(TD_DOUBLE_QUOTE_SINGLE_QUOTE), TD(TD_DELETE_TILDE_SCROLL), LT(_NUM, KC_SPC),
                                                                         LT(_SYMBOL, KC_ENT), TD(TD_BSPC_AT), KC_NO, KC_NO, KC_NO, KC_BSLS
    ),

    /*
        キーボードのレイアウトは、KLS に json ファイルをアップロードしてビジュアル化
        https://ymkn.github.io/keyboard-layout-studio/
        /Users/Hiroshi/Developer/Keyball39/2026-11-09/referenced-chatgpt-conversation-this-is-an/outputs/kls
    */
    // Layer 1
    [_MOUSE] = LAYOUT_universal(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                               KC_TRNS, KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                               KC_TRNS, KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                               KC_TRNS, KC_MS_BTN1, KC_MS_BTN3, KC_MS_BTN2, KC_MS_BTN4,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,             KC_TRNS, KC_TRNS, KC_TRNS,    KC_TRNS,    KC_TRNS,    KC_MS_BTN5
    ),

    // Layer 2
    [_SCROLL] = LAYOUT_universal(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                               KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                               KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                               KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,             KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),

    // Layer 3
    [_SYMBOL] = LAYOUT_universal(
        KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                                KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN,
        KC_TRNS, KC_UP,   KC_TRNS, KC_LBRC, KC_RBRC,                                KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_QUOT,
        KC_LEFT, KC_DOWN, KC_RGHT, KC_TRNS, KC_TRNS,                                KC_MINS, KC_EQL,  KC_BSLS, KC_GRV,  KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,              KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),

    // Layer 4
    [_NUM] = LAYOUT_universal(
        KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_TRNS,                               KC_KP_0,     KC_KP_7, KC_KP_8, KC_KP_9, KC_KP_SLASH,
        KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_TRNS,                               KC_KP_DOT,   KC_KP_4, KC_KP_5, KC_KP_6, KC_KP_ASTERISK,
        KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_TRNS,                               KC_KP_EQUAL, KC_KP_1, KC_KP_2, KC_KP_3, KC_KP_MINUS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,             KC_TRNS, KC_TRNS,     KC_TRNS, KC_TRNS, KC_TRNS, KC_KP_PLUS
    ),
};

void keyboard_post_init_user(void) {
    set_auto_mouse_layer(_MOUSE);
    set_auto_mouse_enable(true);
}

layer_state_t layer_state_set_user(layer_state_t state) {
    keyball_set_scroll_mode(get_highest_layer(state) == _SCROLL);
    return state;
}

static void custom_tap_dance_finished(tap_dance_state_t *state, void *user_data) {
    tap_dance_config_t *config = (tap_dance_config_t *)user_data;

    if (state->count == 1 && state->pressed) {
        switch (config->hold_kind) {
            case TD_HOLD_MOD:
                register_mods((uint8_t)config->hold_value);
                config->hold_active = true;
                break;
            case TD_HOLD_LAYER:
                layer_on((uint8_t)config->hold_value);
                config->hold_active = true;
                break;
            case TD_HOLD_KEY:
                register_code16(config->hold_value);
                config->hold_active = true;
                break;
            case TD_HOLD_NONE:
                break;
        }
    } else if (state->count == 1) {
        tap_code16(config->tap_keycode);
    } else if (state->count == 2 && !state->pressed && config->double_tap_keycode != KC_NO) {
        tap_code16(config->double_tap_keycode);
    }
}

static void custom_tap_dance_reset(tap_dance_state_t *state, void *user_data) {
    (void)state;
    tap_dance_config_t *config = (tap_dance_config_t *)user_data;

    if (!config->hold_active) {
        return;
    }

    switch (config->hold_kind) {
        case TD_HOLD_MOD:
            unregister_mods((uint8_t)config->hold_value);
            break;
        case TD_HOLD_LAYER:
            layer_off((uint8_t)config->hold_value);
            break;
        case TD_HOLD_KEY:
            unregister_code16(config->hold_value);
            break;
        case TD_HOLD_NONE:
            break;
    }
    config->hold_active = false;
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_D_UNDERSCORE] = CUSTOM_TAP_DANCE(td_d_underscore),
    [TD_F_F2]         = CUSTOM_TAP_DANCE(td_f_f2),
    [TD_ESC_TAB]      = CUSTOM_TAP_DANCE(td_esc_tab),
    [TD_DOLLAR_HASH]  = CUSTOM_TAP_DANCE(td_dollar_hash),
    [TD_OPEN_CLOSE_BRACE]   = CUSTOM_TAP_DANCE(td_open_close_brace),
    [TD_DOUBLE_QUOTE_SINGLE_QUOTE]   = CUSTOM_TAP_DANCE(td_double_quote_single_quote),
    [TD_DELETE_TILDE_SCROLL]   = CUSTOM_TAP_DANCE(td_delete_tilde_scroll),
    [TD_J_F4]         = CUSTOM_TAP_DANCE(td_j_f4),
    [TD_K_MINUS]      = CUSTOM_TAP_DANCE(td_k_minus),
    [TD_BSPC_AT]      = CUSTOM_TAP_DANCE(td_bspc_at),
    [TD_G_END]        = CUSTOM_TAP_DANCE(td_g_end),
    [TD_H_HOME]       = CUSTOM_TAP_DANCE(td_h_home),
};

#ifdef OLED_ENABLE
#    include "lib/oledkit/oledkit.h"

void oledkit_render_info_user(void) {
    keyball_oled_render_keyinfo();
    keyball_oled_render_ballinfo();
    keyball_oled_render_layerinfo();
}
#endif
