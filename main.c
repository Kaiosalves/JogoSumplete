#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "jogo.h"
#include "visual.h"
#include "arquivo.h"
#include "ranking.h"
#include "comandos.h"

int main(){

//inicializacoes

    JogoSumplete *jogo_atual = NULL;
    Ranking *ranking = carregar_ranking();
    char comando[50];
    time_t inicio_jogo = 0;

//EXIBIR MENU INCICIAL

    exibir_menu();

//MECANICA PRINCIPAL DO JOGO
// se nao existe nenhum break, ou finalizar o jogo, o jogo continua, como se fosse resultado !=0 ou != 2
//ler comando do jogo
    while(1){
        if (jogo_atual == NULL){ //verifica se n tem jogo em aberto
            printf("Digite um comando: ");
            scanf("%s", comando);

//validacao
//se nao for 
            if(!comando_menu(comando, &jogo_atual, ranking, &inicio_jogo)){
                break;

            }

        }
//se tiver jogo aberto
        
        else{
            printf("%s, digite um comando:", jogo_atual->nome_jogador);
            scanf("%s", comando);

//a partir de resultado. saber qual o proximo passo

            int resultado = comando_jogo(comando, jogo_atual, &inicio_jogo);

// se o resultado for 0: sair
            if(resultado == 0){
                liberar_jogo(jogo_atual);
                jogo_atual = NULL;
                inicio_jogo = 0;
                exibir_menu();

            }
// se o resultado for 2, ganha o jogo
            else if (resultado == 2){

                limpar_tela();

                int tempo_total = jogo_atual->tempo_jogo +  (int)difftime(time(NULL), inicio_jogo);
//chama funcao de vitoria

                exibir_vitoria(jogo_atual, tempo_total);
                adicionar_ao_ranking(ranking, jogo_atual->nome_jogador, tempo_total);
                
//libera o jogo
                liberar_jogo(jogo_atual);
                jogo_atual = NULL;
                inicio_jogo = 0;
                exibir_menu();

            
            }
        }
    }

//liberar alocacoes finais

    if(jogo_atual != NULL){
        liberar_jogo(jogo_atual);
    }

    liberar_ranking(ranking);

    return 0;
}