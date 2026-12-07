#ifndef EQUIPE_H
#define EQUIPE_H

#include "chamado.h"

typedef struct Equipe {
    char nome[50];
    int tipo;
    int status;
    Chamado *chamado_atual;
    struct Equipe *prox;
} Equipe;

Equipe* criar_equipe(char nome[], int tipo);
int equipe_compativel(int tipo_equipe, int tipo_chamado);
Equipe* inserir_equipe(Equipe *lista, char nome[], int tipo);
Equipe* buscar_equipe(Equipe *lista, char nome[]);
Equipe* mover_equipe_fim(Equipe *lista, Equipe *alvo);
void listar_equipes(Equipe *lista);
void listar_equipes_disponiveis(Equipe *lista);
void listar_equipes_atendimento(Equipe *lista);
void consultar_equipe_da_uc(Equipe *lista, int uc);
void liberar_equipes(Equipe *lista);
void despachar_chamado(Chamado **fila, Equipe *equipes);

#endif