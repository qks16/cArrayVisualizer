#include <stdio.h>      /* printf, fprintf, sprintf */
#include <stdlib.h>     /* malloc, free, EXIT_FAILURE */
#include <string.h>     /* memcpy, strlen */
#include <stdint.h>     /* uint32_t */
#include <stddef.h>     /* size_t */

#include "sumArray.h"   /* sumArray helper */
#include "addElement.h" /* addElement helper */

int main(void) {
    /* A fixed starting set of values used to fill the dynamic array. */
    const uint32_t initialArray[] = {1, 2, 3, 4, 5};

    /* Compute the element count from the byte size of the whole array. */
    size_t myArraySize = sizeof(initialArray) / sizeof(initialArray[0]);

    /* Allocate heap memory for a mutable copy of the initial values. */
    uint32_t* myArray = malloc(sizeof initialArray);
    if (myArray == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }
    memcpy(myArray, initialArray, sizeof initialArray);

    /* Build the report in a buffer, appending each line after the last. */
    char buffer[1000];
    sprintf(buffer, "arrayVisualizer\n");

    sprintf(buffer + strlen(buffer), "The array has %zu elements\n", myArraySize);

    /* Print every element's index and value. */
    for (size_t i = 0; i < myArraySize; i++) {
        sprintf(buffer + strlen(buffer), "Element %zu: %u\n", i, myArray[i]);
    }

    /* Use the helper from sumArray.h to total the values. */
    uint32_t totalSum = sumArray(myArray, myArraySize);
    sprintf(buffer + strlen(buffer), "The sum of the array elements is: %u\n", totalSum);

    /* Show the first report, then reset the buffer for the second one. */
    printf("%s", buffer);
    buffer[0] = '\0';

    /* Append a new value; addElement grows the array and updates its size. */
    if (!addElement(&myArray, &myArraySize, 6)) {
        fprintf(stderr, "Could not add an element to the array\n");
        free(myArray);
        return EXIT_FAILURE;
    }

    /* Report the array again to show the added element. */
    sprintf(buffer + strlen(buffer), "The array has %zu elements\n", myArraySize);

    for (size_t i = 0; i < myArraySize; i++) {
        sprintf(buffer + strlen(buffer), "Element %zu: %u\n", i, myArray[i]);
    }

    printf("%s", buffer);

    /* Release the heap memory before exiting. */
    free(myArray);
    return 0;
}
