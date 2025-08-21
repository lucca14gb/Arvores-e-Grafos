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

// Inserção na árvore binária de busca (BST)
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

// Função de comparação de inteiros
int comparaInt(int a, int b) {
    return a == b; // retorna 1 se iguais, 0 se diferentes
}

// Função recursiva que verifica se duas árvores são iguais
int iguais(pDArvore arvore1, pDArvore arvore2, int (*fc)(int, int)) {
    // Caso 1: ambas são nulas
    if (arvore1 == NULL && arvore2 == NULL) {
        return 1;
    }

    // Caso 2: uma é nula e a outra não
    if (arvore1 == NULL || arvore2 == NULL) {
        return 0;
    }

    // Caso 3: compara valores da raiz e recursivamente as subárvores
    if (fc(arvore1->valor, arvore2->valor)) {
        return iguais(arvore1->esq, arvore2->esq, fc) &&
               iguais(arvore1->dir, arvore2->dir, fc);
    }

    return 0; // valores diferentes
}

// Função para liberar memória da árvore
void liberar(pDArvore raiz) {
    if (raiz != NULL) {
        liberar(raiz->esq);
        liberar(raiz->dir);
        free(raiz);
    }
}

// Programa principal
int main() {
    pDArvore arv1 = NULL;
    pDArvore arv2 = NULL;

    // Monta primeira árvore
    arv1 = inserir(arv1, 10);
    arv1 = inserir(arv1, 5);
    arv1 = inserir(arv1, 20);

    // Monta segunda árvore
    arv2 = inserir(arv2, 10);
    arv2 = inserir(arv2, 5);
    arv2 = inserir(arv2, 20);

    // Testa igualdade
    if (iguais(arv1, arv2, comparaInt)) {
        printf("As arvores sao iguais\n");
    } else {
        printf("As arvores sao diferentes\n");
    }

    liberar(arv1);
    liberar(arv2);

    return 0;
}
