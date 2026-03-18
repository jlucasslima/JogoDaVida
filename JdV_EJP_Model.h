//JdV_EJP_Model.h - Projeto Jogo da Vida
//26/10/2025 - Grupo: EJP
//Pedro Chagas Neves de Farias Nascimento
//Joao lucas de lima souza
//Eduarda Gabriele Bispo da Silva

#ifndef JDV_EJP_MODEL_H
#define JDV_EJP_MODEL_H

#define TAMANHO_MINIMO 10
#define TAMANHO_MAXIMO 60

// Estrutura para manter o estado do jogo
typedef struct {
    char mundo[TAMANHO_MAXIMO][TAMANHO_MAXIMO];
    int linhas;
    int colunas;
    int mundoDefinido; // Flag se o tamanho já foi definido
    int geracaoAtual;  // REQ07: Contador de gerações
} EstadoJogo;

#endif