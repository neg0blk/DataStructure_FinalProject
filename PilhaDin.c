#include <stdio.h>
#include <stdlib.h>
#include "PilhaDin.h"

struct elemento {
    struct aluno dados;
    struct elemento *prox;
};

Pilha* cria_Pilha(){
    // pilha *pi declara um ponteiro para pilha
    // malloc(sizeof(Pilha))	Reserva memoria para armazenar um ponteiro Pilha.
    Pilha *pi = malloc(sizeof(Pilha));

    // Verifica se a alocação funcionou
    if(pi != NULL) {
        // inicializa o topo da pilha como NULL, indicando que a pilha está vazia
        *pi = NULL;
    }

    return pi;
}

int insere_Pilha(Pilha* pi, struct aluno al) {
    if (pi == NULL) {
    return 0;
    }   
    struct elemento *novo;

    novo = malloc(sizeof(struct elemento));
    if(novo == NULL) {
        return 0;
    }
    // guardar o elemento nos dados novos
    novo->dados = al;
    // ligar o elemento ao topo atual
    novo->prox = *pi;
    // atualizar o topo para o elemento atual
    *pi = novo;
    return 1;
}

int remove_Pilha(Pilha* pi){
    if (pi == NULL || *pi == NULL){
        return 0;
    }
    // variavel de auxilio
    struct elemento *aux;
    // guardar o antigo topo em aux
    aux = *pi;
    // atualizar o topo
    *pi = aux->prox;
    //liberar aux
    free(aux);
    return 1;

}

int Pilha_vazia(Pilha* pi) {
    /*
    Se pi == NULL, não existe uma pilha válida.
    Se *pi == NULL, a pilha existe, mas não possui elementos.
    */
    if (pi == NULL || *pi == NULL) {
        return 1;
    }

    return 0;
}

int acessa_topo_Pilha(Pilha* pi, struct aluno *al){
    if (pi == NULL || *pi == NULL || al == NULL) {
        return 0;
    }
    /*
    *pi: acessa o ponteiro que representa o topo.
    (*pi)->dados: acessa os dados do aluno que está no topo.
    *al: acessa a variável do tipo struct aluno para a qual al aponta.
    =: copia os dados do aluno.
    */
    *al = (*pi)->dados;
    return 1;
}

void libera_Pilha(Pilha* pi) {
    if (pi != NULL) {
        struct elemento *aux;
        aux = *pi;

        while (aux != NULL) {
            struct elemento *temp = aux->prox;

            free(aux);

            aux = temp;
        }

        free(pi);
    }
}