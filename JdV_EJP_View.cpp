//JdV_EJP_View.c - Projeto Jogo da Vida
//26/10/2025 - Grupo: EJP
//Pedro Chagas Neves de Farias Nascimento
//Joao lucas de lima souza
//Eduarda Gabriele Bispo da Silva

#include <stdio.h>
#include <stdlib.h>
#include "JdV_EJP_View.h"

void limparTela() {
    system("cls");
}

void pausarTela() {
    printf("\nPressione Enter para continuar...");
    fflush(stdin);
    getchar();
}

void mostrarMenuPrincipal() {
    printf("\n-------------------------------\n");
    printf("|         JOGO DA VIDA        |\n");
    printf("-------------------------------\n");
    printf("|1 - Definir tamanho do mundo |\n");
    printf("|2 - Adicionar/Remover celula |\n");
    printf("|3 - Mostrar mundo            |\n");
    printf("|4 - Limpar mundo             |\n");
    printf("|5 - Avancar uma geracao      |\n");
    printf("|6 - Simular varias geracoes  |\n");
    printf("|0 - Sair                     |\n");
    printf("-------------------------------\n");
}

void mostrarMensagem(const char* msg) {
    printf("\n>> %s\n", msg);
}

void mostrarMapa(const EstadoJogo* estado, int mostrarVizinhas) {
    printf("\n--- MAPA ATUAL (Geracao: %d) ---\n", estado->geracaoAtual);
    
    // Cabeçalho com números das colunas
    printf("   ");
    for (int j = 0; j < estado->colunas; j++) {
        printf("%02d ", j);
    }
    printf("\n");

    // Corpo do mapa
    for (int i = 0; i < estado->linhas; i++) {
        printf("%02d ", i);
        for (int j = 0; j < estado->colunas; j++) {
            char celula = estado->mundo[i][j];

            // REQ04: Mostrar vizinhas-mortas com '+'
            if (mostrarVizinhas && celula == '.') {
                int vizinha = 0;
                for (int x = -1; x <= 1 && !vizinha; x++) {
                    for (int y = -1; y <= 1 && !vizinha; y++) {
                        if (x == 0 && y == 0) continue;
                        int ni = i + x, nj = j + y;
                        if (ni >= 0 && ni < estado->linhas && 
                            nj >= 0 && nj < estado->colunas) {
                            if (estado->mundo[ni][nj] == 'O') {
                                vizinha = 1;
                            }
                        }
                    }
                }
                if (vizinha) celula = '+';
            }
            printf(" %c ", celula);
        }
        printf("\n");
    }
    printf("--------------------------------\n");
}

int obterOpcaoMenu() {
    int opcao = 0;
    mostrarMenuPrincipal();
    printf("Escolha: ");
    scanf("%d", &opcao);
    while (getchar() != '\n');
    return opcao;
}

void obterTamanhoMundo(int* linhas, int* colunas) {
    printf("\nDigite o numero de linhas (%d-%d): ", TAMANHO_MINIMO, TAMANHO_MAXIMO);
    scanf("%d", linhas);
    printf("Digite o numero de colunas (%d-%d): ", TAMANHO_MINIMO, TAMANHO_MAXIMO);
    scanf("%d", colunas);
    while (getchar() != '\n');
}

void obterCoordenadas(int* linha, int* coluna) {
    printf("\nDigite a coordenada da linha: ");
    scanf("%d", linha);
    printf("Digite a coordenada da coluna: ");
    scanf("%d", coluna);
    while (getchar() != '\n');
}

char obterConfirmacaoExclusao() {
    char resposta;
    printf("Celula ja existe. Deseja exclui-la? (s/n): ");
    scanf(" %c", &resposta);
    while (getchar() != '\n');
    return resposta;
}

int obterOpcaoMostrarVizinhas() {
    char resp;
    printf("\nMostrar vizinhas-mortas (+)? (s/n): ");
    scanf(" %c", &resp);
    while (getchar() != '\n');
    return (resp == 's' || resp == 'S');
}

void obterQuantidadeGeracoes(int* qtd) {
    printf("\nDigite o numero de geracoes a simular: ");
    scanf("%d", qtd);
    while (getchar() != '\n');
    if (*qtd <= 0) *qtd = 1;
}

void obterVelocidade(int* vel) {
    printf("Digite a velocidade da simulacao em milissegundos (0 para passo-a-passo): ");
    scanf("%d", vel);
    while (getchar() != '\n');
    if (*vel < 0) *vel = 0;
}

void mostrarGeracaoAtual(int n) {
    printf("\n===== Geracao %d =====\n", n);
}