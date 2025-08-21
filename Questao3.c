#include <stdio.h>
#include <stdlib.h>

// Estrutura do nó da árvore
typedef struct no {
    int valor;
    struct no *esq, *dir;
} No;

typedef No* pDArvore;

// Função para criar um novo nó
pDArvore criarNo(int valor) {
    pDArvore novo = (pDArvore) malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro de memoria!\n");
        exit(1);
    }
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

// Inserção em Árvore Binária de Busca (BST)
pDArvore inserir(pDArvore raiz, int valor) {
    if (raiz == NULL) {
        return criarNo(valor);
    }
    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    } else {
        raiz->dir = inserir(raiz->dir, valor);
    }
    return raiz;
}

// Função RECURSIVA que verifica se uma árvore é estritamente binária
int estritamenteBinaria(pDArvore arvore) {
    // Caso base: árvore vazia é considerada estritamente binária
    if (arvore == NULL) {
        return 1;
    }

    // Se for folha, também é estritamente binária
    if (arvore->esq == NULL && arvore->dir == NULL) {
        return 1;
    }

    // Se tiver apenas 1 filho → NÃO é estritamente binária
    if ((arvore->esq == NULL && arvore->dir != NULL) ||
        (arvore->esq != NULL && arvore->dir == NULL)) {
        return 0;
    }

    // Se chegou aqui, tem 2 filhos → verificar recursivamente ambos
    return estritamenteBinaria(arvore->esq) && estritamenteBinaria(arvore->dir);
}

// Liberar memória da árvore
void liberar(pDArvore raiz) {
    if (raiz != NULL) {
        liberar(raiz->esq);
        liberar(raiz->dir);
        free(raiz);
    }
}

// Programa principal
int main() {
    pDArvore raiz1 = NULL;
    pDArvore raiz2 = NULL;

    // Árvore 1 (estritamente binária)
    raiz1 = criarNo(10);
    raiz1->esq = criarNo(5);
    raiz1->dir = criarNo(20);
    raiz1->esq->esq = criarNo(3);
    raiz1->esq->dir = criarNo(7);

    /*
        Estrutura da árvore 1:
               10
             /    \
            5      20
           / \
          3   7

        ✅ Essa é estritamente binária
    */

    // Árvore 2 (NÃO estritamente binária)
    raiz2 = criarNo(10);
    raiz2->esq = criarNo(5);
    raiz2->dir = criarNo(20);
    raiz2->esq->esq = criarNo(3);
    // filho direito de 5 está ausente → quebra a regra

    /*
        Estrutura da árvore 2:
               10
             /    \
            5      20
           /
          3

        ❌ Essa NÃO é estritamente binária
    */

    // Testando árvore 1
    if (estritamenteBinaria(raiz1)) {
        printf("Arvore 1 eh estritamente binaria\n");
    } else {
        printf("Arvore 1 NAO eh estritamente binaria\n");
    }

    // Testando árvore 2
    if (estritamenteBinaria(raiz2)) {
        printf("Arvore 2 eh estritamente binaria\n");
    } else {
        printf("Arvore 2 NAO eh estritamente binaria\n");
    }

    liberar(raiz1);
    liberar(raiz2);

    return 0;
}
