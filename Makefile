CC = gcc

SRC = src/doom_fire.c
TARGET = doom-fire
INCLUDE = -Iinclude

CFLAGS = -Wall -Wextra -std=c11 $(INCLUDE) $(shell pkg-config --cflags raylib)
LIBS = $(shell pkg-config --libs raylib)

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
