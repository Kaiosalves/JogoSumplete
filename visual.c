#include <stdio.h>
#include <stdlib.h>
#include "visual.h"
#include "jogo.h"
#define ANSI_COLOR_RED        "\x1b[31m"
#define RED(string)        ANSI_COLOR_RED        string ANSI_RESET
#define GREEN(string)      ANSI_COLOR_GREEN      string ANSI_RESET
#define ANSI_COLOR_GREEN      "\x1b[32m"
#define ANSI_RESET            "\x1b[0m" 
#define ANSI_BOLD             "\x1b[1m" 
#define ANSI_COLOR_BLACK      "\x1b[30m"
#define BOLD(string)       ANSI_BOLD             string ANSI_RESET
#define BLACK(string)      ANSI_COLOR_BLACK      string ANSI_RESET
#define BLACK(string)      ANSI_COLOR_BLACK      string ANSI_RESET

//funcao para limpar a tela
void limpar_tela(void) {
    for (int i = 0; i < 40; i++) {
        printf("\n");
    }
}

void exibir_menu(void){
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                              ║\n");
    printf("║          ");
    printf(BOLD(GREEN("                    BEM VINDO AO SUMPLETE! ")"                         ║\n"));
    printf("║                                                                              ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════════╝\n");
    printf("\n");

    printf("--------------------------------Comandos do jogo------------------------------\n");
    printf("╔══════════╗\n");
    printf("║  AJUDA   ║");
    printf("                   -Exibe os comandos dojogo\n");
    printf("╚══════════╝\n");

    printf("╔══════════╗\n");
    printf("║   SAIR   ║");
    printf("                   -Sair do jogo\n");                     
    printf("╚══════════╝\n");
    
    printf("╔══════════╗\n");
    printf("║   NOVO   ║");
    printf("                   -Comecar jogo novo\n");   
    printf("╚══════════╝\n");

    printf("╔══════════╗\n");
    printf("║ CARREGAR ║");
    printf("                   -Sair do jogo\n");                     
    printf("╚══════════╝\n");

    printf("╔══════════╗\n");
    printf("║ RANKING  ║");
    printf("                   -Exibe o top 10 jogadores\n");                     
    printf("╚══════════╝\n");

}

void exibir_comandos(void){
    printf("\nComandos durante o jogo:\n");
    printf("  marcar    \"lin\" \"col\"         - Marca a posição <lin> <col> para entrar na soma\n");
    printf("  remover  \"lin\" \"col\"           - Remove a posição <lin> <col> da soma\n");
    printf("  dica                             - Marca automaticamente uma posição correta\n");
    printf("  resolver                         - Resolve o jogo automaticamente\n");
    printf("  salvar \"nome do arquivo\"       - Salva o jogo atual em um arquivo\n");
    printf("  ajuda                            - Exibe este menu de comandos\n");
    printf("  sair                             - Volta ao menu principal\n");
    printf("\n");
}

void imprimir_tabuleiro (JogoSumplete *jogo){
    printf("\n");
    int n = jogo->dimensao; // variavel para simplificar escrita


//  BORDA SUPERIOR DO TABULEIRO
    printf("    ┌");
    for (int j = 0; j < n; j++) {
        printf("────");
        if (j < n - 1) 
        printf("┬");
    }
    printf("┐\n"); //quina superior direita



//linhas do tabuleiro
    for(int i = 0; i < n; i++){
        printf("    │");
        for (int j = 0; j < n; j++) {
            char marca = ' '; //situacao de marcacao vazia
            for(int k = 0; k < jogo->qt_marcados; k++){
                if (jogo->posicoes_marcadas[k][0] == i && //percorre pelos marcados
                    jogo->posicoes_marcadas[k][1] == j) {
                    marca = jogo->tipo_marcacao[k];
                    break;
                }
            }
            char celula[32]; // cria string para armazenar estado da celula

            //usando snprintf para evitar vazamento de memoria
            if (marca == 'a') {  // marcado
                snprintf(celula, sizeof(celula),
                    "\033[32m(%d)\033[0m ", jogo->tabuleiro[i][j]);

            } 
            else if (marca == 'r') {  // removido
                snprintf(celula, sizeof(celula),
                "\033[31m(%d)\033[0m ", jogo->tabuleiro[i][j]);

            } 
            else { 
    snprintf(celula, sizeof(celula),
             "%d ", jogo->tabuleiro[i][j]);  // <-- espaço adicionado
}
                printf("%-4s", celula);//os numeros ocupam 4 espacos
                printf("│");
        
        }
        printf("%d\n",jogo->soma_linhas[i]);//soma das linhas a direita



//separador entre linhas
        if(i < n-1){ //menos na ultima
            printf("    ├");
            for(int j = 0; j < n; j++){
              printf("────");
              if( j < n - 1)  
                printf("┼");
            }
            printf("┤\n");  
        }
    }
    
    
//BORDA INFERIOR
    printf("    └");
    for (int j = 0; j < n; j++) {
        printf("────");
        if (j < n - 1) printf("┴");
    }
    printf("┘\n");


    //RODAPE COM SOMA DAS COLUNAS
    printf("    ");
    for (int j = 0; j < n; j++) {
        printf("%4d ", jogo->soma_colunas[j]);
    }
    printf("\n");

}


//FUNCAO QUE EXIBE MENSAGEM DE VITORIA
void exibir_vitoria (JogoSumplete *jogo, int tempo_total){
    printf("\n");
   
    printf(BOLD(GREEN("                               PARABENS VOCE VENCEU!")"\n"));

    printf("Jogador: %s\n", jogo->nome_jogador);
    printf("Tempo de jogo: %d segundos\n", tempo_total);
    printf("\n");
}