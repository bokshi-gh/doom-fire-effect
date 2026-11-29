CC = gcc

TARGET = doom-fire
SRC = src/doom_fire.c

CFLAGS = -Wall -Wextra -std=c11 $(shell pkg-config --cflags raylib)
LIBS = $(shell pkg-config --libs raylib)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: run clean
