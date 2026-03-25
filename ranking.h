#ifndef RANKING_H
#define RANKING_H
#define MAX_JOGADORES 10
#define ARQUIVO_RANKING "sumplete.rnk"


//struct do jogador no ranking
typedef struct{
    char nome[28];
    int tempo;
}Jogador;

//struct do ranking
typedef struct{
    Jogador jogadores[MAX_JOGADORES];
    int atual; //numerp de jogadores no ranking
}Ranking;

//Funcoes

//funcoes de criar e liberar o ranking
Ranking* criar_ranking(void);
void liberar_ranking(Ranking *ranking);

//funcoes de carregar e salvar ranking
Ranking* carregar_ranking (void);
void salvar_ranking(Ranking *ranking);

//funcao de adicionar jogo e jogador ao ranking
void adicionar_ao_ranking(Ranking *ranking, char *nome, int tempo);

//ver ranking
void exibir_ranking (Ranking *ranking);
 
//ver posicao do ranking
int obter_posicao (Ranking *ranking, int tempo);


#endif

