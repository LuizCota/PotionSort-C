#include "misc/modo_texto.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define Novo_jogo 'N'
#define Carregar_jogo 'C'
#define Rank_jogo 'R'
#define Salvar_jogo 'S'
#define Ajuda_jogo 'A'
#define Sair_jogo 'X'

void limpabuffer(void);

void novoJogo(void);
void menu(void);
void converteMaiusculo(char *popt);
void preencheMatriz(Partida jogo);
void mexeMatriz(int p, int q);

typedef struct{
	char nome[51];
	int nivel;
	int movimentos;
	int Nfrascos;
	int **frasco;
}Partida;

typedef struct{
	char nome[51];
	int nivel;
	int movimentos;
}Ranking;

srand(time(NULL));


int main(){

	menu();
	return 0;
}

// ============================ MENU =======================================

void menu(void){
	char menuopt = '0';

	do{
		printf("=====================================");
		printf("          POTION SORT - EM C          ");
		printf("=====================================");
		printf("\nN - Novo jogo");
		printf("\nC - Carregar jogo salvo");
		printf("\nR - Visualizar ranking");
		printf("\nS - Salvar");
		printf("\nA - Instruções");
		printf("\nX - Sair");
		printf("\nEscolha uma opção: ");
		scanf(" %c", &menuopt);

		converteMaiusculo(&menuopt);

		switch(menuopt){
			case Novo_jogo:
				novoJogo();
				break;
			case Carregar_jogo:
				
				break;
			case Rank_jogo:
				break;
			case Salvar_jogo:
				break;
			case Ajuda_jogo:
				break;
			case Sair_jogo:
				break;
			default:
				printf("\n\nComando invalido! Insira novamente.");
				sleep(1);
				system("clear");
		}
	}while(menuopt != Sair_jogo);
}

void converteMaiusculo(char *popt){
	if(*popt >= 97 && *popt <= 122){
		*popt = *popt-32;
	}
}

void limpabuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// ============================ NOVO JOGO =======================================

void novoJogo(void){
	Partida jogo;
	printf("\nDigite o nome do jogador: ");
	fgets(jogo.nome, sizeof(jogo.nome), stdin);
	limpabuffer();

	while(jogo.nivel != 1 && jogo.nivel != 2 && jogo.nivel != 3){
		printf("\n\nSelecione uma dificuldade:\n1- Facil\n2- Media\n3- Dificil");
		scanf("%d", &jogo.nivel);
		switch(jogo.nivel){
			case 1:
				jogo.Nfrascos = 5;
				break;
			case 2:
				jogo.Nfrascos = 7;
				break;
			case 3:
				jogo.Nfrascos = 9;
				break;
		}
	}

	jogo.frasco = calloc(4, sizeof(int *));
	for(int i=0; i<4; i++){
		jogo.frasco[i] = calloc(jogo.Nfrascos, sizeof(int));
	}

	preencheMatriz(jogo);
}

void preencheMatriz(Partida jogo){
	int cores[jogo.Nfrascos*4];

	for(int i=1; i<=(jogo.Nfrascos-2); i++){
		for(int j=0; j<4; j++){
			cores[j] = i;
		}
	}
}
