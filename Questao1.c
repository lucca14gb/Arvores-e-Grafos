#include <stdio.h>
#include <stdlib.h>

// estrutra do nó
typedef struct no {
    int valor;
    struct no *esq, *dir;
} No;

typedef No* pDArvore;

// função para criar um novo nó
pDArvore criarNo(int valor){
    pDArvore novo = (pDArvore)malloc(sizeof(No));
    novo->valor = valor;
    novo->esq   = NULL;
    novo->dir   = NULL;
    return novo;
}

// inserção em árvore binária de busca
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

// funão recusiva para contar nós internos
int quantidadeNohsInternos(pDArvore arvore){
    if(arvore == NULL) return 0;

    // se for folha(se filhos), nao conta
    if(arvore->esq == NULL && arvore->dir == NULL) return 0;

    // caso contrário, é no interno
    return 1 + quantidadeNohsInternos(arvore->esq) + quantidadeNohsInternos(arvore->dir);
}

void liberar(pDArvore raiz){
    if(raiz != NULL){
        liberar(raiz->esq);
        liberar(raiz->dir);
        free(raiz);
    }
}


int main(){
    pDArvore raiz = NULL;

    // inserindo valoes na árvore
    raiz = inserir(raiz, 10);
    raiz = inserir(raiz, 5);
    raiz = inserir(raiz, 20);
    raiz = inserir(raiz, 3);
    raiz = inserir(raiz, 7);


    int internos = quantidadeNohsInternos(raiz);
    printf("Quantidade de nos internos = %d\n", internos);

    liberar(raiz);

    return 0;

}
