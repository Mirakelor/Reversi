CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude
LDFLAGS = -lm

SRC_DIR = src
ALTER_DIR = alter
INCLUDE_DIR = include

SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/game.c $(SRC_DIR)/board.c $(SRC_DIR)/player.c \
          $(ALTER_DIR)/io.c $(ALTER_DIR)/mcts.c $(ALTER_DIR)/replay.c

OBJECTS = $(SOURCES:.c=.o)

EXECUTABLE = reversi

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(EXECUTABLE)