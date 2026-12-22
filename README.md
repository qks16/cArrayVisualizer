# cArrayVisualizer

A small demo project that visualizes a dynamic array in C (terminal) and in a GTK 4 desktop GUI (Python). It prints the array's elements and sum, then appends a new element and reports the updated array.

## Project structure

| File | Description |
| --- | --- |
| `arrayVisualizer.c` | C program: builds an array `[1, 2, 3, 4, 5]` on the heap, prints its elements and sum, appends `6`, and prints the updated array. |
| `sumArray.h` | Header-only helper `sumArray()` that returns the sum of a `uint32_t` array. |
| `addElement.h` | Header-only helper `addElement()` that appends a value to a heap-allocated array using `realloc`. |
| `gui.py` | GTK 4 GUI version of the visualizer with an entry field to add 32-bit unsigned integers. |
| `hello.c` | Minimal placeholder program that prints the project name. |
| `Makefile` | Build/run/clean targets for the C program and GUI. |

## Requirements

- **C program:** `gcc` (C99 or later)
- **GUI:** Python 3 with PyGObject and GTK 4 (`python3-gi`, `gir1.2-gtk-4.0` on Debian/Ubuntu)

## Build and run

C terminal version:

```sh
make          # build arrayVisualizer
make run      # build and run the C program
```

GUI version:

```sh
make gui      # runs: python3 gui.py
```

Clean build artifacts:

```sh
make clean
```

## Example output

```
arrayVisualizer
The array has 5 elements
Element 0: 1
Element 1: 2
Element 2: 3
Element 3: 4
Element 4: 5
The sum of the array elements is: 15
The array has 6 elements
Element 0: 1
Element 1: 2
Element 2: 3
Element 3: 4
Element 4: 5
Element 5: 6
```

## GUI usage

1. Launch with `make gui`.
2. View the current elements and their sum.
3. Enter an integer (0 to 4294967295) and press **Enter** or click **Add element** to append it.

## Notes

- `addElement()` returns `false` if memory allocation fails or the array size would overflow, leaving the original array unchanged.
- The C program uses `static inline` helper functions defined in headers, so `sumArray.h` and `addElement.h` can be included without duplicate-symbol link errors.
