/*não precisamos incluir Aluno.h nessa estrutura. Diferentemente da Fila Dinâmica, a Fila de Prioridade 
armazena somente o nome do aluno e sua prioridade.*/

#ifndef FILAPRIORIDADE_H
#define FILAPRIORIDADE_H

#define MAX 100

typedef struct fila_prioridade FilaPrio; // Cria um apelido para struct fila_prioridade, agora ela pode ser referenciada como FilaPrio

FilaPrio* cria_FilaPrio();
void libera_FilaPrio(FilaPrio* fp);
int consulta_FilaPrio(FilaPrio* fp, char* nome);
int insere_FilaPrio(FilaPrio* fp, char *nome, int prio);
int remove_FilaPrio(FilaPrio* fp);
int estaVazia_FilaPrio(FilaPrio* fp);

#endif