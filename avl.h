#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No{
	char palavra[100];
	struct No* esquerdo;
	struct No* direito;
	int altura;
}

int obter_altura(No* no);
int calcular_fator_de_balanceamento(No* no);
No* rotacao_esquerda(No* x);
No* criar_no(const char* palavra); 
No* rotacao_direita(No* y);
No* inserir_no(No* no, const char* palavra);
No* menor_valorNo(No* no);
No* remover_no(No* raiz, const char* palavra);
void imprimir_em_ordem(No* raiz);

