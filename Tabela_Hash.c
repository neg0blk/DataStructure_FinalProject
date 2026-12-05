#include <stdio.h>
#include <stdlib.h>
#include "Tabela_Hash.h"

/* Esse bloco define a struct hash, com os campos de qtd, tam e struct aluno *itens, que representam 
a quantidade de elementos na tabela hash, o tamanho da tabela 
e um ponteiro para os itens da tabela hash, respectivamente. */

struct hash {
    int qtd;
    int tam;
    struct aluno *itens; // Ponteiro para os itens da tabela hash, que são do tipo struct aluno.    
};

/* A função criaHash é responsável por criar uma nova tabela hash com o tamanho especificado.
Primeiro ela aloca memória para a estrutura Hash e verifica se a alocação foi bem-sucedida (1).
Depois ela inicializa o campo tam com o tamanho fornecido (2), o campo qtd com zero (3) e, por fim, 
no campo itens guarda o vetor de alunos, alocado com calloc para ter espaço para "tamanho" elementos 
do tipo struct aluno (4). O calloc já deixa toda a memória zerada, e isso faz todas as posições da tabela 
começarem vazias, já que uma posição vazia é marcada por matrícula igual a zero. */

Hash* criaHash(int tamanho) {

    //(1)
    Hash *ha = (Hash*) malloc(sizeof(Hash));
    if (ha == NULL) {
        return NULL;
    }

    ha->tam = tamanho; // (2)
    ha->qtd = 0; // (3)
    ha->itens = (struct aluno*) calloc(tamanho, sizeof(struct aluno)); // (4)

    /* Verifica se a alocação de memória para os itens da tabela hash foi bem-sucedida. 
    Se não, libera a memória alocada para a estrutura Hash e retorna NULL. */ 
    if (ha->itens == NULL) {
        free(ha);
        return NULL;
    }
 
    return ha; // Retorna o ponteiro para a tabela hash recém-criada.
}

/* A função liberaHash é responsável por liberar a memória alocada para a tabela hash. O que ela faz é
comparar o conteúdo do ponteiro que aponta para a tabela hash e, se não for NULL (1), libera a memória 
alocada para os itens (2) e para a própria tabela hash (3). */

void liberaHash(Hash* ha) {

    //(1)
    if (ha != NULL) {
        free(ha->itens); //(2)
        free(ha); //(3)
    }
}

/* A função insereHash_EnderAberto é responsável por inserir um aluno na tabela hash usando sondagem linear.
Ela verifica se a tabela e o aluno são válidos (1), verifica se a tabela está cheia (2), se sim retorna 0
e a inserção falha. Depois das verificações ela usa a função hash para calcular a posição na tabela (3). */

int insereHash_EnderAberto(Hash* ha, struct aluno al) {

    // (1)
    if (ha == NULL || al.matricula <= 0) {
        return 0;
    }

    // (2)
    if (ha->qtd == ha->tam) {
        return 0;
    }

    //(3)
    int pos = al.matricula % ha->tam;

    /* Dentro do while, que continua enquanto a posição calculada estiver ocupada (ou seja, a matrícula
    não for zero) (1), realiza sondagem linear (avança para a posição seguinte, com pos = (pos + 1) % tam,
    voltando ao início ao passar do fim do vetor) para encontrar a próxima posição disponível (3). Se no meio
    do caminho achar uma posição em que a matrícula seja igual à que está sendo inserida, a função retorna 0 (2).
    Quando o laço termina, a posição atual está disponível, então o aluno é inserido ali (4) e a quantidade de
    elementos na tabela hash é incrementada (5). Se nenhuma posição estiver disponível (tabela cheia, qtd == tam),
    a função retorna 0 antes mesmo de entrar no while, para o laço não rodar para sempre. */

    while (ha->itens[pos].matricula != 0) { //(1)

        if (ha->itens[pos].matricula == al.matricula) { //(2)
            return 0;
        }

        pos = (pos + 1) % ha->tam;//(3)
    }
 
    ha->itens[pos] = al; //(4)
    ha->qtd++; //(5)

    return 1; 
}

/* A função buscaHash_EnderAberto é responsável por buscar um aluno na tabela hash usando sondagem linear. Ela
verifica se a tabela, o ponteiro e a matricula são válidos (1), se tabela ou ponteiro forem nulos retorna 0 por
que não tem o que buscar, e se a matricula for inválida também retorna 0. Depois calcula a posição inicial na 
tabela hash (2) e inicia a busca (3), dentro da busca (while) que ocorre enquanto a posição calculada estiver 
ocupada, o que acontece é que o if verifica se a posição atual é igual a matricula que a busca quer (4), se for ele
copia os dados da posição atual para o ponteiro al e retorna 1 indicando sucesso na busca (5), se não for a busca
avança para a próxima posição dentro da tabela usando a função hash (6) e por fim se a posição atual e o 
inicio forem iguais, entende-se que a busca percorreu toda a tabela hash sem encontrar o aluno, então usa break para
sair do loop eretorna 0 indicando falha na busca. */ 

int buscaHash_EnderAberto(Hash* ha, int mat, struct aluno* al) {

    //(1)
    if (ha == NULL || al == NULL || mat <= 0) {
        return 0;
    }

    //(2)
    int pos = mat % ha->tam;
    int inicio = pos;

    //(3)    
    while (ha->itens[pos].matricula != 0) {

        if (ha->itens[pos].matricula == mat) { //(4)
            *al = ha->itens[pos]; //(5)
            return 1;
        }

        pos = (pos + 1) % ha->tam; //(6)

        if (pos == inicio) {
            break;
        }
    }

    return 0;
}