#ifndef __MATRIX_H 
#define __MATRIX_H

#include <stdint.h>

#define MATRIX_ROWS (3U)
#define MATRIX_COLS (3U)


typedef uint8_t matrix_row_t;
void matrix_scan(matrix_row_t raw[]);

#endif