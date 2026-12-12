// STM32 Macropad - default keymap (numpad)
// Physical layout (as seen from above):
//
//   7   8   9
//   4   5   6
//   1   2   3
//  NUM  0  ENT
//
// Tip: hold the top-left key (7) while plugging in USB to jump
// straight into the bootloader for reflashing (Bootmagic).

#include QMK_KEYBOARD_H

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_P7,   KC_P8,   KC_P9,
        KC_P4,   KC_P5,   KC_P6,
        KC_P1,   KC_P2,   KC_P3,
        KC_NUM,  KC_P0,   KC_PENT
    )
};
