CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
TARGET = caca-palavras
SRCS = src/main.c src/jogo.c src/avl.c src/trie.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

src/%.o: src/%.c include/*.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all run clean
