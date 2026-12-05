//Esse bloco mostra a declaração das funções para manipulação da tabela hash 

#ifndef TABELAHASH_H 
#define TABELAHASH_H 

#include "Aluno.h" // Inclui o cabeçalho Aluno.h, que contém a definição da struct aluno, para que a tabela hash possa armazenar alunos.

typedef struct hash Hash; // Cria um apelido para struct hash, agora ela pode ser referenciada como Hash
Hash* criaHash(int tamanho); 
void liberaHash(Hash* ha); 
int insereHash_EnderAberto(Hash* ha, struct aluno al); 
int buscaHash_EnderAberto(Hash* ha, int mat, struct aluno* al);

#endif