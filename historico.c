#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "historico.h"

void registrar_historico(Chamado **inicio, Chamado **fim, Chamado *c) {
    c->prox = NULL;
    c->ant = *fim;

    if (*fim == NULL) {
        *inicio = c;
        *fim = c;
    } else {
        (*fim)->prox = c;
        *fim = c;
    }
}

void concluir_chamado(Equipe **equipes, char nome_equipe[], Instalacao *raiz, Chamado **hist_ini, Chamado **hist_fim) {
    Equipe *e = buscar_equipe(*equipes, nome_equipe);
    if (e == NULL || e->status != 1 || e->chamado_atual == NULL) {
        printf("Equipe nao encontrada ou sem atendimento ativo.\n");
        return;
    }

    Chamado *c = e->chamado_atual;
    c->status = 2;

    Instalacao *inst = buscar_instalacao(raiz, c->uc);
    if (inst != NULL) {
        inst->status = 1;
    }

    e->chamado_atual = NULL;
    e->status = 0;
    *equipes = mover_equipe_fim(*equipes, e);

    registrar_historico(hist_ini, hist_fim, c);
    printf("Atendimento da %s concluido e registrado no historico.\n", e->nome);
}

void cancelar_chamado(Chamado **fila, int uc, Instalacao *raiz, Chamado **hist_ini, Chamado **hist_fim) {
    Chamado *c = remover_chamado_uc(fila, uc);
    if (c == NULL) {
        printf("Nenhum chamado pendente para a UC %d.\n", uc);
        return;
    }

    c->status = 3;

    Instalacao *inst = buscar_instalacao(raiz, uc);
    if (inst != NULL) {
        inst->status = 1;
    }

    registrar_historico(hist_ini, hist_fim, c);
    printf("Chamado da UC %d cancelado e registrado no historico.\n", uc);
}

void navegar_historico(Chamado *inicio) {
    if (inicio == NULL) {
        printf("Historico vazio.\n");
        return;
    }

    Chamado *pagina = inicio;
    char cmd;

    do {
        printf("\n--- HISTORICO ---\n");
        Chamado *atual = pagina;
        int cont = 0;
        while (atual != NULL && cont < 5) {
            printf("UC: %d | Tipo: %d | Urgencia: %d | Equipe: %s | Status: %d\n",
                   atual->uc, atual->tipo, atual->urgencia, atual->equipe, atual->status);
            atual = atual->prox;
            cont++;
        }

        printf("[n] Proxima | [p] Anterior | [s] Sair: ");
        scanf(" %c", &cmd);

        if (cmd == 'n' && atual != NULL) {
            pagina = atual;
        } else if (cmd == 'p') {
            int passos = 0;
            while (pagina->ant != NULL && passos < 5) {
                pagina = pagina->ant;
                passos++;
            }
        }
    } while (cmd != 's');
}

void historico_por_equipe(Chamado *inicio, char nome_equipe[]) {
    Chamado *atual = inicio;
    while (atual != NULL) {
        if (strcmp(atual->equipe, nome_equipe) == 0) {
            printf("UC: %d | Tipo: %d | Status: %d\n", atual->uc, atual->tipo, atual->status);
        }
        atual = atual->prox;
    }
}

void historico_por_uc(Chamado *inicio, int uc) {
    Chamado *atual = inicio;
    while (atual != NULL) {
        if (atual->uc == uc) {
            printf("Tipo: %d | Equipe: %s | Status: %d\n", atual->tipo, atual->equipe, atual->status);
        }
        atual = atual->prox;
    }
}

void historico_cancelados(Chamado *inicio) {
    Chamado *atual = inicio;
    while (atual != NULL) {
        if (atual->status == 3) {
            printf("UC: %d | Tipo: %d | Urgencia: %d\n", atual->uc, atual->tipo, atual->urgencia);
        }
        atual = atual->prox;
    }
}

void historico_por_tipo(Chamado *inicio, int tipo) {
    Chamado *atual = inicio;
    while (atual != NULL) {
        if (atual->tipo == tipo) {
            printf("UC: %d | Equipe: %s | Status: %d\n", atual->uc, atual->equipe, atual->status);
        }
        atual = atual->prox;
    }
}