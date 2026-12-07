#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "instalacao.h"
#include "chamado.h"
#include "equipe.h"
#include "historico.h"

int main() {
    Instalacao *raiz = NULL;
    Chamado *fila = NULL;
    Equipe *equipes = NULL;
    Chamado *hist_ini = NULL;
    Chamado *hist_fim = NULL;
    int opcao, sub;

    do {
        printf("\n=== CENTRAL DE DESPACHO ===\n");
        printf("1. Instalacoes\n");
        printf("2. Chamados\n");
        printf("3. Equipes e Despacho\n");
        printf("4. Historico\n");
        printf("0. Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            printf("\n--- INSTALACOES ---\n");
            printf("1. Cadastrar | 2. Atualizar | 3. Remover | 4. Buscar por UC\n");
            printf("5. Listar todas | 6. Listar sem energia | 7. Contar sem energia | 8. Listar por tipo\n");
            printf("Subopcao: ");
            scanf("%d", &sub);

            if (sub == 1) {
                int uc, tipo, status;
                char nome[50];
                printf("UC: ");
                scanf("%d", &uc);
                if (buscar_instalacao(raiz, uc) != NULL) {
                    printf("UC ja cadastrada.\n");
                } else {
                    printf("Titular: ");
                    scanf(" %49[^\n]", nome);
                    printf("Tipo (1-Res, 2-Com, 3-Ind, 4-Essencial): ");
                    scanf("%d", &tipo);
                    printf("Status (1-Com energia, 0-Sem energia): ");
                    scanf("%d", &status);
                    raiz = inserir_instalacao(raiz, uc, nome, tipo, status);
                }
            } else if (sub == 2) {
                int uc, tipo, status;
                char nome[50];
                printf("UC para atualizar: ");
                scanf("%d", &uc);
                printf("Novo titular: ");
                scanf(" %49[^\n]", nome);
                printf("Novo tipo (1-Res, 2-Com, 3-Ind, 4-Essencial): ");
                scanf("%d", &tipo);
                printf("Novo status (1-Com energia, 0-Sem energia): ");
                scanf("%d", &status);
                if (!atualizar_instalacao(raiz, uc, nome, tipo, status)) {
                    printf("Instalacao nao encontrada.\n");
                }
            } else if (sub == 3) {
                int uc;
                printf("UC para remover: ");
                scanf("%d", &uc);
                raiz = remover_instalacao(raiz, uc);
            } else if (sub == 4) {
                int uc;
                printf("UC: ");
                scanf("%d", &uc);
                Instalacao *achou = buscar_instalacao(raiz, uc);
                if (achou != NULL) {
                    printf("UC: %d | Titular: %s | Tipo: %d | Status: %d\n",
                           achou->uc, achou->nome_titular, achou->tipo, achou->status);
                } else {
                    printf("Instalacao nao encontrada.\n");
                }
            } else if (sub == 5) {
                listar_instalacoes(raiz);
            } else if (sub == 6) {
                listar_sem_energia(raiz);
            } else if (sub == 7) {
                printf("Total sem energia: %d\n", contar_sem_energia(raiz));
            } else if (sub == 8) {
                int tipo;
                printf("Tipo (1-Res, 2-Com, 3-Ind, 4-Essencial): ");
                scanf("%d", &tipo);
                listar_por_tipo(raiz, tipo);
            }

        } else if (opcao == 2) {
            printf("\n--- CHAMADOS ---\n");
            printf("1. Abrir chamado | 2. Cancelar chamado | 3. Consultar proximo | 4. Listar pendentes\n");
            printf("Subopcao: ");
            scanf("%d", &sub);

            if (sub == 1) {
                int uc, tipo;
                printf("UC do chamado: ");
                scanf("%d", &uc);
                Instalacao *inst = buscar_instalacao(raiz, uc);
                if (inst == NULL) {
                    printf("UC nao cadastrada.\n");
                } else if (existe_chamado_uc(fila, uc) || inst->status == 0) {
                    printf("Ja existe um chamado aberto ou atendimento ativo para esta UC.\n");
                } else {
                    printf("Tipo (1-Fio caido, 2-Poste, 3-Transformador, 4-Falta de energia): ");
                    scanf("%d", &tipo);
                    int urgencia = calcular_urgencia(tipo, inst->tipo);
                    inst->status = 0;
                    fila = inserir_chamado(fila, uc, tipo, urgencia);
                    printf("Chamado aberto com urgencia %d.\n", urgencia);
                }
            } else if (sub == 2) {
                int uc;
                printf("UC do chamado para cancelar: ");
                scanf("%d", &uc);
                cancelar_chamado(&fila, uc, raiz, &hist_ini, &hist_fim);
            } else if (sub == 3) {
                consultar_proximo_chamado(fila);
            } else if (sub == 4) {
                listar_chamados(fila);
            }

        } else if (opcao == 3) {
            printf("\n--- EQUIPES E DESPACHO ---\n");
            printf("1. Cadastrar equipe | 2. Listar todas | 3. Disponiveis | 4. Em atendimento\n");
            printf("5. Buscar por nome | 6. Equipe de uma UC | 7. Despachar | 8. Concluir atendimento\n");
            printf("Subopcao: ");
            scanf("%d", &sub);

            if (sub == 1) {
                int tipo;
                char nome[50];
                printf("Nome da equipe: ");
                scanf(" %49[^\n]", nome);
                if (buscar_equipe(equipes, nome) != NULL) {
                    printf("Equipe ja cadastrada.\n");
                } else {
                    printf("Tipo (1-Linha viva, 2-Rede): ");
                    scanf("%d", &tipo);
                    equipes = inserir_equipe(equipes, nome, tipo);
                }
            } else if (sub == 2) {
                listar_equipes(equipes);
            } else if (sub == 3) {
                listar_equipes_disponiveis(equipes);
            } else if (sub == 4) {
                listar_equipes_atendimento(equipes);
            } else if (sub == 5) {
                char nome[50];
                printf("Nome da equipe: ");
                scanf(" %49[^\n]", nome);
                Equipe *e = buscar_equipe(equipes, nome);
                if (e != NULL) {
                    printf("Equipe: %s | Tipo: %d | Status: %d\n", e->nome, e->tipo, e->status);
                } else {
                    printf("Equipe nao encontrada.\n");
                }
            } else if (sub == 6) {
                int uc;
                printf("UC: ");
                scanf("%d", &uc);
                consultar_equipe_da_uc(equipes, uc);
            } else if (sub == 7) {
                despachar_chamado(&fila, equipes);
            } else if (sub == 8) {
                char nome[50];
                printf("Nome da equipe: ");
                scanf(" %49[^\n]", nome);
                concluir_chamado(&equipes, nome, raiz, &hist_ini, &hist_fim);
            }

        } else if (opcao == 4) {
            printf("\n--- HISTORICO ---\n");
            printf("1. Navegar (5 por pagina) | 2. Por equipe | 3. Por UC | 4. Cancelados | 5. Por tipo\n");
            printf("Subopcao: ");
            scanf("%d", &sub);

            if (sub == 1) {
                navegar_historico(hist_ini);
            } else if (sub == 2) {
                char nome[50];
                printf("Nome da equipe: ");
                scanf(" %49[^\n]", nome);
                historico_por_equipe(hist_ini, nome);
            } else if (sub == 3) {
                int uc;
                printf("UC: ");
                scanf("%d", &uc);
                historico_por_uc(hist_ini, uc);
            } else if (sub == 4) {
                historico_cancelados(hist_ini);
            } else if (sub == 5) {
                int tipo;
                printf("Tipo (1-Fio caido, 2-Poste, 3-Transformador, 4-Falta de energia): ");
                scanf("%d", &tipo);
                historico_por_tipo(hist_ini, tipo);
            }
        }
    } while (opcao != 0);

    liberar_arvore(raiz);
    liberar_chamados(fila);
    liberar_equipes(equipes);
    liberar_chamados(hist_ini);

    return 0;
}