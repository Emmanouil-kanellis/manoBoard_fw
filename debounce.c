#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "debounce.h"

#define ROW_NO (3U)
#define COL_NO (3U)

#define DEBOUNCE_TIMER 5U

typedef enum {
    DB_RELEASED = 0,
    DB_EAGER_PRESSED,
    DB_PRESSED,
    DB_DEFER_RELEASE,
} debounce_state_t;

typedef struct {
    debounce_state_t state;
    uint8_t timer;
} debounce_counter_t;

static debounce_counter_t db_counter[ROW_NO][COL_NO];

void debounce_init(void)
{
    memset(db_counter, 0, sizeof(db_counter));
}

bool debounce(matrix_row_t raw[], matrix_row_t cooked[])
{
    bool any_change = false;

    for (uint8_t row = 0; row < ROW_NO; row++) {
        for (uint8_t col = 0; col < COL_NO; col++) {

            matrix_row_t mask = (matrix_row_t)1U << col;
            bool raw_key = (raw[row] & mask) != 0U;

            switch (db_counter[row][col].state)
            {
            case DB_RELEASED:
                if (raw_key) {
                    cooked[row] |= mask;   // external state changed
                    db_counter[row][col].state = DB_EAGER_PRESSED;
                    db_counter[row][col].timer = DEBOUNCE_TIMER;
                    any_change = true;
                }
                break;

            case DB_EAGER_PRESSED:
                if (!raw_key) {
                    cooked[row] &= (matrix_row_t)~mask;   // cancel false press
                    db_counter[row][col].state = DB_RELEASED;
                    db_counter[row][col].timer = 0U;
                    any_change = true;
                } else if (db_counter[row][col].timer > 0U) {
                    db_counter[row][col].timer--;
                } else {
                    db_counter[row][col].state = DB_PRESSED;
                }
                break;

            case DB_PRESSED:
                if (!raw_key) {
                    db_counter[row][col].state = DB_DEFER_RELEASE;
                    db_counter[row][col].timer = DEBOUNCE_TIMER;
                }
                break;

            case DB_DEFER_RELEASE:
                if (raw_key) {
                    db_counter[row][col].state = DB_PRESSED;
                    db_counter[row][col].timer = 0U;
                } else if (db_counter[row][col].timer > 0U) {
                    db_counter[row][col].timer--;
                } else {
                    cooked[row] &= (matrix_row_t)~mask;   // external state changed
                    db_counter[row][col].state = DB_RELEASED;
                    any_change = true;
                }
                break;
            }
        }
    }

    return any_change;
}