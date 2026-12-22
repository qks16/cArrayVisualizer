#ifndef SUMARRAY_H
#define SUMARRAY_H

#include <stdint.h> /* uint32_t */
#include <stddef.h> /* size_t */

/* Sum the first `size` entries of `array`.
 * `static inline` lets the definition live in a header without
 * causing duplicate-symbol errors if several files include it. */
static inline int sumArray(uint32_t* array, size_t size) {
    uint32_t sum = 0;
    for (size_t i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum;
}

#endif
