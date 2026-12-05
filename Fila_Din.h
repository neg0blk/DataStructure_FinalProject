// esse bloco mostra a declaração das funções para manipulação da fila dinâmica

#ifndef FILADIN_H 
#define FILADIN_H 

#include "Aluno.h" // Inclui o cabeçalho Aluno.h, que contém a definição da struct aluno, para que a fila dinâmica possa armazenar alunos.

typedef struct fila Fila;

Fila* cria_Fila();
void libera_Fila(Fila* fi); 
int consulta_Fila(Fila* fi, struct aluno *al);
int insere_Fila(Fila* fi, struct aluno al);
int remove_Fila(Fila* fi); 
int Fila_vazia(Fila* fi);

#endif