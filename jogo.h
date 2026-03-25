#ifndef JOGO_H
#define JOGO_H
#include "ranking.h"

//struct principal do jogo.

typedef struct {
    int dimensao;   //tamanho do tabuleiro.
    int **tabuleiro;
    int *soma_linhas;
    int *soma_colunas;
    int qt_removidos;   //numero de celulas para a serem removidas
    int **posicoes_remover;
    int qt_marcados; //numero de celulas para serem marcadas
    char *tipo_marcacao; // 'a' para add, 'r' para remover
    int **posicoes_marcadas;
    char nome_jogador[28];
    int tempo_jogo;

}JogoSumplete;

//FUNCOES DE CRIAR E LIBERAR JOGO

JogoSumplete* criar_jogo(int dimensao);

void liberar_jogo(JogoSumplete *jogo);



//FUNCAO DE GERAR TABULEIRO ALEATORIO

void gerar_tabuleiro_aleatorio(JogoSumplete *jogo);



//FUNCAO DE MARCAR A POSICAO

void marcar_posicao(JogoSumplete *jogo, int linha, int coluna, char tipo);



//FUNCAO DE VERIFICAR SE GANHOU O JOGO

int verificar_vitoria(JogoSumplete *jogo);



//FUNCAO DE DICAS E RESOLVER O JOGO

void dar_dica(JogoSumplete *jogo);

void resolver_jogo (JogoSumplete *jogo);



//FUNCOES PARA MARCAR CELULAS


int posicao_ja_marcada(JogoSumplete *jogo, int linha, int coluna);

int posicao_deve_ser_removida(JogoSumplete *jogo, int linha, int coluna);


//FUNCAO PARA OS COMANDOS DO MENU

int comando_menu(char *comando, JogoSumplete **jogo_atual, Ranking *ranking, time_t *inicio_jogo);

//FUNCAO PARA OS COMANDOS DO JOGO

int comando_jogo (char *comando, JogoSumplete *jogo, time_t *inicio_jogo);


#endif
