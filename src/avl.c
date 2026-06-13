#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/avl.h"

int obter_altura(NoAVL* no) {
	return (no == NULL) ? -1 : no->altura;
}

int calcular_fator_de_balanceamento(NoAVL* no) {
	return (no == NULL) ? 0 : obter_altura(no->esquerdo) - obter_altura(no->direito);
}

NoAVL* criar_no_avl(const char* palavra, int li, int ci, int lf, int cf) {
	NoAVL* no = (NoAVL*)malloc(sizeof(NoAVL));
	if (no) {
		strcpy(no->palavra, palavra);
		no->linha_inicial = li;
		no->coluna_inicial = ci;
		no->linha_final = lf;
		no->coluna_final = cf;
		no->esquerdo = no->direito = NULL;
		no->altura = 0;
	}
	return no;
}

NoAVL* rotacao_direita(NoAVL* y) {
	NoAVL* x = y->esquerdo;
	NoAVL* z = x->direito;

	x->direito = y;
	y->esquerdo = z;

	y->altura = 1 + (obter_altura(y->esquerdo) > obter_altura(y->direito)
		? obter_altura(y->esquerdo) : obter_altura(y->direito));
	x->altura = 1 + (obter_altura(x->esquerdo) > obter_altura(x->direito)
		? obter_altura(x->esquerdo) : obter_altura(x->direito));

	return x;
}

NoAVL* rotacao_esquerda(NoAVL* x) {
	NoAVL* y = x->direito;
	NoAVL* z = y->esquerdo;

	y->esquerdo = x;
	x->direito = z;

	x->altura = 1 + (obter_altura(x->esquerdo) > obter_altura(x->direito)
		? obter_altura(x->esquerdo) : obter_altura(x->direito));
	y->altura = 1 + (obter_altura(y->esquerdo) > obter_altura(y->direito)
		? obter_altura(y->esquerdo) : obter_altura(y->direito));

	return y;
}


NoAVL* inserir_no(NoAVL* no, const char* palavra, int li, int ci, int lf, int cf) {
	if (no == NULL)
		return criar_no_avl(palavra, li, ci, lf, cf);

	int cmp = strcmp(palavra, no->palavra);

	if (cmp < 0)
		no->esquerdo = inserir_no(no->esquerdo, palavra, li, ci, lf, cf);
	else if (cmp > 0)
		no->direito = inserir_no(no->direito, palavra, li, ci, lf, cf);
	else
		return no; // palavra já existe

	// Atualizar altura do nó atual
	int alt_esq = obter_altura(no->esquerdo);
	int alt_dir = obter_altura(no->direito);
	no->altura = 1 + (alt_esq > alt_dir ? alt_esq : alt_dir);

	// Calcular Fator de Balanceamento
	int balanceamento = calcular_fator_de_balanceamento(no);

	// Casos de Rebalanceamento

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

NoAVL* menor_valorNo(NoAVL* no) {
	NoAVL* atual = no;
	while (atual->esquerdo != NULL)
		atual = atual->esquerdo;
	return atual;
}


NoAVL* remover_no(NoAVL* raiz, const char* palavra) {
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
			NoAVL* temp = raiz->esquerdo ? raiz->esquerdo : raiz->direito;

			if (temp == NULL) {
				temp = raiz;
				raiz = NULL;
			} else {
				*raiz = *temp;
			}

			free(temp);
		} else {
			NoAVL* temp = menor_valorNo(raiz->direito);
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


void imprimir_em_ordem(NoAVL* raiz) {
	if (raiz != NULL) {
		imprimir_em_ordem(raiz->esquerdo);
		// Imprime a palavra e as coordenadas
		printf("%s (%d,%d) a (%d,%d)\n", raiz->palavra,
			raiz->linha_inicial + 1, raiz->coluna_inicial + 1,
			raiz->linha_final + 1, raiz->coluna_final + 1);
		imprimir_em_ordem(raiz->direito);
	}
}