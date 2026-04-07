CC = gcc
CFLAGS = -Wall
LFLAGS = -lraylib -lopengl32 -lgdi32 -lwinmm

all:
	$(CC) funzioni.c tinyexpr.c $(CFLAGS) $(LFLAGS) -o funzioni