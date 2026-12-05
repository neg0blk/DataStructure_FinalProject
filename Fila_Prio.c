
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fila_Prio.h"

/*esse bloco define a struct elemento, que representa um elemento da fila de prioridade, com os campos nome e prioridade. */

struct elemento {
    char nome[30];
    int prioridade;
};

/*esse bloco define a struct fila_prioridade, que representa a fila de prioridade, com os campos dados e qtd. */
struct fila_prioridade {
    struct elemento dados[MAX];
    int qtd;
};

/* Esse bloco mostra a definição da função cria_FilaPrio, que serve para criar uma nova fila de
prioridade. O que ela faz é alocar memória para a estrutura da fila e inicializar a quantidade de
elementos. Primeiro, ela declara a função sem parâmetros e garante que o resultado é um ponteiro para
a estrutura da fila de prioridade (FilaPrio*). Depois, aloca a memória para a estrutura usando malloc
e verifica se a alocação foi bem-sucedida comparando o ponteiro com NULL. Se foi, inicializa o campo
qtd com 0, indicando que a fila está vazia. Por fim, retorna um ponteiro para a fila criada. */

FilaPrio* cria_FilaPrio() {
    FilaPrio *fp = (FilaPrio*) malloc(sizeof(FilaPrio));

    if (fp != NULL) {
        fp->qtd = 0;
    }

    return fp;
}

/* Esse bloco mostra a definição da função estaVazia_FilaPrio, que serve para verificar se uma fila de
prioridade está vazia. O que ela faz é testar se a fila não existe ou se não possui nenhum elemento, e
devolver um valor que indica o resultado. Primeiro, ela declara a função recebendo como parâmetro um
ponteiro para a fila de prioridade (FilaPrio*) e garante que o resultado é um inteiro. Depois, verifica
se o ponteiro da fila é NULL ou se o campo qtd é igual a 0, o que significa que não há elementos. Se uma
dessas condições for verdadeira, retorna 1, indicando que a fila está vazia. Por fim, caso contrário,
retorna 0, indicando que a fila possui pelo menos um elemento. */

int estaVazia_FilaPrio(FilaPrio* fp) {
    if (fp == NULL || fp->qtd == 0)
        return 1;

    return 0;
}

/* Esse bloco mostra a definição da função insere_FilaPrio, que serve para inserir um elemento (nome e
prioridade) em uma fila de prioridade, mantendo o vetor sempre ordenado. O que ela faz é validar os
dados recebidos, abrir espaço deslocando os elementos de menor prioridade para a direita e gravar o novo
elemento na posição correta. Primeiro, ela declara a função recebendo um ponteiro para a fila
(FilaPrio*), um nome (char *) e uma prioridade (int) e garante que o resultado é um inteiro. Depois,
verifica se a fila ou o nome são NULL, se a fila já está cheia (qtd igual a MAX) e se a prioridade está
fora do intervalo de 1 a 5, retornando 0 em qualquer um desses casos, indicando falha na inserção. Em
seguida, define i como a posição do último elemento e, enquanto i for válido e a prioridade do elemento
em i for menor que a nova, copia esse elemento uma posição à frente e recua i. Quando o laço termina,
a posição i + 1 é o lugar certo do novo elemento, então copia o nome com strcpy e grava a prioridade
nessa posição. Por fim, incrementa qtd e retorna 1, indicando que a inserção foi bem-sucedida. */

int insere_FilaPrio(FilaPrio* fp, char *nome, int prio) {
    if (fp == NULL || nome == NULL)
        return 0;

    if (fp->qtd == MAX)
        return 0;

    if (prio < 1 || prio > 5)
        return 0;

    int i = fp->qtd - 1;

    while (i >= 0 && fp->dados[i].prioridade < prio) {
        fp->dados[i + 1] = fp->dados[i];
        i--;
    }

    strcpy(fp->dados[i + 1].nome, nome);
    fp->dados[i + 1].prioridade = prio;

    fp->qtd++;

    return 1;
}

/* Esse bloco mostra a definição da função consulta_FilaPrio, que serve para consultar o elemento de
maior prioridade de uma fila de prioridade, sem removê-lo. O que ela faz é copiar o nome do primeiro
elemento do vetor para uma variável fornecida por quem chamou a função. Primeiro, ela declara a função
recebendo um ponteiro para a fila (FilaPrio*) e um ponteiro para um texto (char *) onde o resultado será
gravado, e garante que o resultado é um inteiro. Depois, verifica se a fila ou o nome são NULL ou se a
fila está vazia (qtd igual a 0), retornando 0 em qualquer um desses casos, indicando falha na consulta.
Em seguida, copia o nome do elemento da posição 0, que é o de maior prioridade, para a variável nome
usando strcpy. Por fim, retorna 1, indicando que a consulta foi bem-sucedida. */

int consulta_FilaPrio(FilaPrio* fp, char* nome) {
    if (fp == NULL || nome == NULL || fp->qtd == 0)
        return 0;

    strcpy(nome, fp->dados[0].nome);

    return 1;
}

/* Esse bloco mostra a definição da função remove_FilaPrio, que serve para remover o elemento de maior
prioridade de uma fila de prioridade. O que ela faz é descartar o primeiro elemento do vetor, deslocando
todos os outros uma posição para a esquerda. Primeiro, ela declara a função recebendo um ponteiro para a
fila (FilaPrio*) e garante que o resultado é um inteiro. Depois, verifica se a fila é NULL ou se está
vazia (qtd igual a 0), retornando 0 em caso afirmativo, indicando falha na remoção. Em seguida, percorre
o vetor da posição 0 até a penúltima e, a cada volta, copia o elemento da posição seguinte para a posição
atual, o que sobrescreve o primeiro elemento e fecha o espaço deixado por ele. Então, decrementa qtd, já
que a fila passou a ter um elemento a menos. Por fim, retorna 1, indicando que a remoção foi
bem-sucedida. */

int remove_FilaPrio(FilaPrio* fp) {
    if (fp == NULL || fp->qtd == 0)
        return 0;

    for (int i = 0; i < fp->qtd - 1; i++) {
        fp->dados[i] = fp->dados[i + 1];
    }

    fp->qtd--;

    return 1;
}

/* Esse bloco mostra a definição da função libera_FilaPrio, que serve para destruir uma fila de
prioridade e devolver a memória usada por ela ao sistema. O que ela faz é liberar a estrutura da fila
alocada com malloc. Primeiro, ela declara a função recebendo um ponteiro para a fila (FilaPrio*) e sem
retorno (void). Depois, verifica se o ponteiro da fila é diferente de NULL, para não tentar liberar uma
fila que não existe. Por fim, libera a memória da estrutura com free. */

void libera_FilaPrio(FilaPrio* fp) {
    if (fp != NULL) {
        free(fp);
    }
}

