#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "instalacao.h"

Instalacao* criar_instalacao(int uc_nova, char nome_novo[], int tipo_novo, int status_novo) {
    Instalacao *nova = (Instalacao*) malloc(sizeof(Instalacao));
    nova->uc = uc_nova;
    nova->tipo = tipo_novo;
    nova->status = status_novo;
    strcpy(nova->nome_titular, nome_novo);
    nova->esq = NULL;
    nova->dir = NULL;
    nova->altura = 1;
    return nova;
}

int altura_no(Instalacao *no) {
    if (no == NULL) {
        return 0;
    }
    return no->altura;
}

int maior(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

int fator_balanceamento(Instalacao *no) {
    if (no == NULL) {
        return 0;
    }
    return altura_no(no->esq) - altura_no(no->dir);
}

Instalacao* rotacao_direita(Instalacao *y) {
    Instalacao *x = y->esq;
    Instalacao *T2 = x->dir;

    x->dir = y;
    y->esq = T2;

    y->altura = 1 + maior(altura_no(y->esq), altura_no(y->dir));
    x->altura = 1 + maior(altura_no(x->esq), altura_no(x->dir));

    return x;
}

Instalacao* rotacao_esquerda(Instalacao *x) {
    Instalacao *y = x->dir;
    Instalacao *T2 = y->esq;

    y->esq = x;
    x->dir = T2;

    x->altura = 1 + maior(altura_no(x->esq), altura_no(x->dir));
    y->altura = 1 + maior(altura_no(y->esq), altura_no(y->dir));

    return y;
}

Instalacao* inserir_instalacao(Instalacao *raiz, int uc, char nome[], int tipo, int status) {
    if (raiz == NULL) {
        return criar_instalacao(uc, nome, tipo, status);
    }

    if (uc < raiz->uc) {
        raiz->esq = inserir_instalacao(raiz->esq, uc, nome, tipo, status);
    } else if (uc > raiz->uc) {
        raiz->dir = inserir_instalacao(raiz->dir, uc, nome, tipo, status);
    } else {
        return raiz;
    }

    raiz->altura = 1 + maior(altura_no(raiz->esq), altura_no(raiz->dir));
    int fb = fator_balanceamento(raiz);

    if (fb > 1 && uc < raiz->esq->uc) {
        return rotacao_direita(raiz);
    }
    if (fb < -1 && uc > raiz->dir->uc) {
        return rotacao_esquerda(raiz);
    }
    if (fb > 1 && uc > raiz->esq->uc) {
        raiz->esq = rotacao_esquerda(raiz->esq);
        return rotacao_direita(raiz);
    }
    if (fb < -1 && uc < raiz->dir->uc) {
        raiz->dir = rotacao_direita(raiz->dir);
        return rotacao_esquerda(raiz);
    }

    return raiz;
}

Instalacao* buscar_instalacao(Instalacao *raiz, int uc) {
    if (raiz == NULL || raiz->uc == uc) {
        return raiz;
    }

    if (uc < raiz->uc) {
        return buscar_instalacao(raiz->esq, uc);
    }
    return buscar_instalacao(raiz->dir, uc);
}

void liberar_arvore(Instalacao *raiz) {
    if (raiz == NULL) {
        return;
    }

    liberar_arvore(raiz->esq);
    liberar_arvore(raiz->dir);
    free(raiz);
}

void listar_instalacoes(Instalacao *raiz) {
    if (raiz == NULL) {
        return;
    }

    listar_instalacoes(raiz->esq);
    printf("UC: %d | Titular: %s | Tipo: %d | Status: %d\n",
           raiz->uc, raiz->nome_titular, raiz->tipo, raiz->status);
    listar_instalacoes(raiz->dir);
}

int atualizar_instalacao(Instalacao *raiz, int uc, char novo_nome[], int novo_tipo, int novo_status) {
    Instalacao *alvo = buscar_instalacao(raiz, uc);
    if (alvo == NULL) {
        return 0;
    }

    strcpy(alvo->nome_titular, novo_nome);
    alvo->tipo = novo_tipo;
    alvo->status = novo_status;
    return 1;
}

Instalacao* menor_no(Instalacao *no) {
    Instalacao *atual = no;
    while (atual->esq != NULL) {
        atual = atual->esq;
    }
    return atual;
}

Instalacao* remover_instalacao(Instalacao *raiz, int uc) {
    if (raiz == NULL) {
        return NULL;
    }

    if (uc < raiz->uc) {
        raiz->esq = remover_instalacao(raiz->esq, uc);
    } else if (uc > raiz->uc) {
        raiz->dir = remover_instalacao(raiz->dir, uc);
    } else {
        if (raiz->esq == NULL || raiz->dir == NULL) {
            Instalacao *temp = raiz->esq ? raiz->esq : raiz->dir;
            if (temp == NULL) {
                free(raiz);
                return NULL;
            } else {
                Instalacao *filho = temp;
                free(raiz);
                return filho;
            }
        } else {
            Instalacao *temp = menor_no(raiz->dir);
            raiz->uc = temp->uc;
            strcpy(raiz->nome_titular, temp->nome_titular);
            raiz->tipo = temp->tipo;
            raiz->status = temp->status;
            raiz->dir = remover_instalacao(raiz->dir, temp->uc);
        }
    }

    raiz->altura = 1 + maior(altura_no(raiz->esq), altura_no(raiz->dir));
    int fb = fator_balanceamento(raiz);

    if (fb > 1 && fator_balanceamento(raiz->esq) >= 0) {
        return rotacao_direita(raiz);
    }
    if (fb > 1 && fator_balanceamento(raiz->esq) < 0) {
        raiz->esq = rotacao_esquerda(raiz->esq);
        return rotacao_direita(raiz);
    }
    if (fb < -1 && fator_balanceamento(raiz->dir) <= 0) {
        return rotacao_esquerda(raiz);
    }
    if (fb < -1 && fator_balanceamento(raiz->dir) > 0) {
        raiz->dir = rotacao_direita(raiz->dir);
        return rotacao_esquerda(raiz);
    }

    return raiz;
}

void listar_sem_energia(Instalacao *raiz) {
    if (raiz == NULL) {
        return;
    }

    listar_sem_energia(raiz->esq);
    if (raiz->status == 0) {
        printf("UC: %d | Titular: %s | Tipo: %d\n", raiz->uc, raiz->nome_titular, raiz->tipo);
    }
    listar_sem_energia(raiz->dir);
}

int contar_sem_energia(Instalacao *raiz) {
    if (raiz == NULL) {
        return 0;
    }

    int atual = (raiz->status == 0) ? 1 : 0;
    return atual + contar_sem_energia(raiz->esq) + contar_sem_energia(raiz->dir);
}

void listar_por_tipo(Instalacao *raiz, int tipo) {
    if (raiz == NULL) {
        return;
    }

    listar_por_tipo(raiz->esq, tipo);
    if (raiz->tipo == tipo) {
        printf("UC: %d | Titular: %s | Status: %d\n", raiz->uc, raiz->nome_titular, raiz->status);
    }
    listar_por_tipo(raiz->dir, tipo);
}