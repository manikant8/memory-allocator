CC = gcc
CFLAGS = -Iinclude

SRC = src/main.c src/mymalloc.c
OUT = test

all:
	$(CC) $(SRC) -o $(OUT) $(CFLAGS)

clean:
	rm -f $(OUT)