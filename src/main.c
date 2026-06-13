#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/jogo.h"
#include "../include/trie.h"
#include "../include/avl.h"

#define ARQUIVO_PALAVRAS "palavras.txt"
#define ARQUIVO_TABULEIRO "tabuleiro.txt"

void exibir_menu() {
    printf("\n ******************* Caça-palavras *******************\n");
    printf("1. Iniciar Busca Automatica\n");
    printf("2. Imprimir Palavras Encontradas (AVL)\n");
    printf("3. Imprimir Tabuleiro\n");
    printf("4. Imprimir Palavras do Arquivo (Trie)\n");
    printf("5. Sair\n");
    printf("---------------------------------------------------\n");
    printf("Escolha uma opção: ");
}

int main() {
    
    No *raiz_trie = NULL;
    NoAVL *raiz_avl = NULL;
    char **tabuleiro = NULL;
    int n = 0; 
    int opcao;

    //le o arquivo e inicializa a trie
    raiz_trie = criar_no_trie(); 
    if (raiz_trie) {
        ler_palavras(ARQUIVO_PALAVRAS, raiz_trie);
    } else {
        printf("Erro: Falha ao inicializar a Trie.\n");
        return 1;
    }
    
    //Lê o tabuleiro
    tabuleiro = ler_tabuleiro(ARQUIVO_TABULEIRO, &n);
    
    if (tabuleiro == NULL) {
        printf("Erro: Não foi possivel carregar o tabuleiro. Fechando.\n");
        liberar_trie(raiz_trie);
        return 1;
    }
    
    printf("Tabuleiro de %d x %d carregado com sucesso.\n", n, n);

    do {
        exibir_menu();
        if (scanf("%d", &opcao) != 1) {
            while(getchar() != '\n'); 
            opcao = -1; 
        }
        
        switch (opcao) {
            case 1:
                raiz_avl = buscar_palavras(tabuleiro, n, raiz_trie, raiz_avl);
                printf("Palavras encontradas foram armazenadas na AVL.\n");
                break;
                
            case 2:
                imprimir_resultados(raiz_avl);
                break;
                
            case 3:
                imprimir_tabuleiro(tabuleiro, n);
                break;
            
            case 4:
                imprimir_palavras_trie(raiz_trie);
                break;

            case 5:
                printf("Saindo do jogo. Liberando memória...\n");
                break;

            default:
                printf("Opção invalida. Por favor, tente novamente.\n");
                break;
        }
        
    } while (opcao != 5);

    liberar_trie(raiz_trie);
    if (tabuleiro) {
        liberar_tabuleiro(tabuleiro, n);
    }
    
    return 0;
} 
