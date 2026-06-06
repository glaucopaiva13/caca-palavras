#ifndef JOGO_H
#define JOGO_H

#include "trie.h"
#include "avl.h" 

char** ler_tabuleiro(const char *filename, int *n);
void liberar_tabuleiro(char **tab, int n);
void ler_palavras(const char *filename, No *raiz);

// Funções principais
NoAVL* buscar_palavras(char **tabuleiro, int n, No *raiz_trie, NoAVL *raiz_avl);
void imprimir_resultados(NoAVL *raiz_avl);

// Funções de tesste
void imprimir_tabuleiro(char **tabuleiro, int n);
void imprimir_palavras_trie(No *raiz);

#endif