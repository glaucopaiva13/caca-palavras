#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../include/trie.h"

No *criar_no_trie()
{
	No *novo_no = (No *)malloc(sizeof(No));

	if(novo_no)
	{
		novo_no->fim_da_palavra = false;
		for(int i = 0; i < 26; i++){
			novo_no->filhos[i] = NULL;
		}
	}

	return novo_no;
}

void inserir(No *raiz, const char *palavra)
{
	No *atual = raiz;

	for(int i = 0; palavra[i] != '\0'; i++){
		int indice = palavra[i] - 'a';

		if(atual->filhos[indice] == NULL)
			atual->filhos[indice] = criar_no_trie();

		atual = atual->filhos[indice];
	}

	atual->fim_da_palavra = true;
}

bool buscar(No *raiz, const char *palavra)
{
	No *atual = raiz;

	for(int i = 0; palavra[i] != '\0'; i++){
		int indice = palavra[i] - 'a';

		if(atual->filhos[indice] == NULL)
			return false;

		atual = atual->filhos[indice];
	}

	return atual->fim_da_palavra;
}


No *buscar_prefixo(No *raiz, const char *prefixo)
{
	No *atual = raiz;

	for(int i = 0; prefixo[i] != '\0'; i++){
		int indice = prefixo[i] - 'a';
		if (indice < 0 || indice >= 26) return NULL;
		
		if(atual->filhos[indice] == NULL)
			return NULL;

		atual = atual->filhos[indice];
	}

	return atual;
}

void liberar_trie(No *raiz)
{
	if(raiz == NULL)
		return;

	for(int i = 0; i < 26; i++)
		liberar_trie(raiz->filhos[i]);

	free(raiz);
}


void travessia_trie(No *raiz, char *prefixo, int nivel)
{
    if (raiz->fim_da_palavra) {
        prefixo[nivel] = '\0';
        printf("%s\n", prefixo);
    }

    for (int i = 0; i < 26; i++) {
        if (raiz->filhos[i]) {
            prefixo[nivel] = i + 'a';
            travessia_trie(raiz->filhos[i], prefixo, nivel + 1);
        }
    }
}