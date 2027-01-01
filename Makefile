CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Isrc
LDFLAGS = -lSDL2
SRC = src/main.c src/game.c src/font.c src/highscore.c
TARGET = space_invaders

.PHONY: all asan run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

asan: $(SRC)
	$(CC) $(CFLAGS) -fsanitize=address,undefined -g $(SRC) -o $(TARGET)_asan $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET)_asan