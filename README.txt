Este trabalho consiste na implementação de um jogo da forca em linguagem C.

O objetivo do jogador é acertar a palavra secreta, adivinhando as letras uma por uma. O jogador começa com 5 vidas. A cada erro (letra incorreta), perde uma vida.
Se as vidas chegarem a zero, o jogador perde a partida. Ao final de cada jogo, o resultado (nome do jogador, palavra sorteada e resultado da partida) é salvo no arquivo resultados.txt.

Regras do Jogo:
Palavra secreta sorteada no arquivo palavras.txt (exemplo: "ALGORITMO").

Cada erro tira 1 vida.

O jogador vence ao descobrir todas as letras antes de perder todas as vidas.

O jogo exibe visualmente a forca sendo "desenhada" a cada chute dado pelo jogador.

Como Compilar:
Abra o terminal (prompt ou bash) na pasta onde estão os arquivos e digite:
gcc main.c forca.c -o forca


Como Executar:
./forca   (Linux/Mac)  
forca.exe (Windows)


O arquivo palavras.txt deve conter no mínimo 30 palavras e estar no mesmo diretório do executável. O arquivo resultados.txt será criado/atualizado automaticamente.

Autor: Felipe de Oliveira Mafra


