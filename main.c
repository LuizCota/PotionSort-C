//#include "misc/modo_texto.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>


#define Capacidade 4
#define NomeMAX 51
#define RankMAX 10
#define Arquivo_rank "ranking.rnk"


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


void limpabuffer(void);
void novoJogo(Partida *jogo);
void menu(void);
void preencheMatriz(Partida *jogo);
void mexeMatriz(Partida *jogo, int origem, int dest);
int encontraTopo(Partida *jogo, int qualFrasco);
void printaMatriz(Partida *jogo);
int validaMovimento(Partida *jogo, int origem, int dest);


int main(){
	srand(time(NULL));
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


		switch(menuopt){
			case 'N':
				novoJogo(&jogo);
				break;
			case 'C':
				
				break;
			case 'R':
				break;
			case 'S':
				break;
			case 'A':
				break;
			case 'X':
				break;
			default:
				printf("\n\nComando invalido! Insira novamente.");
				sleep(1);
				system("clear");
		}
	}while(menuopt != Sair_jogo);
}


void limpabuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// ============================ NOVO JOGO =======================================

void novoJogo(Partida *jogo){
	jogo = {0};
	limpabuffer();
	printf("\nDigite o nome do jogador: ");
	fgets(jogo->nome, sizeof(jogo->nome), stdin);
	jogo->nome[strcspn(jogo->nome, "\n")] = '\0';

	while(jogo->nivel != 1 && jogo->nivel != 2 && jogo->nivel != 3){
		printf("\n\nSelecione uma dificuldade:\n1- Facil\n2- Media\n3- Dificil");
		scanf("%d", &jogo->nivel);
		switch(jogo->nivel){
			case 1:
				jogo->Nfrascos = 5;
				break;
			case 2:
				jogo->Nfrascos = 7;
				break;
			case 3:
				jogo->Nfrascos = 9;
				break;
		}
	}

	jogo->frasco = calloc(4, sizeof(int *));
	for(int i=0; i<4; i++){
		jogo->frasco[i] = calloc(jogo->Nfrascos, sizeof(int));
	}

	preencheMatriz(jogo);
	printaMatriz(jogo);
	mexeMatriz(jogo);
}

void preencheMatriz(Partida *jogo){
	
	//declaração vetor, tamanho e indice de troca
	int tamanho = 4*(jogo->Nfrascos-2);
	int cores[tamanho];
	

	//atribuir valores
	for(int i=1; i<=(jogo->Nfrascos - 2); i++){
		for(int j=0; j<4; j++){
			cores[4 * (i - 1) + j] = i;
		}
	}

	// embaralhar vetor cores
	for(int i = tamanho - 1; i > 0; i--){
		int troca = rand() % (i + 1);
	    int aux = cores[i];
	    
	    cores[i] = cores[troca];
	    cores[troca] = aux;
	}


	//preencher matriz com cores[]
	for(int j=0; j<jogo->Nfrascos-2; j++){
		for(int i=0; i<4; i++){
			jogo->frasco[i][j] = cores[4*j+i];
		}
	}
}

int encontraTopo(Partida *jogo, int qualFrasco){
	for(int i=0; i<4; i++){
		int posCor = jogo->frasco[i][qualFrasco];
		if(posCor != 0){
			return i; // RETORNA LINHA DO TOPO
		}
	}
	return -1; //FRASCO VAZIO: RETORNA -1
}

void mexeMatriz(Partida *jogo){
	int origem, dest;

	printf("\n\nDigite o frasco de origem e o destino: ");
	scanf("%d %d", &origem, &dest);

	if(validaMovimento(jogo, origem, dest)){
		int indiceOrigem = origem - 1;
		int indiceDest = dest - 1;

		// topo frascos
		int topoOrigem = encontraTopo(jogo, indiceOrigem);
		int topoDest = encontraTopo(jogo, indiceDest);

		int posicaoDest;
		if(topoDest == -1) posicaoDest = 3;
		else posicaoDest = topoDest - 1;

		// mover
		jogo->frasco[posicaoDest][indiceDest] = jogo->frasco[topoOrigem][indiceOrigem];
		jogo->frasco[topoOrigem][indiceOrigem] = 0;

		jogo->movimentos++;

	}
}

int validaMovimento(Partida *jogo, int origem, int dest){
	/*
	validar jogadas:
		1. Verificar se os índices são válidos.
		2. Verificar se origem e destino são diferentes.
		3. Encontrar o topo da origem e do destino.
		4. Verificar se a origem está vazia.
		5. Verificar se o destino está cheio.
		6. Verificar se as cores são compatíveis.
	*/

	// origem n existe
	if(origem < 1 || origem > jogo->Nfrascos){
		printf("Origem não existe!");
		return 0;
	}

	// dest n existe
	if(dest < 1 || dest > jogo->Nfrascos){
		printf("Destino não existe!");
		return 0;
	}

	// origem = dest
	if(dest == origem){
		printf("Origem e destino são iguais!");
		return 0;
	}

	int indiceOrigem = origem - 1;
	int indiceDest = dest - 1;

	int topoOrigem = encontraTopo(jogo, indiceOrigem);
	int topoDest = encontraTopo(jogo, indiceDest);

	// origem vazia
	if(topoOrigem == -1){
		printf("Origem vazia!");
		return 0;
	}

	// dest cheio
	if(topoDest == 0){
		printf("Destino cheio!");
		return 0;
	}

	// cor dest = cor origem
	if(topoDest != -1 && jogo->frasco[topoOrigem][indiceOrigem] != jogo->frasco[topoDest][indiceDest]){
		printf("Cor do frasco de origem é diferente do destino!");
		return 0;
	}

	return 1;
}

void printaMatriz(Partida *jogo){
	for(int i=0; i<4; i++){
		for(int j=0; j<jogo->Nfrascos; j++){
			printf("%d ", jogo->frasco[i][j]);
		}
		printf("\n");
	}
}