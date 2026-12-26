// Temporary debug wrapper: identical to QMK's sym_defer_g debounce, plus raw matrix logging.
#include "debounce.h"
#include "keyboard.h"
#include "print.h"
#include "timer.h"
#include <string.h>

#ifndef DEBOUNCE
#    define DEBOUNCE 5
#endif

#if DEBOUNCE > UINT8_MAX
#    undef DEBOUNCE
#    define DEBOUNCE UINT8_MAX
#endif

#ifdef SPLIT_KEYBOARD
extern uint8_t thisHand;
#endif

static bool         debouncing = false;
static fast_timer_t debouncing_time;
static matrix_row_t prev_raw[MATRIX_ROWS];

void debounce_init(uint8_t num_rows) {
    memset(prev_raw, 0, sizeof(prev_raw));
}

bool debounce(matrix_row_t raw[], matrix_row_t cooked[], uint8_t num_rows, bool changed) {
    bool cooked_changed = false;
    bool log_raw        = is_keyboard_master();

    for (uint8_t row = 0; row < num_rows; row++) {
        matrix_row_t diff = prev_raw[row] ^ raw[row];
        if (diff) {
            if (log_raw) {
#ifdef SPLIT_KEYBOARD
                uint8_t global_row = row + thisHand;
#else
                uint8_t global_row = row;
#endif
                for (uint8_t col = 0; col < MATRIX_COLS; col++) {
                    if (diff & ((matrix_row_t)1 << col)) {
                        uprintf("RAW t=%lu r=%u c=%u %u\n", (unsigned long)timer_read32(), global_row, col, (unsigned)((raw[row] >> col) & 1));
                    }
                }
            }
            prev_raw[row] = raw[row];
        }
    }

    if (changed) {
        debouncing      = true;
        debouncing_time = timer_read_fast();
    } else if (debouncing && timer_elapsed_fast(debouncing_time) >= DEBOUNCE) {
        size_t matrix_size = num_rows * sizeof(matrix_row_t);
        if (memcmp(cooked, raw, matrix_size) != 0) {
            memcpy(cooked, raw, matrix_size);
            cooked_changed = true;
        }
        debouncing = false;
    }

    return cooked_changed;
}

void debounce_free(void) {}
