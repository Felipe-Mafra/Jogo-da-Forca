#ifndef FORCA_H
#define FORCA_H
#include<stdbool.h>

void carregarPalavras(char secretWord[]); 
int verificarLetra(char chutes[], int ultimoChute); 
void imprimeLetra(char secretWord[], int tentativas, char chutes[]);
void registrarResultado(char nome[], int ganhou, int vidas, char secretWord[]);
void inicioJogo();
void caracterChutado(char chutes[], int *tentativas);
void desenharForca(int vidas);
int numeroVidas(int *nChutesDados, char secretWord[], char chutes[]);
int jaGanhou(char secretWord[], int nChutesDados, char chutes[]);
int encontrouOChute(char letra, int nChutesDados, char chutes[]);
void mensagemVencedor(int vidas, char secretWord[]);

#endif