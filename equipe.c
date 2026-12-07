#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "equipe.h"

Equipe* criar_equipe(char nome[], int tipo) {
    Equipe *nova = (Equipe*) malloc(sizeof(Equipe));
    strcpy(nova->nome, nome);
    nova->tipo = tipo;
    nova->status = 0;
    nova->chamado_atual = NULL;
    nova->prox = NULL;
    return nova;
}

int equipe_compativel(int tipo_equipe, int tipo_chamado) {
    if (tipo_chamado == 1) {
        return tipo_equipe == 1;
    }
    return tipo_equipe == 2;
}

Equipe* inserir_equipe(Equipe *lista, char nome[], int tipo) {
    Equipe *nova = criar_equipe(nome, tipo);
    if (lista == NULL) {
        return nova;
    }

    Equipe *atual = lista;
    while (atual->prox != NULL) {
        atual = atual->prox;
    }
    atual->prox = nova;
    return lista;
}

Equipe* buscar_equipe(Equipe *lista, char nome[]) {
    Equipe *atual = lista;
    while (atual != NULL) {
        if (strcmp(atual->nome, nome) == 0) {
            return atual;
        }
        atual = atual->prox;
    }
    return NULL;
}

Equipe* mover_equipe_fim(Equipe *lista, Equipe *alvo) {
    if (lista == NULL || alvo == NULL || alvo->prox == NULL) {
        return lista;
    }

    if (lista == alvo) {
        lista = alvo->prox;
    } else {
        Equipe *ant = lista;
        while (ant->prox != NULL && ant->prox != alvo) {
            ant = ant->prox;
        }
        if (ant->prox == alvo) {
            ant->prox = alvo->prox;
        }
    }

    alvo->prox = NULL;
    Equipe *fim = lista;
    while (fim->prox != NULL) {
        fim = fim->prox;
    }
    fim->prox = alvo;
    return lista;
}

void listar_equipes(Equipe *lista) {
    Equipe *atual = lista;
    while (atual != NULL) {
        printf("Equipe: %s | Tipo: %d | Status: %d\n",
               atual->nome, atual->tipo, atual->status);
        atual = atual->prox;
    }
}

void listar_equipes_disponiveis(Equipe *lista) {
    Equipe *atual = lista;
    while (atual != NULL) {
        if (atual->status == 0) {
            printf("Disponivel -> Equipe: %s | Tipo: %d\n", atual->nome, atual->tipo);
        }
        atual = atual->prox;
    }
}

void listar_equipes_atendimento(Equipe *lista) {
    Equipe *atual = lista;
    while (atual != NULL) {
        if (atual->status == 1 && atual->chamado_atual != NULL) {
            printf("Em atendimento -> Equipe: %s | UC: %d | Tipo Chamado: %d\n",
                   atual->nome, atual->chamado_atual->uc, atual->chamado_atual->tipo);
        }
        atual = atual->prox;
    }
}

void consultar_equipe_da_uc(Equipe *lista, int uc) {
    Equipe *atual = lista;
    while (atual != NULL) {
        if (atual->status == 1 && atual->chamado_atual != NULL && atual->chamado_atual->uc == uc) {
            printf("UC %d esta sendo atendida pela equipe %s.\n", uc, atual->nome);
            return;
        }
        atual = atual->prox;
    }
    printf("Nenhuma equipe em atendimento para a UC %d.\n", uc);
}

void liberar_equipes(Equipe *lista) {
    Equipe *atual = lista;
    while (atual != NULL) {
        Equipe *prox = atual->prox;
        if (atual->chamado_atual != NULL) {
            free(atual->chamado_atual);
        }
        free(atual);
        atual = prox;
    }
}

void despachar_chamado(Chamado **fila, Equipe *equipes) {
    Chamado *c = *fila;
    while (c != NULL) {
        Equipe *e = equipes;
        while (e != NULL) {
            if (e->status == 0 && equipe_compativel(e->tipo, c->tipo)) {
                Chamado *removido = remover_chamado_uc(fila, c->uc);
                e->status = 1;
                e->chamado_atual = removido;
                removido->status = 1;
                strcpy(removido->equipe, e->nome);
                printf("Chamado da UC %d despachado para %s.\n", removido->uc, e->nome);
                return;
            }
            e = e->prox;
        }
        c = c->prox;
    }
    printf("Nenhum chamado compativel ou equipe disponivel.\n");
}