#ifndef HISTORICO_H
#define HISTORICO_H

#include "instalacao.h"
#include "chamado.h"
#include "equipe.h"

void registrar_historico(Chamado **inicio, Chamado **fim, Chamado *c);
void concluir_chamado(Equipe **equipes, char nome_equipe[], Instalacao *raiz, Chamado **hist_ini, Chamado **hist_fim);
void cancelar_chamado(Chamado **fila, int uc, Instalacao *raiz, Chamado **hist_ini, Chamado **hist_fim);
void navegar_historico(Chamado *inicio);
void historico_por_equipe(Chamado *inicio, char nome_equipe[]);
void historico_por_uc(Chamado *inicio, int uc);
void historico_cancelados(Chamado *inicio);
void historico_por_tipo(Chamado *inicio, int tipo);

#endif