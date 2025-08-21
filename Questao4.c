#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Define a estrutura do nó de uma árvore binária.
 *
 * @param dado O valor inteiro armazenado no nó.
 * @param esquerda Ponteiro para o filho da esquerda (subárvore esquerda).
 * @param direita Ponteiro para o filho da direita (subárvore direita).
 */
typedef struct DArvore {
    int dado;
    struct DArvore *esquerda;
    struct DArvore *direita;
} DArvore;

/**
 * @brief Define um ponteiro para a estrutura DArvore.
 *
 * Este tipo é usado para manipular a árvore e seus nós.
 */
typedef DArvore *pDArvore;

/**
 * @brief Aloca e inicializa um novo nó da árvore.
 *
 * @param dado O valor a ser armazenado no novo nó.
 * @return Um ponteiro para o nó recém-criado.
 */
pDArvore criarNo(int dado) {
    pDArvore novoNo = (pDArvore)malloc(sizeof(DArvore));
    if (novoNo == NULL) {
        printf("Erro de alocação de memória!\n");
        exit(1);
    }
    novoNo->dado = dado;
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    return novoNo;
}

/**
 * @brief Imprime os elementos da árvore usando o percurso em ordem.
 *
 * O percurso em ordem visita a subárvore esquerda, depois a raiz,
 * e por fim a subárvore direita.
 *
 * @param arvore Ponteiro para a raiz da árvore a ser impressa.
 */
void imprimirEmOrdem(pDArvore arvore) {
    if (arvore != NULL) {
        imprimirEmOrdem(arvore->esquerda);
        printf("%d ", arvore->dado);
        imprimirEmOrdem(arvore->direita);
    }
}

/**
 * @brief Realiza o espelhamento de uma árvore binária.
 *
 * Esta função percorre a árvore recursivamente e, para cada nó,
 * troca suas subárvores esquerda e direita. A lógica usa um percurso
 * pós-ordem para garantir que as subárvores sejam espelhadas antes de
 * trocá-las no nó pai.
 *
 * @param arvore Ponteiro para a raiz da árvore a ser espelhada.
 */
void espelho(pDArvore arvore) {
    // Caso base: se a árvore (ou subárvore) for nula, não há o que fazer.
    if (arvore == NULL) {
        return;
    }

    // Chamada recursiva para as subárvores.
    espelho(arvore->esquerda);
    espelho(arvore->direita);

    // Troca os ponteiros das subárvores esquerda e direita do nó atual.
    pDArvore temp = arvore->esquerda;
    arvore->esquerda = arvore->direita;
    arvore->direita = temp;
}

/**
 * @brief Função principal para demonstrar o espelhamento da árvore.
 */
int main() {
    // Construindo a árvore original:
    //      4
    //     / \
    //    2   5
    //   / \
    //  1   3
    pDArvore raiz = criarNo(4);
    raiz->esquerda = criarNo(2);
    raiz->direita = criarNo(5);
    raiz->esquerda->esquerda = criarNo(1);
    raiz->esquerda->direita = criarNo(3);

    printf("Árvore original (impressa em ordem): ");
    imprimirEmOrdem(raiz);
    printf("\n\n");

    // Espelhando a árvore
    printf("Executando o espelhamento da árvore...\n\n");
    espelho(raiz);

    // A árvore espelhada terá a seguinte estrutura:
    //      4
    //     / \
    //    5   2
    //       / \
    //      3   1
    printf("Árvore espelhada (impressa em ordem): ");
    imprimirEmOrdem(raiz);
    printf("\n");

    // Libera a memória alocada para a árvore (opcional, boa prática)
    // Uma função de liberação adequada seria recursiva também.
    // free(raiz->esquerda->esquerda);
    // free(raiz->esquerda->direita);
    // free(raiz->esquerda);
    // free(raiz->direita);
    // free(raiz);

    return 0;
}