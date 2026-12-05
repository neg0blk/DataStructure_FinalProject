#ifndef PILHADIN_H
#define PILHADIN_H
#include "Aluno.h"

typedef struct elemento* Pilha;

Pilha* cria_Pilha();

int insere_Pilha(Pilha* pi, struct aluno al);
int remove_Pilha(Pilha* pi);
int Pilha_vazia(Pilha* pi);
int acessa_topo_Pilha(Pilha* pi, struct aluno *al);
void libera_Pilha(Pilha* pi);
#endif