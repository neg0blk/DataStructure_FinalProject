//
// Created by jv161 on 26/11/2026.
//

#ifndef EDD_ARVOREBINARIA_H
#define EDD_ARVOREBINARIA_H

#include "Aluno.h"
typedef struct NO* ArvBin;

ArvBin* cria_ArvBin();
void libera_ArvBin(ArvBin *raiz);
int insere_ArvBin(ArvBin* raiz, int valor);
int remove_ArvBin(ArvBin* raiz, int valor);
int consulta_ArvBin(ArvBin *raiz, int valor);
void emOrdem_ArvBin(ArvBin *raiz);

#endif //EDD_ARVOREBINARIA_H