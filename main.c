#include <stdio.h>
#include <string.h>
#include<stdbool.h>
#include <ctype.h>
#include <time.h>
#include<stdlib.h>
#include "forca.h"
#define MAX 100

int main(){
    char secretWord[MAX], nome[MAX];
    int ganhou = 0, vidas;
    char chutes[26];
    int nChutesDados = 0;
    char continua = 'S';

    printf("Digite o seu nome: ");
    fgets(nome, MAX, stdin);  // armazena o nome do jogador 
    nome[strcspn(nome, "\n")] = '\0';

    while(continua == 'S'){
        vidas = 5;             // reinicia vidas
        nChutesDados = 0;      // reinicia contador de chutes
        carregarPalavras(secretWord); // armazena uma palavra aleatoria do palavars.txt para ser usada no jogo
        inicioJogo();
    
        do{
            imprimeLetra(secretWord, nChutesDados, chutes); // imprime o estado atual da palavra
            printf("               Vidas = %d\n", vidas);  // imprime o numero de vidas atual
            caracterChutado(chutes, &nChutesDados);        // armazena um novo chute de caracter
            vidas += numeroVidas(&nChutesDados, secretWord, chutes); // soma -1 a vidas cado tenha errado o carcater e soma 0 caso tenha acertado
            ganhou = jaGanhou(secretWord, nChutesDados, chutes); // ganhou recebe o status se o jogador ganhou o jogo
            if(ganhou){ // se ganhou
                imprimeLetra(secretWord, nChutesDados, chutes);
                mensagemVencedor(vidas, secretWord);
            }
            else{ // se nao ganhou
                desenharForca(vidas);
            }

        } while(!(vidas == 0) && ganhou == 0); // loop enquanto o jogador nao ganhou e as vidas forem maiores que 0

        if(vidas==0 && ganhou == 0){ // se perdeu
            printf("\n\nVIXE!\n");
            printf("Voce PERDEU o JOGO DA FORCA!   A palavra secreta era: %s\n\n\n", secretWord);
        }

        registrarResultado(nome, ganhou, vidas, secretWord); // registra no resltados.txt o resultado da partida com o nome do jogador
        printf("\n\nDeseja jogar novamente?  (S/N)");
        scanf(" %c", &continua);
        continua = toupper(continua);
 
    }

    return 0;
}