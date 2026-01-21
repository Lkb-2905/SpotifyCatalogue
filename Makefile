CC=gcc
CFLAGS=-Wall -Wextra -Wpedantic -std=c99 $(shell pkg-config --cflags gtk4 sqlite3)
LDFLAGS=$(shell pkg-config --libs gtk4 sqlite3)

SRC=src/main.c \
    src/app.c \
    src/db.c \
    src/catalog.c \
    src/playlist.c \
    src/importer.c \
    src/player.c \
    src/ui.c

TARGET=spotify_catalogue

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $(SRC) $(LDFLAGS)

clean:
	rm -f $(TARGET)
