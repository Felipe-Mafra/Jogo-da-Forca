#include <stdio.h>
#include "forca.h"
#include<stdbool.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include<stdlib.h>


void inicioJogo(){  // imprime a mensagem de inicio de jogo
    printf("\n\n");
    printf("*************************************\n\n");
    printf("            JOGO DA FORCA            \n\n");
    printf("*************************************\n\n");

}

void carregarPalavras(char secretWord[]){ // escolhe palavra aleatoria do arquivo palavras.txt

    FILE *file = fopen("palavras.txt", "r");
    srand(time(NULL));

    int nDePalavras, escolhida;
    fscanf(file, "%d", &nDePalavras);
    escolhida = rand() % nDePalavras;

    for(int i = 0; i <= escolhida; i++){
        fscanf(file, "%s", secretWord);
    }

    fclose(file);
}

void imprimeLetra(char secretWord[], int nChutesDados, char chutes[]){

    for(int i = 0; i < strlen(secretWord); i++){
            if(encontrouOChute(secretWord[i], nChutesDados, chutes)){ // se encontrou a letra imprime ela
                printf("%c ", secretWord[i]);
            }
            else{       // se nao encontrou imprime o underline
                printf("_ ");
            }
        }
}

int encontrouOChute(char letraDaSecretWord, int nChutesDados, char chutes[]){ // verifica se encontrou a letra da palavra secreta
    int encontrou = 0;

    for(int j = 0; j < nChutesDados; j++){
        if(chutes[j] == letraDaSecretWord){
            encontrou = 1;
            break;
        }
    }
    return encontrou;
}

void caracterChutado(char chutes[], int *nChutesDados){ // armazena o chute em uma string de chutes
                                                    
    char chute;
    scanf(" %c", &chute);

    chutes[*nChutesDados] = toupper(chute); // se nao for numero
    if(!(chute >= '0' && chute <= '9')){
        (*nChutesDados)++;
    }
    else{
        chute = 0; // se for numero ele e convertido no numero 0
        printf("Numeros sao invalidos no jogo da forca, digite uma letra na proxima tentativa.");
    }
} 

int numeroVidas(int *nChutesDados, char secretWord[], char chutes[]){
    int existe = 0, repetido = 0;
    int ultimoChute = (*nChutesDados) - 1;

    for(int j = 0; j < strlen(secretWord); j++){
        if(chutes[ultimoChute] == secretWord[j]){// verifica se existe o caractere digitado na palavra secreta
            existe = 1;
            break;
        }
    }

    if(!existe){   // se nao existe

        repetido = verificarLetra(chutes, ultimoChute); // verifica se a letra ja foi digitada antes

        if(repetido){  // se eh repetido

            printf("\nVoce ja digitou essa letra, digite uma diferente!\n");
            return 0;

        }
        else{ // se nao eh repetido
            if(chutes[ultimoChute] == 0){ // se voce digitou um numero ele foi converito para zero
                return 0;                 // e nao foi subtraido uma vida

            }
            else{   // se nao existe na palavra e voce nao digitou antes e nao eh numero
                printf("\nVoce perdeu uma vida!\n\n");
                return -1;
            }
        } 
    }
    else{  // se existe na palavra
        repetido = verificarLetra(chutes, ultimoChute); // verifica se voce ja digitou uma letra correta

        if(repetido){
            printf("\nVoce ja digitou essa letra, digite uma diferente!\n");
            return 0;

        }
        else{
            return 0;  
        }
    }
}

int verificarLetra(char chutes[], int ultimoChute){ // verifica se voce ja digitou uma caractere
    for(int i = 0; i < ultimoChute; i++){
        if(chutes[ultimoChute] == chutes[i]){
            return 1;
        }
    }
    return 0;
}

int jaGanhou(char secretWord[], int nChutesDados, char chutes[]){ // verifica se voce ganhou o jogo
    for(int i = 0; i < strlen(secretWord); i++){
        if(!encontrouOChute(secretWord[i], nChutesDados, chutes)){
            return 0;
        }
    }
    return 1;
}

void mensagemVencedor(int vidas, char secretWord[]){ // exibe a mensagem de vencedor na tela
    printf("               Vidas = %d\n", vidas);
    printf("\n\nPARABENS!\n");
    printf("Voce GANHOU o JOGO DA FORCA!   A palavra secreta era: %s\n\n\n", secretWord);
}

void registrarResultado(char nome[], int ganhou, int vidas, char secretWord[]){  // registra o nome do jogador e o resultado no resultado.txt
    FILE *file = fopen("resultados.txt", "a");
    if(ganhou == 1 && vidas > 0){
        fprintf(file,"%s, Palavra: %s, Ganhou\n", nome, secretWord);
    }
    else if (ganhou == 0 && vidas == 0){
        fprintf(file,"%s, Palavra: %s, Perdeu\n", nome, secretWord);
    }

    fclose(file);
}

void desenharForca(int vidas){ // eh a funcao que imprime o desenho da forca de acordo com a 
    printf("\n");              // quantidade de vidas que o jogador tem

    if(vidas == 5){
        printf("   _______\n");
        printf("  |       |\n");
        printf("  |        \n");
        printf("  |        \n");
        printf("  |        \n");
        printf("  |        \n");
        printf("  |        \n");
    }
    else if(vidas == 4){
        printf("   _______\n");
        printf("  |       |\n");
        printf("  |      (_)\n");
        printf("  |        \n");
        printf("  |        \n");
        printf("  |        \n");
        printf("  |        \n");
    }
    else if(vidas == 3){
        printf("   _______\n");
        printf("  |       |\n");
        printf("  |      (_)\n");
        printf("  |       | \n");
        printf("  |        \n");
        printf("  |        \n");
        printf("  |        \n");
    }
    else if(vidas == 2){
        printf("   _______\n");
        printf("  |       |\n");
        printf("  |      (_)\n");
        printf("  |       | \n");
        printf("  |      /  \n");
        printf("  |        \n");
        printf("  |        \n");
        

    }
    else if(vidas == 1){
        printf("   _______\n");
        printf("  |       |\n");
        printf("  |      (_)\n");
        printf("  |      /|\n");
        printf("  |      /  \n");
        printf("  |        \n");
        printf("  |        \n");
    }
    else if(vidas == 0){
        printf("   _______\n");
        printf("  |       |\n");
        printf("  |      (_)\n");
        printf("  |      /|\\\n");
        printf("  |      / \\\n");
        printf("  |        \n");
        printf("  |        \n");
        printf("\nVOCE PERDEU!\n");
    }
    printf("\n\n");
}



