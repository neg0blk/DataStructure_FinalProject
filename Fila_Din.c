#include <stdio.h>
#include <stdlib.h>
#include "Fila_Din.h"

/* Esse bloco mostra a definição das estruturas para manipulação da fila dinâmica: struct elemento (1) e struct fila (2).
Struct elemento define um nó da fila, contendo os dados do aluno e um ponteiro para o próximo nó.
Struct fila define a fila em si, contendo ponteiros para o primeiro e último nós. */

//(1)
struct elemento{
    struct aluno dados;
    struct elemento *prox;
};

//(2)
struct fila{
    struct elemento *inicio;
    struct elemento *fim;
};

/* Esse bloco mostra a definição da função cria_fila, que serve para criar uma nova fila dinâmica. O que
ela faz é alocar memória para a estrutura da fila e inicializar os ponteiros. Primeiro ela declara a
função sem parâmetros e garante que o resultado é um ponteiro para a estrutura da fila (Fila*), depois
aloca a memória para a estrutura da fila (os ponteiros de incio e fim) usando malloc, depois disso
verifica se a alocação foi bem-sucedida comparando os ponteiros com NULL, e por fim retorna um ponteiro para a fila criada */

Fila* cria_Fila() {
    Fila *fi = (Fila*) malloc(sizeof(Fila));

    if (fi != NULL) {
        fi->inicio = NULL;
        fi->fim = NULL;
    }

    return fi;
}

/* Esse bloco mostra a definição da função Fila_vazia, que serve para verificar se uma fila dinâmica está
vazia. O que ela faz é testar se a fila não existe ou se não possui nenhum elemento, e devolver um valor
que indica o resultado. Primeiro, ela declara a função recebendo como parâmetro um ponteiro para a fila
(Fila*) e garante que o resultado é um inteiro. Depois, verifica se o ponteiro da fila é NULL ou se o
ponteiro de início da fila é NULL, o que significa que não há elementos. Se uma dessas condições for
verdadeira, retorna 1, indicando que a fila está vazia. Por fim, caso contrário, retorna 0, indicando
que a fila possui pelo menos um elemento. */

int Fila_vazia(Fila* fi){
    if(fi == NULL || fi->inicio == NULL)
        return 1;
    return 0;
}


/* Esse bloco mostra a definição da função insere_Fila, que serve para inserir um aluno no final de uma
fila dinâmica. O que ela faz é alocar um novo elemento, copiar os dados do aluno para ele e encaixá-lo
no fim da fila. Primeiro, ela declara a função recebendo um ponteiro para a fila (Fila*) e um aluno
(struct aluno) e garante que o resultado é um inteiro. Depois, verifica se o ponteiro da fila é NULL e,
se for, retorna 0, indicando falha. Em seguida, aloca memória para um novo elemento usando malloc e
verifica se a alocação foi bem-sucedida comparando o ponteiro com NULL, retornando 0 em caso de falha.
Depois disso, copia os dados do aluno para o novo elemento e define o ponteiro prox como NULL, já que
ele será o último da fila. Então, verifica se a fila está vazia (fim igual a NULL): se estiver, o novo
elemento passa a ser também o início da fila; caso contrário, o antigo último elemento passa a apontar
para o novo. Por fim, atualiza o ponteiro fim para apontar para o novo elemento e retorna 1, indicando
que a inserção foi bem-sucedida. */

int insere_Fila(Fila* fi, struct aluno al) {
    if (fi == NULL)
        return 0;

    struct elemento *novo;

    novo = (struct elemento*) malloc(sizeof(struct elemento));

    if (novo == NULL)
        return 0;

    novo->dados = al;
    novo->prox = NULL;

    if (fi->fim == NULL) {
        fi->inicio = novo;
    } else {
        fi->fim->prox = novo;
    }

    fi->fim = novo;

    return 1;
}

/* Esse bloco mostra a definição da função consulta_Fila, que serve para consultar o aluno que está no
início de uma fila dinâmica, sem removê-lo. O que ela faz é copiar os dados do primeiro elemento para
uma variável fornecida por quem chamou a função. Primeiro, ela declara a função recebendo um ponteiro
para a fila (Fila*) e um ponteiro para um aluno (struct aluno *) e garante que o resultado é um inteiro.
Depois, verifica se a fila é NULL ou se está vazia, retornando 0 em caso afirmativo, indicando falha na
consulta. Em seguida, copia os dados do primeiro elemento da fila para a variável apontada por al. Por
fim, retorna 1, indicando que a consulta foi bem-sucedida. */

int consulta_Fila(Fila* fi, struct aluno *al) {
    if (fi == NULL || Fila_vazia(fi))
        return 0;

    *al = fi->inicio->dados;

    return 1;
}

/* Esse bloco mostra a definição da função remove_Fila, que serve para remover o primeiro aluno de uma
fila dinâmica. O que ela faz é desligar o primeiro elemento da fila e liberar a memória que ele ocupava.
Primeiro, ela declara a função recebendo um ponteiro para a fila (Fila*) e garante que o resultado é um
inteiro. Depois, verifica se a fila é NULL ou se está vazia, retornando 0 em caso afirmativo, indicando
falha na remoção. Em seguida, guarda o endereço do primeiro elemento em um ponteiro auxiliar, para não
perdê-lo, e atualiza o início da fila para apontar para o segundo elemento. Então, verifica se o início
passou a ser NULL: se for, a fila ficou vazia, e o ponteiro fim também é atualizado para NULL. Por fim,
libera a memória do elemento removido com free e retorna 1, indicando que a remoção foi bem-sucedida. */

int remove_Fila(Fila* fi) {
    if (fi == NULL || Fila_vazia(fi))
        return 0;

    struct elemento *aux = fi->inicio;

    fi->inicio = fi->inicio->prox;

    if (fi->inicio == NULL)
        fi->fim = NULL;

    free(aux);

    return 1;
}

/* Esse bloco mostra a definição da função libera_Fila, que serve para destruir uma fila dinâmica e
devolver toda a memória usada por ela ao sistema. O que ela faz é remover todos os elementos da fila
um a um e, por último, liberar a própria estrutura da fila. Primeiro, ela declara a função recebendo um
ponteiro para a fila (Fila*) e sem retorno (void). Depois, verifica se o ponteiro da fila é diferente de
NULL, para não liberar uma fila que não existe. Em seguida, repete um laço enquanto o início da fila não
for NULL: a cada volta, guarda o primeiro elemento em um ponteiro auxiliar, avança o início para o
próximo elemento e libera o elemento guardado com free. Por fim, quando não restam elementos, libera a
estrutura da fila com free. */

void libera_Fila(Fila* fi) {
    if (fi != NULL) {
        struct elemento *aux;

        while (fi->inicio != NULL) {
            aux = fi->inicio;
            fi->inicio = fi->inicio->prox;
            free(aux);
        }

        free(fi);
    }
}