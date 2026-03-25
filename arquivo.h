#ifndef ARQUIVO_H
#define ARQUIVO_H
#include "jogo.h"


//funcoes de salvar e carregar jogo
void salvar_jogo (JogoSumplete *jogo, const char *nome_arquivo);
JogoSumplete* carregar_jogo(const char *nome_arquivo);

#endif

