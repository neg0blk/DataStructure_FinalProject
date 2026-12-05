#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Aluno.h"
#include "Tabela_Hash.h"
#include "ArvoreBinaria.h"
#include "Fila_Din.h"
#include "Fila_Prio.h"
#include "PilhaDin.h"
#include "ListaDinEncadDupla.h"

#define TAM_HASH 11

/* ---------- Funções auxiliares de leitura ---------- */

/* Lê uma linha inteira do teclado, sem o '\n'. Devolve 0 em caso de EOF. */
static int lerLinha(char *buf, int tam) {
    if (fgets(buf, tam, stdin) == NULL)
        return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

/* Mostra msg e lê um inteiro. Devolve 1 se leu, 0 se a entrada for inválida. */
static int lerInt(const char *msg, int *valor) {
    char buf[64];
    printf("%s", msg);
    if (!lerLinha(buf, sizeof(buf)))
        return 0;
    return sscanf(buf, "%d", valor) == 1;
}

/* Mostra msg e lê um float. Devolve 1 se leu, 0 se a entrada for inválida. */
static int lerFloat(const char *msg, float *valor) {
    char buf[64];
    printf("%s", msg);
    if (!lerLinha(buf, sizeof(buf)))
        return 0;
    return sscanf(buf, "%f", valor) == 1;
}

/* ---------- Operações do menu ---------- */

/* 1. Cadastrar aluno */
static void cadastrar_aluno(Hash *ha, ArvBin *arv) {
    struct aluno al, existente;
    char buf[100];

    memset(&al, 0, sizeof(al));

    if (!lerInt("Matricula: ", &al.matricula)) {
        printf("Entrada invalida.\n");
        return;
    }

    printf("Nome: ");
    if (!lerLinha(buf, sizeof(buf))) {
        printf("Entrada invalida.\n");
        return;
    }
    strncpy(al.nome, buf, sizeof(al.nome) - 1);
    al.nome[sizeof(al.nome) - 1] = '\0';

    if (!lerFloat("Nota 1: ", &al.n1) ||
        !lerFloat("Nota 2: ", &al.n2) ||
        !lerFloat("Nota 3: ", &al.n3)) {
        printf("Entrada invalida.\n");
        return;
    }

    if (al.matricula <= 0) {
        printf("Cadastro recusado: a matricula deve ser maior que zero.\n");
        return;
    }

    /* Se a matrícula já existe na tabela hash, recusa */
    if (buscaHash_EnderAberto(ha, al.matricula, &existente)) {
        printf("Cadastro recusado: matricula %d ja existe.\n", al.matricula);
        return;
    }

    if (!insereHash_EnderAberto(ha, al)) {
        printf("Erro: nao foi possivel inserir na tabela hash (tabela cheia?).\n");
        return;
    }

    if (!insere_ArvBin(arv, al.matricula)) {
        printf("Erro: nao foi possivel inserir a matricula na arvore.\n");
        return;
    }

    printf("Aluno %s (matricula %d) cadastrado.\n", al.nome, al.matricula);
}

/* 2. Consultar aluno */
static void consultar_aluno(Hash *ha) {
    int mat;
    struct aluno al;

    if (!lerInt("Matricula: ", &mat)) {
        printf("Entrada invalida.\n");
        return;
    }

    if (buscaHash_EnderAberto(ha, mat, &al)) {
        printf("Matricula: %d\n", al.matricula);
        printf("Nome: %s\n", al.nome);
        printf("Notas: %.2f %.2f %.2f\n", al.n1, al.n2, al.n3);
    } else {
        printf("Aluno nao encontrado.\n");
    }
}

/* 3. Listar matrículas ativas */
static void listar_matriculas(ArvBin *arv) {
    printf("Matriculas ativas: ");
    if (*arv == NULL)
        printf("(nenhuma)");
    else
        emOrdem_ArvBin(arv);
    printf("\n");
}

/* 4. Trancar matrícula (remove da árvore; o aluno continua na hash) */
static void trancar_matricula(ArvBin *arv) {
    int mat;

    if (!lerInt("Matricula: ", &mat)) {
        printf("Entrada invalida.\n");
        return;
    }

    if (remove_ArvBin(arv, mat))
        printf("Matricula %d trancada.\n", mat);
    else
        printf("Matricula %d nao esta ativa.\n", mat);
}

/* 5. Chegada para atendimento */
static void chegada_atendimento(Hash *ha, ArvBin *arv, Fila *fi) {
    int mat;
    struct aluno al;

    if (!lerInt("Matricula: ", &mat)) {
        printf("Entrada invalida.\n");
        return;
    }

    if (!consulta_ArvBin(arv, mat)) {
        printf("Recusado: matricula %d nao esta ativa.\n", mat);
        return;
    }

    if (!buscaHash_EnderAberto(ha, mat, &al)) {
        printf("Erro: aluno nao encontrado na tabela hash.\n");
        return;
    }

    if (insere_Fila(fi, al))
        printf("%s entrou na fila de atendimento.\n", al.nome);
    else
        printf("Erro ao inserir na fila.\n");
}

/* 6. Registrar urgência */
static void registrar_urgencia(Hash *ha, ArvBin *arv, FilaPrio *fp) {
    int mat, prio;
    struct aluno al;

    if (!lerInt("Matricula: ", &mat) ||
        !lerInt("Prioridade (1 a 5): ", &prio)) {
        printf("Entrada invalida.\n");
        return;
    }

    if (!consulta_ArvBin(arv, mat)) {
        printf("Recusado: matricula %d nao esta ativa.\n", mat);
        return;
    }

    if (!buscaHash_EnderAberto(ha, mat, &al)) {
        printf("Erro: aluno nao encontrado na tabela hash.\n");
        return;
    }

    if (insere_FilaPrio(fp, al.nome, prio))
        printf("Urgencia de %s registrada (prioridade %d).\n", al.nome, prio);
    else
        printf("Erro: prioridade invalida (use 1 a 5) ou fila de urgencias cheia.\n");
}

/* 7. Atender próximo */
static void atender_proximo(FilaPrio *fp, Fila *fi, Pilha *pi) {
    char nome[30];
    struct aluno al;

    if (!estaVazia_FilaPrio(fp)) {
        /* Urgência: resolvida no balcão */
        consulta_FilaPrio(fp, nome);
        printf("Atendendo urgencia: %s (resolvida no balcao).\n", nome);
        remove_FilaPrio(fp);
    } else if (consulta_Fila(fi, &al)) {
        /* Fila comum: vai para a pilha de requerimentos */
        remove_Fila(fi);
        if (insere_Pilha(pi, al))
            printf("Atendendo %s: requerimento empilhado.\n", al.nome);
        else
            printf("Erro ao inserir na pilha de requerimentos.\n");
    } else {
        printf("Ninguem aguardando atendimento.\n");
    }
}

/* 8. Despachar requerimento */
static void despachar_requerimento(Pilha *pi, Lista *concluidos) {
    struct aluno al;

    if (!acessa_topo_Pilha(pi, &al)) {
        printf("Nao ha requerimentos aguardando despacho.\n");
        return;
    }

    remove_Pilha(pi);

    if (insere_lista_final(concluidos, al))
        printf("Requerimento de %s despachado.\n", al.nome);
    else
        printf("Erro ao inserir na lista de concluidos.\n");
}

/* 9. Relatório */
static void relatorio(Lista *concluidos) {
    int n = tamanho_lista(concluidos);
    struct aluno al;

    if (n == 0) {
        printf("Nenhum atendimento concluido.\n");
        return;
    }

    printf("Atendimentos concluidos:\n");
    for (int i = 0; i < n; i++) {
        if (busca_lista_pos(concluidos, i, &al))
            printf("%d. %s (matricula %d)\n", i + 1, al.nome, al.matricula);
    }
}

/* ---------- main ---------- */

int main(void) {
    Hash *ha = criaHash(TAM_HASH);
    ArvBin *arv = cria_ArvBin();
    Fila *fi = cria_Fila();
    FilaPrio *fp = cria_FilaPrio();
    Pilha *pi = cria_Pilha();
    Lista *concluidos = cria_lista();

    if (ha == NULL || arv == NULL || fi == NULL ||
        fp == NULL || pi == NULL || concluidos == NULL) {
        printf("Erro ao criar as estruturas.\n");
        liberaHash(ha);
        libera_ArvBin(arv);
        libera_Fila(fi);
        libera_FilaPrio(fp);
        libera_Pilha(pi);
        libera_lista(concluidos);
        return 1;
    }

    int op = -1;

    do {
        printf("\n===== SECRETARIA ACADEMICA =====\n");
        printf("1. Cadastrar aluno\n");
        printf("2. Consultar aluno\n");
        printf("3. Listar matriculas ativas\n");
        printf("4. Trancar matricula\n");
        printf("5. Chegada para atendimento\n");
        printf("6. Registrar urgencia\n");
        printf("7. Atender proximo\n");
        printf("8. Despachar requerimento\n");
        printf("9. Relatorio\n");
        printf("0. Sair\n");

        if (!lerInt("Opcao: ", &op)) {
            if (feof(stdin)) {
                op = 0;
            } else {
                printf("Opcao invalida.\n");
                op = -1;
                continue;
            }
        }

        switch (op) {
            case 1: cadastrar_aluno(ha, arv); break;
            case 2: consultar_aluno(ha); break;
            case 3: listar_matriculas(arv); break;
            case 4: trancar_matricula(arv); break;
            case 5: chegada_atendimento(ha, arv, fi); break;
            case 6: registrar_urgencia(ha, arv, fp); break;
            case 7: atender_proximo(fp, fi, pi); break;
            case 8: despachar_requerimento(pi, concluidos); break;
            case 9: relatorio(concluidos); break;
            case 0: printf("Encerrando...\n"); break;
            default: printf("Opcao invalida.\n");
        }
    } while (op != 0);

    liberaHash(ha);
    libera_ArvBin(arv);
    libera_Fila(fi);
    libera_FilaPrio(fp);
    libera_Pilha(pi);
    libera_lista(concluidos);

    return 0;
}
