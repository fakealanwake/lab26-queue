# Makefile for Lab 25/26 — Queue ADT with insertion sort
CC      = gcc
LD      = gcc
CCFLAGS = -g -Wall -pedantic -std=c99
LDFLAGS =

OBJ = main.o queue.o

.SUFFIXES: .c .o

prog: $(OBJ)
	$(LD) $(LDFLAGS) -o prog $(OBJ)

main.o: main.c queue.h
	$(CC) $(CCFLAGS) -c main.c

queue.o: queue.c queue.h
	$(CC) $(CCFLAGS) -c queue.c

clean:
	rm -f *.o prog
