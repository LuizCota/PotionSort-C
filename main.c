#include "misc/modo_texto.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N Novo_jogo
#define C Carregar_jogo
#define R Rank_jogo
#define S Salvar_jogo
#define A Ajuda_jogo
#define X Sair_jogo

void limpabuffer(void);

void novoJogo(void);
void menu(void);
void FconverteMaiusculo(char *popt);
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

void FconverteMaiusculo(char *popt){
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

	while(nivel != 1 || nivel != 2 || nivel != 3){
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
	for(int i=0; i<jogo.Nfrascos; i++){
		jogo.frasco[i] = calloc(jogo.Nfrascos, sizeof(int));
	}
}
