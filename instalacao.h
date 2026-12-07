#ifndef INSTALACAO_H
#define INSTALACAO_H

typedef struct Instalacao {
    int uc;
    char nome_titular[50];
    int tipo;
    int status;
    struct Instalacao *esq;
    struct Instalacao *dir;
    int altura;
} Instalacao;

Instalacao* criar_instalacao(int uc_nova, char nome_novo[], int tipo_novo, int status_novo);
int altura_no(Instalacao *no);
int maior(int a, int b);
int fator_balanceamento(Instalacao *no);
Instalacao* rotacao_direita(Instalacao *y);
Instalacao* rotacao_esquerda(Instalacao *x);
Instalacao* inserir_instalacao(Instalacao *raiz, int uc, char nome[], int tipo, int status);
Instalacao* buscar_instalacao(Instalacao *raiz, int uc);
void liberar_arvore(Instalacao *raiz);
void listar_instalacoes(Instalacao *raiz);
int atualizar_instalacao(Instalacao *raiz, int uc, char novo_nome[], int novo_tipo, int novo_status);
Instalacao* menor_no(Instalacao *no);
Instalacao* remover_instalacao(Instalacao *raiz, int uc);
void listar_sem_energia(Instalacao *raiz);
int contar_sem_energia(Instalacao *raiz);
void listar_por_tipo(Instalacao *raiz, int tipo);

#endif