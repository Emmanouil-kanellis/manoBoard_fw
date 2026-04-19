#ifndef __DEBOUNCE_H
#define __DEBOUNCE_H

#include <stdbool.h>
#include "matrix.h"

void debounce_init(void);
bool debounce(matrix_row_t raw[], matrix_row_t cooked[]);

#endif
