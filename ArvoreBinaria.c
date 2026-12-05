#include <stdio.h>
#include <stdlib.h>
#include "ArvoreBinaria.h"

struct NO {
    int valor;
    struct NO *esq;
    struct NO *dir;
};

// Cria uma árvore binária vazia
ArvBin* cria_ArvBin() {
    ArvBin *raiz = malloc(sizeof(ArvBin));

    if (raiz == NULL)
        return NULL;

    *raiz = NULL;

    return raiz;
}

// Insere um valor na árvore
int insere_ArvBin(ArvBin* raiz, int valor) {
    if (raiz == NULL)
        return 0;

    // Se encontrar um espaço vazio, cria o nó
    if (*raiz == NULL) {
        struct NO *novo = malloc(sizeof(struct NO));

        if (novo == NULL)
            return 0;

        novo->valor = valor;
        novo->esq = NULL;
        novo->dir = NULL;

        *raiz = novo;
        return 1;
    }

    // Se for menor, vai para a esquerda
    if (valor < (*raiz)->valor)
        return insere_ArvBin(&((*raiz)->esq), valor);

    // Se for maior, vai para a direita
    if (valor > (*raiz)->valor)
        return insere_ArvBin(&((*raiz)->dir), valor);

    // Valores duplicados não são inseridos
    return 0;
}

// Consulta um valor na árvore
int consulta_ArvBin(ArvBin *raiz, int valor) {
    if (raiz == NULL)
        return 0;

    struct NO *atual = *raiz;

    // Percorre a árvore até encontrar o valor ou NULL
    while (atual != NULL) {
        if (valor == atual->valor)
            return 1;

        if (valor < atual->valor)
            atual = atual->esq;
        else
            atual = atual->dir;
    }

    return 0;
}

// Exibe a árvore em ordem crescente
void emOrdem_ArvBin(ArvBin *raiz) {
    if (raiz == NULL || *raiz == NULL)
        return;

    // Percorre esquerda, raiz e direita
    emOrdem_ArvBin(&((*raiz)->esq));

    printf("%d ", (*raiz)->valor);

    emOrdem_ArvBin(&((*raiz)->dir));
}

// Remove um valor da árvore
int remove_ArvBin(ArvBin *raiz, int valor) {
    if (raiz == NULL || *raiz == NULL)
        return 0;

    // Procura o valor na subárvore esquerda
    if (valor < (*raiz)->valor)
        return remove_ArvBin(&((*raiz)->esq), valor);

    // Procura o valor na subárvore direita
    if (valor > (*raiz)->valor)
        return remove_ArvBin(&((*raiz)->dir), valor);

    // Valor encontrado
    struct NO *aux = *raiz;

    // Caso 1: nó sem filhos
    if (aux->esq == NULL && aux->dir == NULL) {
        *raiz = NULL;
        free(aux);
        return 1;
    }

    // Caso 2: nó com somente filho direito
    if (aux->esq == NULL) {
        *raiz = aux->dir;
        free(aux);
        return 1;
    }

    // Caso 3: nó com somente filho esquerdo
    if (aux->dir == NULL) {
        *raiz = aux->esq;
        free(aux);
        return 1;
    }

    // Caso 4: nó com dois filhos
    // Busca o menor valor da subárvore direita
    struct NO *sucessor = aux->dir;

    while (sucessor->esq != NULL)
        sucessor = sucessor->esq;

    // Substitui o valor do nó pelo sucessor
    aux->valor = sucessor->valor;

    // Remove o sucessor de sua posição original
    return remove_ArvBin(&(aux->dir), sucessor->valor);
}

// Libera os nós da árvore (função auxiliar, só usada neste arquivo)
static void libera_NO(struct NO *no) {
    if (no == NULL)
        return;

    libera_NO(no->esq);   // libera a subárvore esquerda
    libera_NO(no->dir);   // libera a subárvore direita
    free(no);             // libera o nó atual
}

// Libera toda a árvore
void libera_ArvBin(ArvBin *raiz) {
    if (raiz != NULL) {
        libera_NO(*raiz);   // libera todos os nós
        free(raiz);         // libera a "caixinha" da raiz (uma única vez)
    }
}
