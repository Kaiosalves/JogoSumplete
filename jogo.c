#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "jogo.h"

JogoSumplete* criar_jogo(int dimensao){
    //aloca dinamicamente o ponteiro para jogo,e imprime mensagem de erro se nao alocar corretamente

    JogoSumplete *jogo = malloc(sizeof (JogoSumplete));
    //validacao
    if (jogo == NULL){
    printf("Falha na alocacao de memoria");
    return NULL;
    }
    //atribuindo o ponteiro da struct para a variavel dimensao
    jogo->dimensao = dimensao;

    //alocar o tabuleiro
    jogo->tabuleiro = malloc(dimensao * sizeof(int*));

    //validacao
    if(jogo->tabuleiro == NULL){
        free(jogo);
        return NULL;
    }



    for(int i = 0; i < dimensao; i++){
        jogo->tabuleiro[i] = malloc (dimensao * sizeof(int));
        //validacao
        if(jogo->tabuleiro[i] == NULL){
            for(int j = 0; j < i; j++){
                free(jogo->tabuleiro[j]);
            }
            free (jogo->tabuleiro);
            free(jogo);
            return NULL;
        }   
    }


    //alocar memoria para as somas das linhas e colunas

    jogo->soma_linhas = malloc(dimensao * sizeof(int));
    jogo->soma_colunas = malloc(dimensao * sizeof(int));


    //validacao

    if(jogo->soma_linhas == NULL|| jogo-> soma_colunas == NULL){
        for( int i = 0; i < dimensao; i++){
            free(jogo->tabuleiro[i]);
        }
        free(jogo->tabuleiro);
        free(jogo->soma_linhas);
        free(jogo->soma_colunas);
        free(jogo);
        return NULL;
    }

    //inicializar ponteiros e contadores da struct


    jogo->qt_removidos = 0;
    jogo->qt_marcados = 0;
    jogo->tempo_jogo = 0;
    jogo->posicoes_remover = NULL;
    jogo->posicoes_marcadas = NULL;
    jogo->tipo_marcacao = NULL;
    jogo->nome_jogador[0] = '\0';

    return jogo;
}

//funcao de liberar as alocacoes do jogo

void liberar_jogo (JogoSumplete *jogo){
    if (jogo == NULL) return;                   //sai se jogo = NULL

//libera tabuleiro

    if(jogo->tabuleiro != NULL){
        for(int i = 0; i < jogo->dimensao; i++){
        free(jogo->tabuleiro[i]);
    }
    free(jogo->tabuleiro);
}
    free(jogo->soma_linhas);
    free(jogo->soma_colunas);

//libera posicoes a serem removidas
    if(jogo->posicoes_remover != NULL){
        for(int i = 0; i < jogo->qt_removidos; i++){
            free(jogo->posicoes_remover[i]);
        }
        free(jogo->posicoes_remover);
    }
//libera posicoes a serem marcadas
    if(jogo->posicoes_marcadas != NULL){
        for(int i = 0; i < jogo->qt_marcados; i++){
            free(jogo->posicoes_marcadas[i]);
        }
        free(jogo->posicoes_marcadas);
    }
    free(jogo->tipo_marcacao);
    free(jogo);
}

//funcao que gera o tabuleiro aleatorio ( 1 a 9)
void gerar_tabuleiro_aleatorio(JogoSumplete *jogo){
    srand(time(NULL)); //semente numeros aleatorios
    //preenchendo tabuleiro com 1 a 9
    for(int i = 0; i< jogo->dimensao; i++){
        for(int j = 0; j < jogo->dimensao; j++){
            jogo->tabuleiro[i][j] = (rand() % 9) + 1;
        }
    }
//define como 1/3 do total, o numero de celulas removidas 
    jogo->qt_removidos = (jogo->dimensao * jogo->dimensao) / 3;
//se for menor que 1, atribuir 1 a qt removidos
    if(jogo->qt_removidos < 1)
        jogo->qt_removidos = 1;

//alocar vetor para posicoes para remover
    jogo->posicoes_remover = malloc(jogo->qt_removidos * sizeof(int*));
        for(int i =0; i < jogo->qt_removidos; i++){
            jogo->posicoes_remover[i] = malloc(2 * sizeof(int));
        }
//selecionar posicoes aleatorias para remover
    int contador = 0; //variavel aux
    while(contador < jogo->qt_removidos){
        int lin = rand() % jogo->dimensao; //gera um numero para a posicao das linhas
        int col = rand() % jogo->dimensao;// gera um numero para a posicao das colunas
    
        int duplicada = 0;
        for(int i = 0; i < contador; i++){
            if(jogo->posicoes_remover[i][0] == lin && jogo->posicoes_remover[i][1] == col){
                duplicada = 1; // break se a linha e coluna for igual posicao que ja tem
                break;
            }
        }
        if(!duplicada){ // se nao for igual, adiciona ao contador
        jogo->posicoes_remover[contador][0] = lin;
        jogo->posicoes_remover[contador][1] = col;
        contador ++;
        }
    }
//calcula soma das linhas sem as posicoes a remover
    for(int i = 0; i < jogo->dimensao; i++){
        int soma = 0;
        for(int j = 0; j < jogo->dimensao ; j++){
            if(!posicao_deve_ser_removida(jogo, i, j)){ //se nao dever ser removida,a dd a soma
                soma += jogo->tabuleiro[i][j];
            
            }
        }
        jogo ->soma_linhas[i] = soma;
    }
//faz a mesma coisa com as colunas
     for(int j = 0; j < jogo->dimensao; j++){
        int soma = 0;
        for(int i = 0; i < jogo->dimensao ; i++){
            if(!posicao_deve_ser_removida(jogo, i, j)){ //se nao dever ser removida,a dd a soma
                soma += jogo->tabuleiro[i][j];
            
            }
        }
        jogo ->soma_colunas[j] = soma;
    }
}
int posicao_deve_ser_removida (JogoSumplete *jogo, int linha, int coluna){
    for(int i = 0; i < jogo->qt_removidos; i++){
        if (jogo->posicoes_remover[i][0] == linha && 
            jogo->posicoes_remover[i][1] == coluna) {
            return 1; //remover
        }
    }
    return 0;
}

int posicao_ja_marcada(JogoSumplete *jogo, int linha, int coluna) {
    for (int i = 0; i < jogo->qt_marcados; i++) {
        if (jogo->posicoes_marcadas[i][0] == linha && 
            jogo->posicoes_marcadas[i][1] == coluna) {
            return i; // retorna se esta marcada, e o indice 
        }
    }
    return -1; // nmr que nao pode ser indice
}

void marcar_posicao(JogoSumplete *jogo, int linha, int coluna, char tipo){
    //validar a posicao 
    if(linha < 0 || linha >= jogo->dimensao|| coluna < 0 || coluna >=jogo->dimensao){
        printf("Erro: posicao invalida!\n");
        return;
    }
    //verificar se ja esta marcado
    int ijm= posicao_ja_marcada(jogo, linha, coluna);

    if(ijm != -1){ //indica que foi encontrada
        if(jogo->tipo_marcacao[ijm] == tipo){ //se a posicao ja foi marcada
            for(int i = ijm; i < jogo->qt_marcados - 1 ;i++ ){ //desmarcar se for do mesmo tipo
                jogo->tipo_marcacao[i] = jogo->tipo_marcacao[i+1];
                jogo->posicoes_marcadas[i][0] = jogo->posicoes_marcadas[i + 1][0];
                jogo->posicoes_marcadas[i][1] = jogo->posicoes_marcadas[i + 1][1];
            
            }
            jogo->qt_marcados--;
        }   
        else{//altera o tipo de marcacao
            jogo->tipo_marcacao[ijm] = tipo;
        }
        return;
    }
    jogo->qt_marcados++;
    //realocar os vetores, pois mudou a quantidade de marcacoes

    
    jogo->tipo_marcacao = realloc(jogo->tipo_marcacao,jogo->qt_marcados * sizeof(char));
    jogo->posicoes_marcadas = realloc(jogo->posicoes_marcadas,jogo->qt_marcados * sizeof(char*));


    //realocar a nova posicao
    jogo->posicoes_marcadas[jogo->qt_marcados - 1] = malloc(2 * sizeof(int));

    jogo->tipo_marcacao[jogo->qt_marcados - 1] = tipo;
    jogo->posicoes_marcadas[jogo->qt_marcados - 1][0] = linha;
    jogo->posicoes_marcadas[jogo->qt_marcados - 1][1] = coluna;
}  
int verificar_vitoria (JogoSumplete *jogo){

//funcao que ve se todas as posicoes a remover foram removidas
    for(int i = 0; i < jogo->qt_removidos; i++){
        int lin = jogo->posicoes_remover[i][0];     //percorrer posicoes que devem ser removidas
        int col = jogo->posicoes_remover[i][1];     //coordenadas das posicoes removidas
        int foi_remov = 0;                          //flag para ver se o jogador marcou essa posicao
        for (int j = 0; j < jogo->qt_marcados; j++) {
            if(jogo->posicoes_marcadas[j][0] == lin && 
                jogo->posicoes_marcadas[j][1] == col &&
                jogo->tipo_marcacao[j] == 'r'){     //verifica cada linha e coluna atras das removidas marcadas em r
                    foi_remov = 1; 
                    break;
            }
        }//percorre todas as posicoes que devems ser removidas e verifica

        if(!foi_remov){             //nem todas foram removidas, nao ganhou
            return 0;
        }
    }

    return 1; //todas as posicoes foram removidas corretamente, jogador ganhou

}


//FUNCAO DE DAR DICAS
void dar_dica(JogoSumplete *jogo){
for(int i = 0; i < jogo->qt_removidos; i++){//percorrer posicoes que devem ser removidas
    int lin = jogo->posicoes_remover[i][0];
    int col = jogo->posicoes_remover[i][1];



    int ja_marcada = (posicao_ja_marcada(jogo, lin, col)!= -1); //inicialmente marcada
    if(!ja_marcada){
        marcar_posicao(jogo, lin, col, 'r');
        return;
    }
}
printf("Nao foi possivel dar dicas!\n");

}

//FUNCAO DE RESOLVER O JOGO AUTOMATICAMENTE
void resolver_jogo (JogoSumplete *jogo){
    for(int i = 0; i < jogo->qt_removidos; i++){//percorrer posicoes que devem ser removidas
        int lin = jogo->posicoes_remover[i][0];
        int col = jogo->posicoes_remover[i][1];
        
        int ijm = posicao_ja_marcada(jogo, lin, col);
        //marcar todas posicoes corretas
        if (ijm == -1){ // se ainda nao foi marcada
            marcar_posicao(jogo, lin, col, 'r');
        }
         else if (jogo->tipo_marcacao[ijm] != 'r'){
            jogo->tipo_marcacao[ijm] = 'r';
         } 
    }
    
    printf("O jogo foi resolvido!");
}

