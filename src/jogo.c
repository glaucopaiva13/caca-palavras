#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "../include/jogo.h"
#include "../include/trie.h"
#include "../include/avl.h"

// Estrategia para definir o Deslocamentos para as 8 direções
static const int dr[] = {0, 0, 1, -1, 1, -1, 1, -1};
static const int dc[] = {1, -1, 0, 0, 1, -1, -1, 1};

char** ler_tabuleiro(const char *filename, int *n)
{
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Erro: não foi possível abrir %s\n", filename);
        return NULL;
    }

    int linhas, colunas;
    if (fscanf(f, "%d %d", &linhas, &colunas) != 2) {
        printf("Erro: formato inválido em %s\n", filename);
        fclose(f);
        return NULL;
    }

    if (linhas != colunas) {
        printf("Erro: o tabuleiro deve ser quadrado\n");
        fclose(f);
        return NULL;
    }

    *n = linhas;

    char **tabuleiro = malloc(linhas * sizeof(char*));
    if (!tabuleiro) {
        fclose(f);
        return NULL;
    }
 
    for (int i = 0; i < linhas; i++) {
        tabuleiro[i] = malloc(colunas * sizeof(char));
        if (!tabuleiro[i]) {
            for (int k = 0; k < i; k++) free(tabuleiro[k]);
            free(tabuleiro);
            fclose(f);
            return NULL;
        }
    }

    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            char c;
            if (fscanf(f, " %c", &c) != 1) {
                liberar_tabuleiro(tabuleiro, linhas);
                fclose(f);
                return NULL;
            }
            tabuleiro[i][j] = tolower(c);
            
        }
    }

    fclose(f);
    return tabuleiro;
}

void liberar_tabuleiro(char **tab, int n)
{
    if (tab == NULL) return;
    for (int i = 0; i < n; i++)
        free(tab[i]);
    free(tab);
}

void ler_palavras(const char *filename, No *raiz)
{
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Erro: não foi possível abrir %s\n", filename);
        return;
    }

    char linha[256];
    while (fgets(linha, sizeof(linha), f)) {

        linha[strcspn(linha, "\n")] = '\0';

        if (strlen(linha) == 0)
            continue;
            
        char *palavra = strtok(linha, " \t\r");
        while(palavra != NULL) {
            
            for (int i = 0; palavra[i]; i++) {
                palavra[i] = tolower(palavra[i]);
            }
            
            if (strlen(palavra) > 0) {
                inserir(raiz, palavra);
            }
            
            palavra = strtok(NULL, " \t\r");
        }
    }

    fclose(f);
}

NoAVL* buscar_palavras(char **tabuleiro, int n, No *raiz_trie, NoAVL *raiz_avl)
{
    if (tabuleiro == NULL || raiz_trie == NULL) {
        return raiz_avl;
    }

    char palavra_atual[100]; 

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            
            // Itera sobre as 8 direções (horizontal, vertical, diagonal, direta e inversa)
            for (int k = 0; k < 8; k++) {
                
                int linha = i;
                int coluna = j;
                int len = 0;
                No *no_trie_atual = raiz_trie;
                
                int linha_inicial = i;
                int coluna_inicial = j;

                // Loop para construir a palavra na direção k
                while (linha >= 0 && linha < n && coluna >= 0 && coluna < n) {
                    
                    palavra_atual[len] = tabuleiro[linha][coluna];
                    len++;
                    palavra_atual[len] = '\0'; 

                    no_trie_atual = buscar_prefixo(raiz_trie, palavra_atual);
                    
                    if (no_trie_atual == NULL) {
                        break; 
                    }
                   
                    if (no_trie_atual->fim_da_palavra) {
                        // Palavra encontrada, insere na AVL
                        raiz_avl = inserir_no(raiz_avl, palavra_atual, 
                                             linha_inicial, coluna_inicial, 
                                             linha, coluna); 
                    }

                    // Move para a próxima célula na direção k
                    linha += dr[k];
                    coluna += dc[k];

                    if (len >= 99) break; 
                }
            }
        }
    }

    return raiz_avl;
}

void imprimir_resultados(NoAVL *raiz_avl)
{
    printf("\n *** Palavras Encontradas ***\n");
    if (raiz_avl == NULL) {
        printf("Nenhuma palavra encontrada.\n");
    } else {
        imprimir_em_ordem(raiz_avl);
    }
    printf("------------------------------------------------\n");
}

void imprimir_tabuleiro(char **tabuleiro, int n)
{
    if (tabuleiro == NULL || n <= 0) {
        printf("O tabuleiro está vazio.\n");
        return;
    }

    printf("\n*** Tabuleiro %d x %d ***\n", n, n);
    printf("   ");
    for (int j = 0; j < n; j++) {
        printf("%2d ", j + 1);
    }
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("%2d ", i + 1); 
        for (int j = 0; j < n; j++) {
            printf("%2c ", tabuleiro[i][j]);
        }
        printf("\n");
    }
    printf("-------------------------\n");
}

void imprimir_palavras_trie(No *raiz)
{
    if (raiz == NULL) {
        printf("A Trie de palavras está vazia.\n");
        return;
    }

    char prefixo[100]; 

    printf("\n***Palavras Carregadas na Trie ***\n");
    travessia_trie(raiz, prefixo, 0);
    printf("----------------------------------\n");
}
