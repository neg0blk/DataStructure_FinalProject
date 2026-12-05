#include <stdio.h>
#include <stdlib.h>
#include "ListaDinEncadDupla.h"

struct elemento {
    struct aluno dados;
    struct elemento *prox;
    struct elemento *ant;
};

Lista* cria_lista() {
    Lista *li = malloc(sizeof(Lista));

    /*
     li é um ponteiro para uma variável do tipo Lista.
    *li representa o início da lista, que inicialmente é NULL.
    */
    if (li == NULL) {
        return NULL;
    }

    *li = NULL;

    return li;
}

int lista_vazia(Lista *li) {
    if (*li == NULL) {
        return 1;
    }
    return 0;
}

int insere_lista_final(Lista* li, struct aluno al) {
    if (li == NULL) {
        return 0;
    }

    struct elemento *novo = malloc(sizeof(struct elemento));

    if (novo == NULL) {
        return 0;
    }

    novo->dados = al;
    novo->prox = NULL;

    if (*li == NULL) {
        novo->ant = NULL;
        *li = novo;
    }
    else {
        struct elemento *aux = *li;

        while (aux->prox != NULL) {
            aux = aux->prox;
        }

        aux->prox = novo;
        novo->ant = aux;
    }

    return 1;
}

int tamanho_lista(Lista* li) {
    if (li == NULL) {
        return 0;
    }
    int cont = 0;
    struct elemento *aux = *li;
    while (aux != NULL) {
        cont++;
        aux = aux->prox;
    }
    return cont;
}

int busca_lista_pos(Lista* li, int pos, struct aluno *al) {
    //Verificamos se os ponteiros são válidos e se a posição não é negativa.
    if (li == NULL || al == NULL || pos < 0) {
        return 0;
    }
    //Começamos pelo primeiro elemento e pela posição zero.
    struct elemento *aux = *li;
    int i = 0;
    //Avançamos até alcançar a posição desejada.
    while (aux != NULL && i < pos) {
        aux = aux->prox;
        i++;
    }
    //Se chegamos ao final da lista antes de encontrar a posição, ela não existe.
    if (aux == NULL) {
        return 0;
    }
    //Copiamos o aluno encontrado para a variável recebida pela função.
    *al = aux->dados;

    return 1;
}

void libera_lista(Lista* li) {
    //verificação se a lista está vazia
    if (li != NULL) {
        struct elemento *aux = *li;
    //enquanto a l
        while (aux != NULL) {
            struct elemento *temp = aux->prox;
            free(aux);
            aux = temp;
        }

        free(li);
    }
}