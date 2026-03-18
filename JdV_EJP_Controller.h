//JdV_EJP_Controller.h - Projeto Jogo da Vida
//26/10/2025 - Grupo: EJP
//Pedro Chagas Neves de Farias Nascimento
//Joao lucas de lima souza
//Eduarda Gabriele Bispo da Silva

#ifndef JDV_EJP_CONTROLLER_H
#define JDV_EJP_CONTROLLER_H

#include "JdV_EJP_Model.h"
#include "JdV_EJP_View.h"

// Função principal
void iniciarJogo();

// Funções de controle
void definirTamanhoMundo(EstadoJogo* estado);
void adicionarRemoverCelula(EstadoJogo* estado);
void apresentarMapa(const EstadoJogo* estado);
void limparMundo(EstadoJogo* estado);
void calcularProximaGeracao(EstadoJogo* estado);
void simularGeracoes(EstadoJogo* estado);

// Função auxiliar
int contarVizinhosVivos(const EstadoJogo* estado, int linha, int coluna);

#endif