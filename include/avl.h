#ifndef AVL_H
#define AVL_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PALAVRA 100

typedef struct NoAVL{
	char palavra[MAX_PALAVRA];
	int linha_inicial, coluna_inicial; // Coordenadas Iniciais
	int linha_final, coluna_final;     // Coordenadas Finais
	struct NoAVL* esquerdo;
	struct NoAVL* direito;
	int altura;
} NoAVL; 

int obter_altura(NoAVL* no);
int calcular_fator_de_balanceamento(NoAVL* no);
NoAVL* rotacao_esquerda(NoAVL* x);
NoAVL* criar_no_avl(const char* palavra, int li, int ci, int lf, int cf); 
NoAVL* rotacao_direita(NoAVL* y);
NoAVL* inserir_no(NoAVL* no, const char* palavra, int li, int ci, int lf, int cf);
NoAVL* menor_valorNo(NoAVL* no);
NoAVL* remover_no(NoAVL* raiz, const char* palavra);
void imprimir_em_ordem(NoAVL* raiz);

#endif
