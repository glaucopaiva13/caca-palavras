#ifndef TRIE_H
#define TRIE_H
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct No{
	struct No *filhos[26];
	bool fim_da_palavra;
}No;

void inserir(No *raiz, const char *palavra);
No *criar_no_trie();
bool buscar(No *raiz, const char *palavra);
No *buscar_prefixo(No *raiz, const char *prefixo);
void liberar_trie(No *raiz);

void travessia_trie(No *raiz, char *prefixo, int nivel); 

#endif
