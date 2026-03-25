#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arquivo.h"
#include "jogo.h"

//FUNCAO DE SALVAR O JOGO

void salvar_jogo(JogoSumplete *jogo, const char *nome_arquivo){
    char nome_completo[100];

    //grava o nome na string nome arquivo

    sprintf(nome_completo, "%s.sum", nome_arquivo);

    FILE *arquivo = fopen(nome_completo, "w");
    if(arquivo == NULL){
        printf("Nao foi possivel salvar o jogo!\n");
        return;
    }


//<dimensao do jogo>

    fprintf(arquivo, "%d\n", jogo->dimensao);

//<matriz do jogo>

    for (int i = 0; i < jogo->dimensao; i++) {
        for (int j = 0; j < jogo->dimensao; j++) {
            fprintf(arquivo, "%d", jogo->tabuleiro[i][j]);
            if(j < jogo->dimensao - 1){
                //adiciona espaco entre , menos a ultima
                fprintf(arquivo, " ");
            }
        }
        fprintf(arquivo,"\n");
    }


//<soma das linhas>
     for (int i = 0; i < jogo->dimensao; i++) {
        fprintf(arquivo, "%d",jogo->soma_linhas[i]);
        if(i< jogo->dimensao - 1){
            //adiciona espaco entre as linhas, menos a ultima
            fprintf(arquivo, " ");
        }
     }
     fprintf(arquivo, "\n");


// <soma das colunas>
     for (int i = 0; i < jogo->dimensao; i++) {
        fprintf(arquivo, "%d",jogo->soma_colunas[i]);
        if(i< jogo->dimensao - 1){
            //adiciona espaco entre as linhas, menos a ultima
            fprintf(arquivo, " ");
        }
     }
     fprintf(arquivo, "\n");

//<qt de posicoes a remover>
     fprintf(arquivo, "%d\n",jogo->qt_removidos);

//<posicoes a remover>
     for(int i = 0; i < jogo->qt_removidos; i++){
        fprintf(arquivo, "%d %d\n", jogo->posicoes_remover[i][0],jogo->posicoes_remover[i][1]);
     }

//<qt de posicoes marcadas>
    fprintf(arquivo, "%d\n", jogo->qt_marcados);

//<posicoes a marcar>
    for (int i = 0; i < jogo->qt_marcados; i++) {
        fprintf(arquivo, "%c %d %d\n",jogo->tipo_marcacao[i],jogo->posicoes_marcadas[i][0],jogo->posicoes_marcadas[i][1]);
}

//<nome do jogador>
     fprintf(arquivo, "%s\n", jogo->nome_jogador);

//<tempo de jogo>
     fprintf(arquivo, "%d\n", jogo->tempo_jogo);


//FECHAR ARQUIVO E MENSAGEM DE SALVO
     fclose(arquivo);
     printf("Jogo salvo!");

    }



//FUNCAO QUE CARREGA O JOGO

JogoSumplete* carregar_jogo(const char *nome_arquivo) {

//salva o nome do jogador

    char nome_completo[100];
    sprintf(nome_completo, "%s.sum", nome_arquivo);


//nao encontra arquivo para carregar

    FILE *arquivo = fopen(nome_completo, "r");
    if(arquivo == NULL){
        printf("Nao foi possivel carregar o jogo!\n");
        return NULL;
    }


//le a dimensao e retorna mensagem de erro caso dimensao invalida

    int dimensao;
    if (fscanf(arquivo, "%d", &dimensao) != 1) {
        printf("Erro: dimensão inválida!\n");
        fclose(arquivo);
        return NULL;
    }


//cria a estrutura pro jogo

JogoSumplete *jogo = criar_jogo(dimensao);
    if (jogo == NULL) {
        fclose(arquivo);
        return NULL;
    }

//lendo a matriz do tabuleiro

    for(int i = 0; i < dimensao; i++){
        for(int j = 0; j < dimensao; j++){
            if(fscanf(arquivo,"%d", &jogo->tabuleiro[i][j]) != 1){
                printf("Erro: tabuleiro invalido!\n");
                liberar_jogo(jogo);
                fclose(arquivo);
                return NULL;
            }
        }
    }


//ler a soma das linhas 

    for(int i = 0; i < dimensao; i++){
        if(fscanf(arquivo, "%d", &jogo->soma_linhas[i]) != 1){
            printf("Erro: Soma das linhas invalidas!\n");
            liberar_jogo(jogo);
            fclose(arquivo);
            return NULL;
        }
    }


//ler a soma das colunas

    for(int i = 0; i < dimensao; i++){
        if(fscanf(arquivo, "%d", &jogo->soma_colunas[i]) != 1){
            printf("Erro: Soma das colunas invalidas!\n");
            liberar_jogo(jogo);
            fclose(arquivo);
            return NULL;
        }
    }


//ler numero de posicoes a serem removidas
    if (fscanf(arquivo, "%d", &jogo->qt_removidos) != 1) {
        printf("Erro:numero de posições inválido!\n");
        liberar_jogo(jogo);
        fclose(arquivo);
        return NULL;
    }

//ler posicoes a remover e alocar (pois depende do nivel do jogo)

//alocando

    jogo->posicoes_remover = malloc(jogo->qt_removidos * sizeof(int*));
        for(int i = 0; i < jogo->qt_removidos; i++){
            jogo->posicoes_remover[i] = malloc (2 * sizeof(int));
            
//ler as posicoes   

            if(fscanf(arquivo, "%d %d", &jogo->posicoes_remover[i][0], &jogo->posicoes_remover[i][1]) != 2){
                printf("Erro: posicoes a remover invalidas!\n");
                liberar_jogo(jogo);
                fclose(arquivo);
                return NULL;
            }
        }

//LER O NUMERO DE POSICOES MARCADAS
    if(fscanf(arquivo, "%d", &jogo->qt_marcados) != 1){
        printf("Erro: quantidade marcada invalida!\n");
        liberar_jogo(jogo);
        fclose(arquivo);
        return NULL;
    }

//ler posicoes marcadas e alocar

//alocando

   if (jogo->qt_marcados > 0) {
        jogo->tipo_marcacao = (char*)malloc(jogo->qt_marcados * sizeof(char));
        jogo->posicoes_marcadas = (int**)malloc(jogo->qt_marcados * sizeof(int*)); 

        //lendo as posicoes a marcar

        for (int i = 0; i < jogo->qt_marcados; i++) {
            jogo->posicoes_marcadas[i] = (int*)malloc(2 * sizeof(int));
            if (fscanf(arquivo, " %c %d %d", 
                       &jogo->tipo_marcacao[i],
                       &jogo->posicoes_marcadas[i][0], 
                       &jogo->posicoes_marcadas[i][1]) != 3) {
                printf("Erro: marcacao invalida!\n");
                liberar_jogo(jogo);
                fclose(arquivo);
                return NULL;
            }
        }
    }


//ler o nome do jogador

    if(fscanf(arquivo, "%s", jogo->nome_jogador) != 1){
        printf("Erro: nome invalido!\n");
        liberar_jogo(jogo);
        fclose(arquivo);
        return NULL;

    }


//ler o tempo de jogo

    if(fscanf(arquivo, "%d", &jogo->tempo_jogo) != 1){
        printf("Erro: tempo de jogo invalido!\n");
        liberar_jogo(jogo);
        fclose(arquivo);
        return NULL;
    }

    //fechar jogo e imprimir que foi salvo
    fclose(arquivo);
    printf("Jogo carregado!\n");


    return jogo;
}