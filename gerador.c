#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    FILE *f = fopen("dados_teste.txt", "w");
    if (f == NULL) {
        printf("Erro ao criar ficheiro de teste.\n");
        return 1;
    }

    srand((unsigned int) time(NULL));

    int total_instalacoes = 50;
    int total_chamados = 20;

    // 1. Cadastrar instalacoes ficticias (Menu 1 -> Subopcao 1)
    for (int i = 1; i <= total_instalacoes; i++) {
        int uc = 1000 + i;
        int tipo = (i % 4) + 1; // 1-Res, 2-Com, 3-Ind, 4-Essencial
        fprintf(f, "1\n1\n%d\nTitular Ficticio %d\n%d\n1\n", uc, i, tipo);
    }

    // 2. Cadastrar equipas ficticias (Menu 3 -> Subopcao 1)
    fprintf(f, "3\n1\nEquipe 01\n1\n"); // Linha viva
    fprintf(f, "3\n1\nEquipe 02\n1\n"); // Linha viva
    fprintf(f, "3\n1\nEquipe 03\n2\n"); // Rede
    fprintf(f, "3\n1\nEquipe 04\n2\n"); // Rede

    // 3. Abrir chamados ficticios (Menu 2 -> Subopcao 1)
    for (int i = 1; i <= total_chamados; i++) {
        int uc = 1000 + i;
        int tipo_chamado = (rand() % 4) + 1; // 1-Fio caido, 2-Poste, 3-Transf, 4-Falta
        fprintf(f, "2\n1\n%d\n%d\n", uc, tipo_chamado);
    }

    // 4. Despachar alguns chamados (Menu 3 -> Subopcao 7)
    for (int i = 0; i < 4; i++) {
        fprintf(f, "3\n7\n");
    }

    // 5. Concluir atendimentos (Menu 3 -> Subopcao 8)
    fprintf(f, "3\n8\nEquipe 01\n");
    fprintf(f, "3\n8\nEquipe 03\n");

    // 6. Cancelar um chamado pendente (Menu 2 -> Subopcao 2)
    fprintf(f, "2\n2\n1015\n");

    // 7. Sair do programa
    fprintf(f, "0\n");

    fclose(f);
    printf("Ficheiro 'dados_teste.txt' gerado com sucesso.\n");
    return 0;
}