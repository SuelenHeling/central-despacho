#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chamado.h"

Chamado* criar_chamado(int uc, int tipo, int urgencia) {
    Chamado *novo = (Chamado*) malloc(sizeof(Chamado));
    novo->uc = uc;
    novo->tipo = tipo;
    novo->urgencia = urgencia;
    strcpy(novo->equipe, "Nenhuma");
    novo->status = 0;
    novo->prox = NULL;
    novo->ant = NULL;
    return novo;
}

int calcular_urgencia(int tipo_chamado, int tipo_instalacao) {
    if (tipo_chamado == 1) {
        return 1;
    }
    if (tipo_instalacao == 4) {
        return 2;
    }
    return 3;
}

int existe_chamado_uc(Chamado *fila, int uc) {
    Chamado *atual = fila;
    while (atual != NULL) {
        if (atual->uc == uc) {
            return 1;
        }
        atual = atual->prox;
    }
    return 0;
}

Chamado* inserir_chamado(Chamado *fila, int uc, int tipo, int urgencia) {
    Chamado *novo = criar_chamado(uc, tipo, urgencia);

    if (fila == NULL || urgencia < fila->urgencia) {
        novo->prox = fila;
        return novo;
    }

    Chamado *atual = fila;
    while (atual->prox != NULL && atual->prox->urgencia <= urgencia) {
        atual = atual->prox;
    }

    novo->prox = atual->prox;
    atual->prox = novo;

    return fila;
}

void consultar_proximo_chamado(Chamado *fila) {
    if (fila == NULL) {
        printf("Nenhum chamado pendente.\n");
        return;
    }

    printf("Proximo -> UC: %d | Tipo: %d | Urgencia: %d\n",
           fila->uc, fila->tipo, fila->urgencia);
}

Chamado* remover_chamado_uc(Chamado **fila, int uc) {
    Chamado *atual = *fila;
    Chamado *anterior = NULL;

    while (atual != NULL && atual->uc != uc) {
        anterior = atual;
        atual = atual->prox;
    }

    if (atual == NULL) {
        return NULL;
    }

    if (anterior == NULL) {
        *fila = atual->prox;
    } else {
        anterior->prox = atual->prox;
    }

    atual->prox = NULL;
    return atual;
}

void listar_chamados(Chamado *fila) {
    Chamado *atual = fila;
    while (atual != NULL) {
        printf("UC: %d | Tipo: %d | Urgencia: %d | Equipe: %s | Status: %d\n",
               atual->uc, atual->tipo, atual->urgencia, atual->equipe, atual->status);
        atual = atual->prox;
    }
}

void liberar_chamados(Chamado *fila) {
    Chamado *atual = fila;
    while (atual != NULL) {
        Chamado *prox = atual->prox;
        free(atual);
        atual = prox;
    }
}