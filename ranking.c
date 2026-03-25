#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "ranking.h"

//FUNCAO DE CRIAR RANKING

Ranking* criar_ranking(void){
//alocar ranking
    Ranking *ranking = malloc(sizeof(Ranking));
    if (ranking == NULL){
        printf("Falha na alocacao de memoria");
        return NULL;
    }

    ranking->atual = 0; //inicializando com 0 jogadores
    return ranking;
}


//FUNCAO QUE LIBERA O RANKING
void liberar_ranking(Ranking *ranking) {
    if (ranking != NULL) {
        free(ranking);
    }
}

//FUNCAO QUE CARREGA O RANKING

Ranking* carregar_ranking(void){
    Ranking *ranking = criar_ranking();
    if (ranking == NULL) {
        return NULL;
    }

    FILE *arquivo = fopen(ARQUIVO_RANKING, "r");
    if(arquivo == NULL){//arquivo n exite
        return ranking;
    }
//se leu, os tres dados, aumenta um jogador
    int posicao;
    while (ranking->atual < MAX_JOGADORES) {
        int lidos = fscanf(arquivo, "%d %s %d",
                        &posicao,
                        ranking->jogadores[ranking->atual].nome,
                        &ranking->jogadores[ranking->atual].tempo);
        if (lidos != 3)
            break;  
//se nao leu, sai do looping
    ranking->atual++;
}
    fclose(arquivo);
    return ranking;
}

//FUNCAO QUE SALVA O RANKING 
void salvar_ranking(Ranking *ranking){
    if (ranking == NULL) {//arquivo n exite
        return;
    }

//se nao for possivel salvar, imprime 
    FILE *arquivo = fopen(ARQUIVO_RANKING, "w");
    if(arquivo == NULL){//arquivo n existir
        printf("Nao foi possivel salvar!\n");
        return;
    }

//adiciona jogadores no arquivo
    for(int i = 0; i < ranking->atual; i++){
        fprintf(arquivo, "%d %s %d\n", i+1, ranking->jogadores[i].nome,ranking->jogadores[i].tempo);

    }
    fclose(arquivo);
}

//FUNCAO QUE OBTEM POSICAO DO JOGADOR NO RANKING

int obter_posicao(Ranking *ranking, int tempo){
    int posicao = ranking->atual + 1;
    for(int i = 0; i < ranking->atual; i++){
        if(tempo < ranking->jogadores[i].tempo){
            posicao = i + 1;
            break;
        }
    }
    if(posicao <= MAX_JOGADORES){ // retorna posicao atual
        return posicao;
    }
    return -1; // quer dizer que nao entra no ranking
}


//FUNCAO PARA ADICIONAR JOGADOR AO RANKING

void adicionar_ao_ranking(Ranking *ranking, char *nome, int tempo) {
    if (ranking == NULL) {
        return;
    }
    //verifica a posicao de acordo ao tempo
    int posicao = ranking->atual;
    for(int i = 0; i < ranking->atual; i++){
        if(tempo < ranking->jogadores[i].tempo){
            posicao = i;
            break;
        }
    }
    //verifica se esta no ranking
    if(posicao >= MAX_JOGADORES){
        printf("\n O jogador nao esta no Top %d do ranking\n", MAX_JOGADORES);
        return;
    }
//trocar posicao para baixo quando tem um tempo melhor
    if(ranking->atual < MAX_JOGADORES){
        for (int i = ranking->atual; i > posicao; i--){
            ranking->jogadores[i] = ranking->jogadores[i - 1];
        }
        ranking->atual++;
    }
    else{
//caso o ranking ja esteja cheio, tirar o ultimo do ranking
        for (int i = MAX_JOGADORES - 1; i > posicao; i --){
            ranking->jogadores[i] = ranking->jogadores[i -1];
        }
    }
    //adicionar o jogador novo ao ranking
    strcpy(ranking->jogadores[posicao].nome, nome);
    ranking->jogadores[posicao].tempo = tempo;

    printf("\nParabens, voce esta na posicao %d do ranking!\n", posicao +1);

}

void exibir_ranking(Ranking *ranking) {
    printf("\n");
    printf("           RANKING - TOP 10\n");
    printf("\n");
    
    if (ranking == NULL || ranking->atual == 0) {
        printf("O ranking ainda nao possui jogadores!\n\n");
        return;
    }
    
    printf("Pos.  %-20s  Tempo (s)\n", "Nome");
    printf("────  ────────────────────  ────────\n");
    
    for (int i = 0; i < ranking->atual; i++) {
        printf("%2d.   %-20s  %6d\n", 
               i + 1, 
               ranking->jogadores[i].nome, 
               ranking->jogadores[i].tempo);
    }
    
    printf("\n");
}