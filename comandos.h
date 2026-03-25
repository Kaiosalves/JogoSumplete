#ifndef COMANDOS_H
#define COMANDOS_H

#include <time.h>
#include "jogo.h"
#include "ranking.h"

//COMANDOS DO MENU

int comando_menu(char *comando, JogoSumplete **jogo_atual, Ranking *ranking, time_t *inicio_jogo);

//COMANDOS DURANTE O JOGO

int comando_jogo (char *comando, JogoSumplete *jogo, time_t *inicio_jogo);


#endif