CC = gcc
CFLAGS = -Wall -Wextra -pedantic

.PHONY: all run clean gui

all: arrayVisualizer

arrayVisualizer: arrayVisualizer.c sumArray.h addElement.h
	$(CC) $(CFLAGS) -o $@ arrayVisualizer.c

run: arrayVisualizer
	./arrayVisualizer

gui:
	python3 gui.py

clean:
	rm -f arrayVisualizer
