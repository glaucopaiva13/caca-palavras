#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avl.h"

int obter_altura(No* no) {
	return (no == NULL) ? -1 : no->altura;
}

int calcular_fator_de_balanceamento(No* no) {
	return (no == NULL) ? 0 : obter_altura(no->esquerdo) - obter_altura(no->direito);
}

No* criar_no(const char* palavra) {
	No* no = (No*)malloc(sizeof(No));
	strcpy(no->palavra, palavra);
	no->esquerdo = no->direito = NULL;
	no->altura = 0;
	return no;
}


No* rotacao_direita(No* y) {
	No* x = y->esquerdo;
	No* z = x->direito;

	x->direito = y;
	y->esquerdo = z;

	y->altura = 1 + (obter_altura(y->esquerdo) > obter_altura(y->direito)
		? obter_altura(y->esquerdo) : obter_altura(y->direito));
	x->altura = 1 + (obter_altura(x->esquerdo) > obter_altura(x->direito)
		? obter_altura(x->esquerdo) : obter_altura(x->direito));

	return x;
}

No* rotacao_esquerda(No* x) {
	No* y = x->direito;
	No* z = y->esquerdo;

	y->esquerdo = x;
	x->direito = z;

	x->altura = 1 + (obter_altura(x->esquerdo) > obter_altura(x->direito)
		? obter_altura(x->esquerdo) : obter_altura(x->direito));
	y->altura = 1 + (obter_altura(y->esquerdo) > obter_altura(y->direito)
		? obter_altura(y->esquerdo) : obter_altura(y->direito));

	return y;
}


No* inserir_no(No* no, const char* palavra) {
	if (no == NULL)
		return criar_no(palavra);

	int cmp = strcmp(palavra, no->palavra);

	if (cmp < 0)
		no->esquerdo = inserir_no(no->esquerdo, palavra);
	else if (cmp > 0)
		no->direito = inserir_no(no->direito, palavra);
	else
		return no; // palavra já existe

	no->altura = 1 + (obter_altura(no->esquerdo) > obter_altura(no->direito)
		? obter_altura(no->esquerdo) : obter_altura(no->direito));

	int balanceamento = calcular_fator_de_balanceamento(no);

	// Caso 1: Esquerda-Esquerda
	if (balanceamento > 1 && strcmp(palavra, no->esquerdo->palavra) < 0)
		return rotacao_direita(no);

	// Caso 2: Direita-Direita
	if (balanceamento < -1 && strcmp(palavra, no->direito->palavra) > 0)
		return rotacao_esquerda(no);

	// Caso 3: Esquerda-Direita
	if (balanceamento > 1 && strcmp(palavra, no->esquerdo->palavra) > 0) {
		no->esquerdo = rotacao_esquerda(no->esquerdo);
		return rotacao_direita(no);
	}

	// Caso 4: Direita-Esquerda
	if (balanceamento < -1 && strcmp(palavra, no->direito->palavra) < 0) {
		no->direito = rotacao_direita(no->direito);
		return rotacao_esquerda(no);
	}

	return no;
}


No* menor_valorNo(No* no) {
	No* atual = no;
	while (atual->esquerdo != NULL)
		atual = atual->esquerdo;
	return atual;
}


No* remover_no(No* raiz, const char* palavra) {
	if (raiz == NULL)
		return raiz;

	int cmp = strcmp(palavra, raiz->palavra);

	if (cmp < 0)
		raiz->esquerdo = remover_no(raiz->esquerdo, palavra);
	else if (cmp > 0)
		raiz->direito = remover_no(raiz->direito, palavra);
	else {
		// Um filho ou nenhum
		if ((raiz->esquerdo == NULL) || (raiz->direito == NULL)) {
			No* temp = raiz->esquerdo ? raiz->esquerdo : raiz->direito;

			if (temp == NULL) {
				temp = raiz;
				raiz = NULL;
			} else {
				*raiz = *temp;
			}

			free(temp);
		} else {
			No* temp = menor_valorNo(raiz->direito);
			strcpy(raiz->palavra, temp->palavra);
			raiz->direito = remover_no(raiz->direito, temp->palavra);
		}
	}

	if (raiz == NULL)
		return raiz;

	raiz->altura = 1 + (obter_altura(raiz->esquerdo) > obter_altura(raiz->direito)
		? obter_altura(raiz->esquerdo) : obter_altura(raiz->direito));

	int balanceamento = calcular_fator_de_balanceamento(raiz);

	// Casos de rebalanceamento
	if (balanceamento > 1 && calcular_fator_de_balanceamento(raiz->esquerdo) >= 0)
		return rotacao_direita(raiz);

	if (balanceamento > 1 && calcular_fator_de_balanceamento(raiz->esquerdo) < 0) {
		raiz->esquerdo = rotacao_esquerda(raiz->esquerdo);
		return rotacao_direita(raiz);
	}

	if (balanceamento < -1 && calcular_fator_de_balanceamento(raiz->direito) <= 0)
		return rotacao_esquerda(raiz);

	if (balanceamento < -1 && calcular_fator_de_balanceamento(raiz->direito) > 0) {
		raiz->direito = rotacao_direita(raiz->direito);
		return rotacao_esquerda(raiz);
	}

	return raiz;
}


void imprimir_em_ordem(No* raiz) {
	if (raiz != NULL) {
		imprimir_em_ordem(raiz->esquerdo);
		printf("%s ", raiz->palavra);
		imprimir_em_ordem(raiz->direito);
	}
}
