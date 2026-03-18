# Projeto Jogo da Vida (Conway's Game of Life)

## Descricao do Projeto
Implementacao do classico automato celular "Jogo da Vida", criado pelo matematico britanico John Horton Conway. Este projeto foi desenvolvido em C/C++ adotando o padrao de arquitetura estrutural Model-View-Controller (MVC) para garantir a separacao logica entre a manipulacao de dados, a interface com o usuario e as regras de negocio.

## Arquitetura (MVC)
* **Model (`JdV_EJP_Model.h/cpp`):** Define a estrutura de dados `EstadoJogo`, responsavel por armazenar a matriz do mundo, suas dimensoes, flags de controle e o contador da geracao atual.
* **View (`JdV_EJP_View.h/cpp`):** Gerencia todas as entradas e saidas no terminal. Contem as funcoes de renderizacao do menu, exibicao do mapa atualizado e coleta de dados do usuario (coordenadas, tamanho, velocidade).
* **Controller (`JdV_EJP_Controller.h/cpp`):** Contem a logica principal do sistema e as regras do automato. Processa as interacoes da View, atualiza o Model e calcula as geracoes iterando sobre a matriz e contando os vizinhos vivos.

## Funcionalidades Implementadas
* **Definicao de Mundo:** Configuracao dinamica da grade variando de 10x10 ate 60x60 celulas.
* **Manipulacao de Celulas:** Adicao e remocao manual de celulas vivas atraves de coordenadas cartesianas (linha e coluna).
* **Visualizacao Avancada:** Renderizacao do mapa atual indicando celulas vivas (`O`) e celulas mortas (`.`). Inclui suporte para exibicao de celulas mortas adjacentes a celulas vivas (`+`).
* **Avanco Unico:** Calculo e transicao exata para a proxima geracao aplicando as quatro regras canonicas de Conway.
* **Simulacao Continua:** Processamento em lote de multiplas geracoes com controle variavel de velocidade (em milissegundos) ou modo passo-a-passo.

## Regras do Automato
1. **Subpopulacao:** Qualquer celula viva com menos de dois vizinhos vivos morre.
2. **Sobrevivencia:** Qualquer celula viva com dois ou tres vizinhos vivos continua viva para a proxima geracao.
3. **Superpopulacao:** Qualquer celula viva com mais de tres vizinhos vivos morre.
4. **Reproducao:** Qualquer celula morta com exatamente tres vizinhos vivos se torna uma celula viva.

## Compilacao e Execucao
Para compilar o projeto utilizando o GCC/G++, abra o terminal na raiz do diretorio e execute:

```bash
g++ JdV_EJP_PROJETO.cpp -o jogo_da_vida
