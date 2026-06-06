CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = caca-palavras

OBJ = main.o jogo.o avl.o trie.o

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

main.o: main.c jogo.h avl.h trie.h
	$(CC) $(CFLAGS) -c main.c

jogo.o: jogo.c jogo.h avl.h trie.h
	$(CC) $(CFLAGS) -c jogo.c

avl.o: avl.c avl.h
	$(CC) $(CFLAGS) -c avl.c

trie.o: trie.c trie.h
	$(CC) $(CFLAGS) -c trie.c

run: caca-palavras
	./caca-palavras

clean:
	rm -f $(TARGET) $(OBJ)
