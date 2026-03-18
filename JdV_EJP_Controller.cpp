//JdV_EJP_Controller.c - Projeto Jogo da Vida
//26/10/2025 - Grupo: EJP
//Pedro Chagas Neves de Farias Nascimento
//Joao lucas de lima souza
//Eduarda Gabriele Bispo da Silva

#include "JdV_EJP_Controller.h"
#include <stdio.h>
#include <windows.h>

// REQ01 – Definir tamanho do mundo
void definirTamanhoMundo(EstadoJogo* estado) {
    int l, c;
    obterTamanhoMundo(&l, &c);

    if (l >= TAMANHO_MINIMO && l <= TAMANHO_MAXIMO &&
        c >= TAMANHO_MINIMO && c <= TAMANHO_MAXIMO) {

        estado->linhas = l;
        estado->colunas = c;

        // Inicializa o mundo vazio
        for (int i = 0; i < l; i++)
            for (int j = 0; j < c; j++)
                estado->mundo[i][j] = '.';

        estado->mundoDefinido = 1;
        estado->geracaoAtual = 1;
        mostrarMensagem("Mundo definido com sucesso!");
    } else {
        mostrarMensagem("Tamanho invalido! Deve ser entre 10 e 60.");
    }
}

// REQ02 – Adicionar e remover células
void adicionarRemoverCelula(EstadoJogo* estado) {
    if (!estado->mundoDefinido) {
        mostrarMensagem("Defina o mundo antes (opcao 1).");
        return;
    }

    int l, c;
    obterCoordenadas(&l, &c);

    if (l < 0 || l >= estado->linhas || c < 0 || c >= estado->colunas) {
        mostrarMensagem("Coordenadas invalidas.");
        return;
    }

    if (estado->mundo[l][c] == 'O') {
        char resposta = obterConfirmacaoExclusao();
        if (resposta == 's' || resposta == 'S') {
            estado->mundo[l][c] = '.';
            mostrarMensagem("Celula removida.");
        }
    } else {
        estado->mundo[l][c] = 'O';
        mostrarMensagem("Celula adicionada.");
    }
}

// REQ03 – Mostrar mapa
void apresentarMapa(const EstadoJogo* estado) {
    if (!estado->mundoDefinido) {
        mostrarMensagem("Defina o mundo antes (opcao 1).");
        return;
    }
    int mostrarVizinhas = obterOpcaoMostrarVizinhas();
    mostrarMapa(estado, mostrarVizinhas);
    pausarTela();
}

// REQ05 – Limpar o mundo
void limparMundo(EstadoJogo* estado) {
    if (!estado->mundoDefinido) {
        mostrarMensagem("Defina o mundo antes (opcao 1).");
        return;
    }
    
    for (int i = 0; i < estado->linhas; i++)
        for (int j = 0; j < estado->colunas; j++)
            estado->mundo[i][j] = '.';

    estado->geracaoAtual = 1;
    mostrarMensagem("Mundo limpo com sucesso!");
}

// Função auxiliar – Conta vizinhos vivos
int contarVizinhosVivos(const EstadoJogo* estado, int linha, int coluna) {
    int count = 0;

    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            if (x == 0 && y == 0) continue;

            int ni = linha + x;
            int nj = coluna + y;

            if (ni >= 0 && ni < estado->linhas && 
                nj >= 0 && nj < estado->colunas) {
                if (estado->mundo[ni][nj] == 'O')
                    count++;
            }
        }
    }
    return count;
}

// REQ06 – Calcular a próxima geração
void calcularProximaGeracao(EstadoJogo* estado) {
    if (!estado->mundoDefinido) {
        mostrarMensagem("Defina o mundo antes (opcao 1).");
        return;
    }

    char mundoAuxiliar[TAMANHO_MAXIMO][TAMANHO_MAXIMO];

    // Aplica as regras do jogo da vida
    for (int i = 0; i < estado->linhas; i++) {
        for (int j = 0; j < estado->colunas; j++) {
            int vizinhos = contarVizinhosVivos(estado, i, j);

            if (estado->mundo[i][j] == 'O') {
                // Célula viva
                if (vizinhos < 2 || vizinhos > 3)
                    mundoAuxiliar[i][j] = '.'; // Morte
                else
                    mundoAuxiliar[i][j] = 'O'; // Sobrevive
            } else {
                // Célula morta
                if (vizinhos == 3)
                    mundoAuxiliar[i][j] = 'O'; // Nasce
                else
                    mundoAuxiliar[i][j] = '.'; // Continua morta
            }
        }
    }

    // Copia a matriz auxiliar para a principal
    for (int i = 0; i < estado->linhas; i++)
        for (int j = 0; j < estado->colunas; j++)
            estado->mundo[i][j] = mundoAuxiliar[i][j];

    estado->geracaoAtual++;
    
    mostrarMapa(estado, 0);
    mostrarMensagem("Geracao calculada!");
    pausarTela();
}

// REQ07 e REQ08 – Simular várias gerações com velocidade
void simularGeracoes(EstadoJogo* estado) {
    if (!estado->mundoDefinido) {
        mostrarMensagem("Defina o mundo antes (opcao 1).");
        return;
    }

    int qtd, velocidade;
    obterQuantidadeGeracoes(&qtd);
    obterVelocidade(&velocidade);

    for (int i = 0; i < qtd; i++) {
        char mundoAuxiliar[TAMANHO_MAXIMO][TAMANHO_MAXIMO];

        // Calcula próxima geração
        for (int x = 0; x < estado->linhas; x++) {
            for (int y = 0; y < estado->colunas; y++) {
                int vizinhos = contarVizinhosVivos(estado, x, y);

                if (estado->mundo[x][y] == 'O') {
                    if (vizinhos < 2 || vizinhos > 3)
                        mundoAuxiliar[x][y] = '.';
                    else
                        mundoAuxiliar[x][y] = 'O';
                } else {
                    if (vizinhos == 3)
                        mundoAuxiliar[x][y] = 'O';
                    else
                        mundoAuxiliar[x][y] = '.';
                }
            }
        }

        // Atualiza mundo
        for (int x = 0; x < estado->linhas; x++)
            for (int y = 0; y < estado->colunas; y++)
                estado->mundo[x][y] = mundoAuxiliar[x][y];

        estado->geracaoAtual++;

        // Mostra resultado
        limparTela();
        mostrarGeracaoAtual(estado->geracaoAtual);
        mostrarMapa(estado, 0);

        // REQ08: Controle de velocidade
        if (velocidade == 0) {
            // Modo passo-a-passo
            pausarTela();
        } else {
            // Modo automático
            Sleep(velocidade);
        }
    }

    mostrarMensagem("Simulacao concluida!");
    pausarTela();
}

// Função principal de controle (menu)
void iniciarJogo() {
    EstadoJogo estado = {0}; // Inicializa tudo com zero
    int opcao = 0;

    do {
        limparTela();
        opcao = obterOpcaoMenu();

        switch (opcao) {
            case 1:
                definirTamanhoMundo(&estado);
                pausarTela();
                break;
            case 2:
                adicionarRemoverCelula(&estado);
                pausarTela();
                break;
            case 3:
                apresentarMapa(&estado);
                break;
            case 4:
                limparMundo(&estado);
                pausarTela();
                break;
            case 5:
                calcularProximaGeracao(&estado);
                break;
            case 6:
                simularGeracoes(&estado);
                break;
            case 0:
                mostrarMensagem("Encerrando o programa...");
                break;
            default:
                mostrarMensagem("Opcao invalida!");
                pausarTela();
        }
    } while (opcao != 0);
}