#ifndef CHAMADO_H
#define CHAMADO_H

typedef struct Chamado {
    int uc;
    int tipo;
    int urgencia;
    char equipe[50];
    int status;
    struct Chamado *prox;
    struct Chamado *ant;
} Chamado;

Chamado* criar_chamado(int uc, int tipo, int urgencia);
int calcular_urgencia(int tipo_chamado, int tipo_instalacao);
int existe_chamado_uc(Chamado *fila, int uc);
Chamado* inserir_chamado(Chamado *fila, int uc, int tipo, int urgencia);
void consultar_proximo_chamado(Chamado *fila);
Chamado* remover_chamado_uc(Chamado **fila, int uc);
void listar_chamados(Chamado *fila);
void liberar_chamados(Chamado *fila);

#endif