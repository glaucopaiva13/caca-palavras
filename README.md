## Projeto - Jogo de Caça-Palavras em C

Este projeto implementa um jogo de caça-palavras utilizando a linguagem
C, empregando duas estruturas principais: uma **Árvore AVL**, usada para
armazenar as palavras encontradas, e uma **Trie**, usada para validar as
palavras lidas do arquivo. A busca pelas palavras no tabuleiro é feita
automaticamente pelo programa, em todas as direções possíveis.

## Objetivo

-   Ler o tabuleiro a partir de um arquivo.
-   Ler palavras válidas e armazená-las em uma Trie.
-   Buscar automaticamente palavras no tabuleiro (horizontal, vertical e
    diagonal, tanto na ordem direta quanto inversa).
-   Verificar cada palavra formada usando a Trie.
-   Inserir as palavras encontradas na Árvore AVL, junto com as
    coordenadas de início e fim.
-   Exibir e manipular as palavras encontradas através de um menu no
    programa principal.

## Estrutura do Projeto

    caça-palavras/
    |-- include/
    |   |-- avl.h
    |   |-- jogo.h
    |   |-- trie.h
    |-- src/
    |   |-- avl.c
    |   |-- jogo.c
    |   |-- main.c
    |   |-- trie.c
    |-- palavras.txt
    |-- tabuleiro.txt
    |-- Makefile
    |-- README.md

## Componentes

### Trie

Responsável por armazenar e validar as palavras do arquivo
`palavras.txt`.\
Permite: - Inserção de palavras. - Busca completa. - Verificação de
sequências formadas no tabuleiro.

### Árvore AVL

Armazena as palavras encontradas no tabuleiro, mantendo ordenação
alfabética e balanceamento automático.\
Permite: - Inserção com rotações. - Remoção. - Impressão em ordem.

### Lógica do Jogo (jogo.c)

-   Leitura do tabuleiro.
-   Leitura das palavras e construção da Trie.
-   Busca automática das palavras no tabuleiro.
-   Inserção das palavras válidas na AVL.

## Execução

Para compilar:

    make

Para executar:

    ./caca-palavras
