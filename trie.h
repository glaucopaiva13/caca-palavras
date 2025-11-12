#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct No{
	struct no *filhos[100];
	bool fim_da_palavra;
}No;

void inserir(No *raiz, const char *palavra);
No *criar_no();
bool buscar(No *raiz, const char *palavra);
void liberar_trie(No *raiz);
