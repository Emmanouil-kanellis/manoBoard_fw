#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#include "debounce.h"

#define DEBOUNCE_MS 5

typedef enum {
    KEY_RELEASED,
    KEY_PRESSED,
    KEY_RELEASE_PENDING
} key_state_t;

typedef struct {
    key_state_t state;
    uint8_t timer;
} debounce_key_t;

static debounce_key_t keys[MATRIX_ROWS][MATRIX_COLS];

void debounce_init(void)
{
    memset(keys, 0, sizeof(keys));
}
bool debounce(matrix_row_t *raw, matrix_row_t *cooked)
{
    bool changed = false;

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {

            matrix_row_t mask = (matrix_row_t)1U << col;
            bool raw_pressed = (raw[row] & mask) != 0;

            debounce_key_t *key = &keys[row][col];

            switch (key->state) {

            case KEY_RELEASED:

                if (raw_pressed) {
                    /* Eager press */
                    cooked[row] |= mask;
                    key->state = KEY_PRESSED;

                    changed = true;
                }

                break;

            case KEY_PRESSED:

                if (!raw_pressed) {
                    key->state = KEY_RELEASE_PENDING;
                    key->timer = 0;
                }

                break;

            case KEY_RELEASE_PENDING:

                if (raw_pressed) {
                    key->state = KEY_PRESSED;
                    key->timer = 0;
                }
                else {
                    key->timer++;

                    if (key->timer >= DEBOUNCE_MS) {
                        cooked[row] &= (matrix_row_t)~mask;
                        key->state = KEY_RELEASED;
                        key->timer = 0;
                        changed = true;
                    }
                }

                break;
            }
        }
    }

    return changed;
}