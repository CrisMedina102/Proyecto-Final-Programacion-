CC=gcc
CFLAGS=-I./src
LIBS=-lraylib -lopengl32 -lgdi32 -lwinmm
SRC=src/main.c src/biblioteca.c src/ui.c
OUT=biblioteca.exe

all:
	$(CC) $(SRC) -o $(OUT) $(CFLAGS) $(LIBS)

run: all
	./$(OUT)

clean:
	del $(OUT) 2>nul
	del biblioteca.dat 2>nul
