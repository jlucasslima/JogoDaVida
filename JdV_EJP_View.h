//JdV_EJP_View.h - Projeto Jogo da Vida
//26/10/2025 - Grupo: EJP
//Pedro Chagas Neves de Farias Nascimento
//Joao lucas de lima souza
//Eduarda Gabriele Bispo da Silva

#ifndef JDV_EJP_VIEW_H
#define JDV_EJP_VIEW_H

#include "JdV_EJP_Model.h"

// Funções utilitárias
void limparTela();
void pausarTela();
void mostrarMenuPrincipal();
void mostrarMensagem(const char* msg);
void mostrarMapa(const EstadoJogo* estado, int mostrarVizinhas);
int obterOpcaoMenu();

// Funções para obter dados do usuário
void obterTamanhoMundo(int* linhas, int* colunas);
void obterCoordenadas(int* linha, int* coluna);
char obterConfirmacaoExclusao();
int obterOpcaoMostrarVizinhas();

// Funções da Etapa 3 (REQ07 e REQ08)
void obterQuantidadeGeracoes(int* qtd);
void obterVelocidade(int* vel);
void mostrarGeracaoAtual(int n);

#endif