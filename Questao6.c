#include <stdio.h>
#include <stdlib.h>

typedef struct no {
    void* valor;
    struct no* esq;
    struct no* dir;
} no;

typedef no* pDArvore;

typedef int (*FuncaoComparacao)(void*, void*);

// Função recursiva que verifica se a árvore é ABB
int isABB(pDArvore arvore, void *min, void *max, FuncaoComparacao fc) {
    if (arvore == NULL) return 1; // árvore vazia é ABB

    // Verifica se o valor do nó está entre min e max
    if ((min != NULL && fc(arvore->valor, min) <= 0) ||
        (max != NULL && fc(arvore->valor, max) >= 0)) {
        return 0; // não é ABB
    }

    // Recursivamente verifica subárvore esquerda e direita
    return isABB(arvore->esq, min, arvore->valor, fc) &&
           isABB(arvore->dir, arvore->valor, max, fc);
}

// --- Exemplo de função de comparação para inteiros ---
int comparaInt(void* a, void* b) {
    int va = *(int*)a;
    int vb = *(int*)b;
    return va - vb;
}

// --- Exemplo de criação de nó ---
pDArvore criarNoInt(int valor) {
    pDArvore novo = (pDArvore)malloc(sizeof(no));
    int* v = (int*)malloc(sizeof(int));
    *v = valor;
    novo->valor = v;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

// --- Exemplo de uso ---
int main() {
    // Criando uma árvore ABB
    //       5
    //      / \
    //     3   7
    //    / \
    //   2   4
    pDArvore raiz = criarNoInt(5);
    raiz->esq = criarNoInt(3);
    raiz->dir = criarNoInt(7);
    raiz->esq->esq = criarNoInt(2);
    raiz->esq->dir = criarNoInt(4);

    if (isABB(raiz, NULL, NULL, comparaInt))
        printf("A arvore e ABB.\n");
    else
        printf("A arvore NAO e ABB.\n");

    return 0;
}
