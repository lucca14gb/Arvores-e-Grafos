#include <stdio.h>
#include <stdlib.h>

typedef struct no {
    int valor;
    struct no* esq;
    struct no* dir;
} no;

typedef no* pDArvore;

// Função para calcular a altura da árvore
int altura(pDArvore arvore) {
    if (arvore == NULL) return 0; // Árvore vazia tem altura 0
    int he = altura(arvore->esq); // altura da subárvore esquerda
    int hd = altura(arvore->dir); // altura da subárvore direita
    return (he > hd ? he : hd) + 1;
}

// Função recursiva para verificar se a árvore está balanceada
char balanceada(pDArvore arvore) {
    if (arvore == NULL) return 1; // árvore vazia é balanceada

    int he = altura(arvore->esq);
    int hd = altura(arvore->dir);

    // Verifica a diferença de altura e se as subárvores também são balanceadas
    if (abs(he - hd) <= 1 && balanceada(arvore->esq) && balanceada(arvore->dir))
        return 1; // está balanceada
    else
        return 0; // não está balanceada
}

// Função para criar um novo nó
pDArvore criarNo(int valor) {
    pDArvore novo = (pDArvore)malloc(sizeof(no));
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

// Exemplo de uso
int main() {
    pDArvore raiz = criarNo(5);
    raiz->esq = criarNo(3);
    raiz->dir = criarNo(6);
    raiz->esq->esq = criarNo(2);
    raiz->esq->dir = criarNo(4);

    if (balanceada(raiz))
        printf("A arvore esta balanceada.\n");
    else
        printf("A arvore NAO está balanceada.\n");

    return 0;
}
