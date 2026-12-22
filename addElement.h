#ifndef ADDELEMENT_H
#define ADDELEMENT_H

#include <stdbool.h> /* bool, true, false */
#include <stdint.h>  /* uint32_t */
#include <stddef.h>  /* size_t, SIZE_MAX */
#include <stdlib.h>  /* realloc */

/* Append `a` to a heap-allocated array.
 * The caller passes the array and its size by address so both can be
 * updated. Returns false if the resize fails, leaving the original
 * array untouched. */
static inline bool addElement(uint32_t** array, size_t* arraySize, uint32_t a) {
    /* Guard against an element count whose byte size would overflow. */
    if (*arraySize >= SIZE_MAX / sizeof **array) {
        return false;
    }

    /* Grow the allocation by one element. */
    uint32_t* newArray = realloc(*array, (*arraySize + 1) * sizeof **array);
    if (newArray == NULL) {
        return false;
    }

    /* Store the new value and publish the new pointer and length. */
    newArray[*arraySize] = a;
    *array = newArray;
    (*arraySize)++;
    return true;
}

#endif
