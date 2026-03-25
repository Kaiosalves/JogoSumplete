#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "comandos.h"
#include "jogo.h"
#include "visual.h"
#include "arquivo.h"
#include "ranking.h"



//FUNCAO QUE EXECUTA COMANDOS DO MENU

int comando_menu(char *comando, JogoSumplete **jogo_atual, Ranking *ranking, time_t *inicio_jogo){
 
//COMANDO SAIR

    if(strcmp(comando, "sair")== 0 || strcmp(comando, "SAIR")== 0 ){ //se o que for digitado foi sair
        if(*jogo_atual != NULL){ //se existe um jogo aberto
            printf("Deseja salvar o jogo? Digite s ou n.:");    
            char resp;
            scanf(" %c", &resp);

//se quiser salvar, pede o nome do arquivo e armazena
            if(resp == 's' || resp == 'S'){
                char nome_arq[5];
                printf("nome do arquivo:");
                scanf("%s", nome_arq);

//atualiza o tempo de jogo antes de salvar
                if(*inicio_jogo != 0){
//soma o tempo do jogo atual com o tempo do jogo total ja salvo
                    (*jogo_atual)->tempo_jogo += (int)difftime(time(NULL), *inicio_jogo);
                }
//salva o jogo
                salvar_jogo(*jogo_atual, nome_arq);
            }
            liberar_jogo(*jogo_atual);
            *jogo_atual = NULL; // para nao entrar no looping dnv
        }
        salvar_ranking(ranking);
        printf("\nAte o proximo jogo!\n\n");
        return 0;
    }



//COMANDO NOVO


    else if(strcmp(comando, "novo")== 0 || strcmp(comando, "NOVO")== 0 ){
        if(*jogo_atual != NULL){
            printf("existe um jogo em aberto, criar novo? Digite s ou n:");
            char resp;
            scanf(" %c",&resp);
            if(resp == 'n' || resp == 'N'){
                return 1;
            }
            liberar_jogo(*jogo_atual);
            *jogo_atual = NULL;
        }

//escanear nome do jogador e nivel do jogo

        char nome[50];
        char nivel;
        
        printf("Digite o nome do jogador (Max 50 caracteres): ");

        int c;
        while((c = getchar()) != '\n' && c != EOF);

//LER NOME DO USUARIO

        if(fgets(nome, sizeof(nome), stdin) != NULL){
            
//remover o \n
            nome[strcspn(nome, "\n")] = 0;

                if(strlen(nome) == 0){
                    printf("Digite um nome! \n");
                    return 1;

        } 
    }
    else{
        printf("Erro: nome invalido!\n");
        return 1;
    }

        
//ler nome dificulade
        printf("Digite o nível de dificuldade:\n");
        printf("  F - Fácil (3x3)\n");
        printf("  M - Médio (5x5)\n");
        printf("  D - Difícil (7x7)\n");
        printf("Nível: ");
        scanf(" %c", &nivel);
        
//definir a dimensao do jogo

        int dimensao;
        if (nivel == 'F' || nivel == 'f') {
            dimensao = 3;
        } 
        else if (nivel == 'M' || nivel == 'm') {
            dimensao = 5;
        } 
        else if (nivel == 'D' || nivel == 'd') {
            dimensao = 7;
        } 
        else {
            printf("Nível inválido! Use F, M ou D.\n");
            return 1;
        }

        *jogo_atual = criar_jogo(dimensao);
        if(*jogo_atual == NULL){
            return 1;
        }
//Gera o tabuleiro aleatorio
        gerar_tabuleiro_aleatorio(*jogo_atual);

//copia o nome do jogador da variavel nome para a struct
        strcpy((*jogo_atual)->nome_jogador, nome);
        *inicio_jogo = time(NULL);
        printf("\n");
        limpar_tela();
        printf("Jogo criado com sucesso!\n");

//chama interface de comandos iniciais
        exibir_comandos();
    
//imprime o tabuleiro
        imprimir_tabuleiro(*jogo_atual);

        }



//COMANDO CARREGAR

    else if (strcmp(comando, "CARREGAR")== 0 || strcmp(comando, "carregar")== 0 ){
        char nome_arq[50];
        printf("Nome do arquivo: ");
        scanf("%s", nome_arq);

        if(*jogo_atual != NULL){ //valida 
            liberar_jogo(*jogo_atual);
        }

//carrega o jogo atual

        *jogo_atual = carregar_jogo(nome_arq);
        if (*jogo_atual != NULL){
            *inicio_jogo = time(NULL); // zera o tempo
            exibir_comandos(); // exibe tela de comandos
            limpar_tela();
            imprimir_tabuleiro(*jogo_atual); //imprime tabuleiro
        }
    }

//COMANDO RANKING

    else if(strcmp(comando, "ranking")== 0 || strcmp(comando, "RANKING")== 0 ){
        limpar_tela();
        exibir_ranking(ranking);

    }


//COMANDO AJUDA

    else if(strcmp(comando, "AJUDA")== 0 || strcmp(comando, "ajuda")== 0 ){

        if(*jogo_atual != NULL){ // se jogo aberto
            exibir_comandos();
        }

        else{
            exibir_menu();
        }
    }


// validar se o comando digitado foi um desses
    else{
        printf("Comando invalido!\n");
    }


    return 1;
}



//FUNCAO QUE EXECUTA COMANDOS DURANTE O JOGO

int comando_jogo (char *comando, JogoSumplete *jogo, time_t *inicio_jogo) {

//COMANDO ADICIONAR

    if(strcmp(comando, "marcar")== 0 || strcmp(comando, "MARCAR")== 0 ){
        int lin, col;
        if(scanf("%d %d", &lin, &col) != 2){
            printf("Erro; formato invalido!\n");

//limpar buffer
            while (getchar() != '\n');
            return 1;
        }

//marcar as posicoes
        marcar_posicao(jogo, lin-1, col -1, 'a');

        limpar_tela();
//imprime
        imprimir_tabuleiro(jogo);

// retorna 1 se continua o jogo, retorna 2 se jogo venceu        

        if(verificar_vitoria(jogo)){
            return 2;
        }
    }

//COMANDO REMOVER

    else if(strcmp(comando, "REMOVER")== 0 || strcmp(comando, "remover")== 0 ){
        int lin, col;
        if(scanf("%d %d", &lin, &col) != 2){
            printf("Erro: formato invalido!\n");

//limpar buffer
            while (getchar() != '\n');
            return 1;
        }

//marcar as posicoes
        marcar_posicao(jogo, lin-1, col -1, 'r');

        limpar_tela();
//imprime
        imprimir_tabuleiro(jogo);

// retorna 1 se continua o jogo, retorna 2 se jogo venceu        

        if(verificar_vitoria(jogo)){
            return 2;
        }
    }

//COMANDO DICA
    else if(strcmp(comando, "dica")== 0 || strcmp(comando, "DICA")== 0 ){
        dar_dica (jogo);

        limpar_tela();
        imprimir_tabuleiro(jogo);

        if(verificar_vitoria(jogo)){
            return 2;
        }
    }


//COMANDO RESOLVER
    else if(strcmp(comando, "RESOLVER")== 0 || strcmp(comando, "resolver")== 0 ){
        resolver_jogo(jogo);

        limpar_tela();
        imprimir_tabuleiro(jogo);
        return 2;
    }


//COMANDO SALVAR
    else if (strcmp(comando, "salvar")== 0 || strcmp(comando, "SALVAR")== 0 ) {
        char nome_arq[50];
        if(scanf("%s",nome_arq) !=1){
            printf("Erro: nome do arquivo invalido!\n");
            return 1;

    }

//atualizar o tempo

    jogo->tempo_jogo += (int)difftime(time (NULL), *inicio_jogo);
    *inicio_jogo = time(NULL);

//salvar jogo

    salvar_jogo(jogo, nome_arq);
    }

//COMANDO AJUDA
    else if(strcmp(comando, "ajuda")== 0 || strcmp(comando, "AJUDA")== 0 ){
        exibir_comandos();
    }

//COMANDO SAIR
    else if (strcmp(comando, "sair")== 0 || strcmp(comando, "SAIR")== 0 ) {
        printf("Deseja salvar o jogo ? Digite s ou n: ");
        char resp;
        scanf(" %c", &resp);

        if (resp == 's' || resp == 'S') {
            char nome_arq[50];
            printf("Nome do arquivo: ");
            scanf("%s", nome_arq);
        

//atualizar tempo

            jogo->tempo_jogo += (int)difftime(time (NULL), *inicio_jogo);

            salvar_jogo(jogo, nome_arq);
        }

        return 0;
    }

    else{
        printf("Comando invalido!\n");

    }

    return 1;
    
}

