#ifndef VISUAL_H
#define VISUAL_H
#include "jogo.h"

//Funcoes do menu
void exibir_menu(void);
void exibir_comandos(void);

//funcoes para visualizar tabuleiro

void imprimir_tabuleiro (JogoSumplete *jogo);
void limpar_tela(void);


//funcao para exibir a vitoria

void exibir_vitoria (JogoSumplete *jogo, int tempo_total);

#endif 
