CC = gcc
CFLAGS = -g -Wall -Wextra -Iinclude
SANITIZE = -fsanitize=address,undefined -fno-omit-frame-pointer

TARGET = myeditor

SRC = $(shell find src -name '*.c')
OBJ = $(SRC:.c=.o)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(SANITIZE) $(OBJ) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)