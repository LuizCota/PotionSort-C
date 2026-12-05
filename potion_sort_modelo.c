/*
 * MODELO DE ESTUDO - POTION SORT
 * Nome: PREENCHA SEU NOME
 * Matrícula: PREENCHA SUA MATRÍCULA
 *
 * Compilação (ajuste o caminho da biblioteca):
 * gcc main.c -o potion
 *
 * Observação: este modelo usa a biblioteca modo_texto.h fornecida
 * pelo aluno. A geração aleatória abaixo distribui corretamente as
 * cores, mas uma permutação aleatória não garante, por si só, que
 * toda configuração seja solucionável. Veja os comentários no final.
 */

#include "misc/modo_texto.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define CAPACIDADE 4
#define MAX_NOME 51
#define MAX_RANKING 10
#define ARQUIVO_RANKING "ranking.rnk"

#define OP_NOVO 'N'
#define OP_CARREGAR 'C'
#define OP_RANKING 'R'
#define OP_SALVAR 'S'
#define OP_AJUDA 'A'
#define OP_SAIR 'X'

typedef struct {
    char nome[MAX_NOME];
    int nivel;
    int movimentos;
    int Nfrascos;
    int **frasco;
} Partida;

typedef struct {
    char nome[MAX_NOME];
    int nivel;
    int movimentos;
} Ranking;

typedef struct {
    int origem;
    int destino;
    int posOrigem;
    int posDestino;
    int valor;
} Jogada;

typedef struct {
    Jogada *dados;
    int quantidade;
    int capacidade;
} Historico;

/* ---------- Protótipos ---------- */

void converteMaiusculo(char *opcao);
void limpaEntrada(void);
int leInteiro(const char *mensagem, int minimo, int maximo);
void leTexto(const char *mensagem, char *destino, int tamanho);

int AlocaJogos(Partida *jogo);
void liberaJogo(Partida *jogo);
void configuraNivel(Partida *jogo);
void geraFrascos(Partida *jogo);
void embaralha(int *vetor, int tamanho);

int topo(const int *frasco);
int movimentoValido(const Partida *jogo, int origem, int destino);
int realizaMovimento(Partida *jogo, Historico *hist,
                     int origem, int destino);
int desfazJogada(Partida *jogo, Historico *hist);
int verificaVitoria(const Partida *jogo);

void iniciaHistorico(Historico *hist);
void liberaHistorico(Historico *hist);
int registraJogada(Historico *hist, Jogada jogada);
void mostraHistorico(const Historico *hist);

void imprimeCor(int valor);
void mostraFrascos(const Partida *jogo);
void mostraAjuda(void);
void executaPartida(Partida *jogo);

int salvaPartida(const Partida *jogo, const char *arquivo);
int carregaPartida(Partida *jogo, const char *arquivo);
int leRanking(Ranking ranking[]);
int gravaRanking(const Ranking ranking[], int quantidade);
int comparaRanking(const Ranking *a, const Ranking *b);
void atualizaRanking(const Partida *jogo);
void mostraRanking(void);

int novaPartida(Partida *jogo);
int menu(Partida *jogo);
void menuPrincipal(void);

/* ---------- Entrada e utilitários ---------- */

void converteMaiusculo(char *opcao) {
    *opcao = (char)toupper((unsigned char)*opcao);
}

void limpaEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int leInteiro(const char *mensagem, int minimo, int maximo) {
    int valor;
    int resultado;

    for (;;) {
        printf("%s", mensagem);
        resultado = scanf("%d", &valor);

        if (resultado == 1) {
            limpaEntrada();
            if (valor >= minimo && valor <= maximo)
                return valor;
        } else {
            limpaEntrada();
        }

        printf("Entrada invalida. Digite um numero entre %d e %d.\n",
               minimo, maximo);
    }
}

void leTexto(const char *mensagem, char *destino, int tamanho) {
    printf("%s", mensagem);

    if (fgets(destino, tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return;
    }

    destino[strcspn(destino, "\n")] = '\0';

    /* Descarta eventual sobra quando a entrada excede o vetor. */
    if (strlen(destino) == (size_t)tamanho - 1)
        limpaEntrada();
}

/* ---------- Alocação e configuração ---------- */

int AlocaJogos(Partida *jogo) {
    jogo->frasco = calloc((size_t)jogo->Nfrascos, sizeof(int *));
    if (jogo->frasco == NULL)
        return 0;

    for (int i = 0; i < jogo->Nfrascos; i++) {
        jogo->frasco[i] = calloc(CAPACIDADE, sizeof(int));

        if (jogo->frasco[i] == NULL) {
            for (int j = 0; j < i; j++)
                free(jogo->frasco[j]);

            free(jogo->frasco);
            jogo->frasco = NULL;
            return 0;
        }
    }

    return 1;
}

void liberaJogo(Partida *jogo) {
    if (jogo == NULL || jogo->frasco == NULL)
        return;

    for (int i = 0; i < jogo->Nfrascos; i++)
        free(jogo->frasco[i]);

    free(jogo->frasco);
    jogo->frasco = NULL;
}

void configuraNivel(Partida *jogo) {
    printf("\nNIVEIS\n");
    printf("1 - Facil (3 cores, 5 frascos)\n");
    printf("2 - Medio (5 cores, 7 frascos)\n");
    printf("3 - Dificil (7 cores, 9 frascos)\n");

    jogo->nivel = leInteiro("Escolha: ", 1, 3);
    jogo->Nfrascos = 3 + 2 * jogo->nivel;
    jogo->movimentos = 0;
}

void embaralha(int *vetor, int tamanho) {
    for (int i = tamanho - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int aux = vetor[i];
        vetor[i] = vetor[j];
        vetor[j] = aux;
    }
}

void geraFrascos(Partida *jogo) {
    int cores = jogo->Nfrascos - 2;
    int total = cores * CAPACIDADE;
    int *vetor = malloc((size_t)total * sizeof(int));

    if (vetor == NULL) {
        printf("Falha ao alocar vetor temporario.\n");
        return;
    }

    for (int cor = 1; cor <= cores; cor++) {
        for (int k = 0; k < CAPACIDADE; k++)
            vetor[(cor - 1) * CAPACIDADE + k] = cor;
    }

    embaralha(vetor, total);

    for (int i = 0; i < cores; i++) {
        for (int j = 0; j < CAPACIDADE; j++)
            jogo->frasco[i][j] = vetor[i * CAPACIDADE + j];
    }

    /* Os dois frascos extras permanecem vazios (calloc). */
    free(vetor);
}

/* ---------- Regras e movimentação ---------- */

/*
 * Convenção da matriz:
 * índice 0 = topo; índice 3 = fundo.
 * Um frasco válido fica preenchido continuamente a partir do fundo.
 */
int topo(const int *frasco) {
    for (int i = 0; i < CAPACIDADE; i++) {
        if (frasco[i] != 0)
            return i;
    }
    return -1;
}

int movimentoValido(const Partida *jogo, int origem, int destino) {
    int pOrigem, pDestino;

    if (origem < 0 || origem >= jogo->Nfrascos ||
        destino < 0 || destino >= jogo->Nfrascos ||
        origem == destino)
        return 0;

    pOrigem = topo(jogo->frasco[origem]);
    if (pOrigem == -1)
        return 0;

    /* Cheio se a primeira posição (topo) estiver ocupada. */
    if (jogo->frasco[destino][0] != 0)
        return 0;

    pDestino = topo(jogo->frasco[destino]);

    if (pDestino == -1)
        return 1;

    return jogo->frasco[origem][pOrigem] ==
           jogo->frasco[destino][pDestino];
}

void iniciaHistorico(Historico *hist) {
    hist->dados = NULL;
    hist->quantidade = 0;
    hist->capacidade = 0;
}

void liberaHistorico(Historico *hist) {
    free(hist->dados);
    iniciaHistorico(hist);
}

int registraJogada(Historico *hist, Jogada jogada) {
    if (hist->quantidade == hist->capacidade) {
        int novaCapacidade = (hist->capacidade == 0)
                            ? 10 : hist->capacidade * 2;

        Jogada *novo = realloc(
            hist->dados,
            (size_t)novaCapacidade * sizeof(Jogada)
        );

        if (novo == NULL)
            return 0;

        hist->dados = novo;
        hist->capacidade = novaCapacidade;
    }

    hist->dados[hist->quantidade++] = jogada;
    return 1;
}

int realizaMovimento(Partida *jogo, Historico *hist,
                     int origem, int destino) {
    int pOrigem, pDestino;
    Jogada jogada;

    /* A interface recebe frascos numerados a partir de 1. */
    origem--;
    destino--;

    if (!movimentoValido(jogo, origem, destino)) {
        printf("Movimento invalido!\n");
        return 0;
    }

    pOrigem = topo(jogo->frasco[origem]);
    pDestino = topo(jogo->frasco[destino]);

    /* Se destino vazio, a peça entra no fundo; senão, acima do topo. */
    pDestino = (pDestino == -1) ? CAPACIDADE - 1 : pDestino - 1;

    jogada.origem = origem;
    jogada.destino = destino;
    jogada.posOrigem = pOrigem;
    jogada.posDestino = pDestino;
    jogada.valor = jogo->frasco[origem][pOrigem];

    /* Registra antes de alterar a matriz. */
    if (!registraJogada(hist, jogada)) {
        printf("Sem memoria para registrar a jogada.\n");
        return 0;
    }

    jogo->frasco[origem][pOrigem] = 0;
    jogo->frasco[destino][pDestino] = jogada.valor;
    jogo->movimentos++;

    return 1;
}

int desfazJogada(Partida *jogo, Historico *hist) {
    Jogada ultima;

    if (hist->quantidade == 0) {
        printf("Nao ha jogadas para desfazer.\n");
        return 0;
    }

    ultima = hist->dados[hist->quantidade - 1];

    /*
     * Como o histórico é uma pilha (LIFO), nenhuma jogada posterior
     * alterou esses pontos desde a jogada que será desfeita.
     */
    if (jogo->frasco[ultima.destino][ultima.posDestino] != ultima.valor ||
        jogo->frasco[ultima.origem][ultima.posOrigem] != 0) {
        printf("Estado inesperado: nao foi possivel desfazer.\n");
        return 0;
    }

    jogo->frasco[ultima.destino][ultima.posDestino] = 0;
    jogo->frasco[ultima.origem][ultima.posOrigem] = ultima.valor;

    hist->quantidade--;
    jogo->movimentos--;

    printf("Ultima jogada desfeita.\n");
    return 1;
}

int verificaVitoria(const Partida *jogo) {
    for (int i = 0; i < jogo->Nfrascos; i++) {
        int primeiro = jogo->frasco[i][0];

        if (primeiro == 0)
            continue;

        for (int j = 1; j < CAPACIDADE; j++) {
            if (jogo->frasco[i][j] != primeiro)
                return 0;
        }
    }

    return 1;
}

/* ---------- Interface ---------- */

void imprimeCor(int valor) {
    if (valor == 0)
        printf("     ");
    else
        printf("%s  %d  " COR_RESET, corPaleta(valor), valor);
}

void mostraFrascos(const Partida *jogo) {
    printf("\n                 POTION SORT\n");
    printf("                 TOPO (indice 0)\n\n");

    for (int i = 0; i < jogo->Nfrascos; i++) {
        printf("Frasco %d: |", i + 1);

        for (int j = 0; j < CAPACIDADE; j++) {
            imprimeCor(jogo->frasco[i][j]);
            printf("|");
        }

        printf("\n");
    }

    printf("\nMovimentos: %d\n", jogo->movimentos);
}

void mostraHistorico(const Historico *hist) {
    printf("\nHISTORICO\n");

    if (hist->quantidade == 0) {
        printf("Nenhuma jogada realizada.\n");
        return;
    }

    for (int i = 0; i < hist->quantidade; i++) {
        printf("%d. Frasco %d -> Frasco %d (cor %d)\n",
               i + 1,
               hist->dados[i].origem + 1,
               hist->dados[i].destino + 1,
               hist->dados[i].valor);
    }
}

void mostraAjuda(void) {
    printf("\nREGRAS\n");
    printf("- Cada frasco comporta quatro unidades.\n");
    printf("- So mova a unidade do topo do frasco de origem.\n");
    printf("- O destino deve estar vazio ou ter a mesma cor no topo.\n");
    printf("- Nao e permitido mover para um frasco cheio.\n");
    printf("- O objetivo e deixar cada frasco vazio ou com quatro\n");
    printf("  unidades da mesma cor.\n");
    printf("- Durante a partida: U desfaz, H mostra historico e 0 volta.\n");
}

/* ---------- Persistência da partida ---------- */

int salvaPartida(const Partida *jogo, const char *arquivo) {
    FILE *fp = fopen(arquivo, "w");

    if (fp == NULL) {
        printf("Nao foi possivel abrir o arquivo para salvar.\n");
        return 0;
    }

    /* O ponto após o nome segue o formato descrito no enunciado. */
    fprintf(fp, "%s.\n", jogo->nome);
    fprintf(fp, "%d\n", jogo->nivel);
    fprintf(fp, "%d\n", jogo->movimentos);

    for (int i = 0; i < jogo->Nfrascos; i++) {
        for (int j = 0; j < CAPACIDADE; j++)
            fprintf(fp, "%d ", jogo->frasco[i][j]);
        fprintf(fp, "\n");
    }

    fclose(fp);
    printf("Partida salva em %s.\n", arquivo);
    return 1;
}

int carregaPartida(Partida *jogo, const char *arquivo) {
    FILE *fp = fopen(arquivo, "r");
    char linha[MAX_NOME + 4];
    Partida temporaria = {0};

    if (fp == NULL) {
        printf("Arquivo nao encontrado.\n");
        return 0;
    }

    if (fgets(linha, sizeof(linha), fp) == NULL ||
        fscanf(fp, "%d%d", &temporaria.nivel,
               &temporaria.movimentos) != 2) {
        fclose(fp);
        printf("Arquivo de partida invalido.\n");
        return 0;
    }

    linha[strcspn(linha, "\r\n")] = '\0';
    size_t tam = strlen(linha);
    if (tam > 0 && linha[tam - 1] == '.')
        linha[tam - 1] = '\0';

    if (temporaria.nivel < 1 || temporaria.nivel > 3 ||
        temporaria.movimentos < 0) {
        fclose(fp);
        printf("Dados da partida invalidos.\n");
        return 0;
    }

    strncpy(temporaria.nome, linha, MAX_NOME - 1);
    temporaria.nome[MAX_NOME - 1] = '\0';
    temporaria.Nfrascos = 3 + 2 * temporaria.nivel;

    if (!AlocaJogos(&temporaria)) {
        fclose(fp);
        printf("Falha ao alocar a partida.\n");
        return 0;
    }

    for (int i = 0; i < temporaria.Nfrascos; i++) {
        for (int j = 0; j < CAPACIDADE; j++) {
            if (fscanf(fp, "%d", &temporaria.frasco[i][j]) != 1 ||
                temporaria.frasco[i][j] < 0 ||
                temporaria.frasco[i][j] > temporaria.Nfrascos - 2) {
                liberaJogo(&temporaria);
                fclose(fp);
                printf("Matriz de frascos invalida.\n");
                return 0;
            }
        }
    }

    fclose(fp);

    /* Valida a quantidade de cada cor e a capacidade dos frascos. */
    int contagem[8] = {0};
    for (int i = 0; i < temporaria.Nfrascos; i++) {
        int encontrouVazio = 0;

        for (int j = 0; j < CAPACIDADE; j++) {
            int v = temporaria.frasco[i][j];

            if (v == 0)
                encontrouVazio = 1;
            else {
                if (encontrouVazio) {
                    liberaJogo(&temporaria);
                    printf("Frasco possui espaco interno invalido.\n");
                    return 0;
                }
                contagem[v]++;
            }
        }
    }

    for (int cor = 1; cor <= temporaria.Nfrascos - 2; cor++) {
        if (contagem[cor] != CAPACIDADE) {
            liberaJogo(&temporaria);
            printf("Quantidade de unidades de cor invalida.\n");
            return 0;
        }
    }

    liberaJogo(jogo);
    *jogo = temporaria;
    printf("Partida carregada.\n");
    return 1;
}

/* ---------- Ranking binário ---------- */

int comparaRanking(const Ranking *a, const Ranking *b) {
    if (a->movimentos != b->movimentos)
        return a->movimentos - b->movimentos;

    /* Em empate, nível difícil (3) vem antes de médio (2) e fácil (1). */
    return b->nivel - a->nivel;
}

int leRanking(Ranking ranking[]) {
    FILE *fp = fopen(ARQUIVO_RANKING, "rb");
    int quantidade = 0;

    if (fp == NULL)
        return 0;

    if (fread(&quantidade, sizeof(int), 1, fp) != 1 ||
        quantidade < 0 || quantidade > MAX_RANKING) {
        fclose(fp);
        return 0;
    }

    if (fread(ranking, sizeof(Ranking), (size_t)quantidade, fp)
        != (size_t)quantidade) {
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return quantidade;
}

int gravaRanking(const Ranking ranking[], int quantidade) {
    FILE *fp = fopen(ARQUIVO_RANKING, "wb");

    if (fp == NULL)
        return 0;

    if (fwrite(&quantidade, sizeof(int), 1, fp) != 1 ||
        fwrite(ranking, sizeof(Ranking), (size_t)quantidade, fp)
        != (size_t)quantidade) {
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
}

void atualizaRanking(const Partida *jogo) {
    Ranking ranking[MAX_RANKING + 1];
    Ranking novo;
    int quantidade = leRanking(ranking);

    strncpy(novo.nome, jogo->nome, MAX_NOME - 1);
    novo.nome[MAX_NOME - 1] = '\0';
    novo.nivel = jogo->nivel;
    novo.movimentos = jogo->movimentos;

    ranking[quantidade++] = novo;

    /* Ordenação por inserção. */
    for (int i = 1; i < quantidade; i++) {
        Ranking chave = ranking[i];
        int j = i - 1;

        while (j >= 0 && comparaRanking(&chave, &ranking[j]) < 0) {
            ranking[j + 1] = ranking[j];
            j--;
        }

        ranking[j + 1] = chave;
    }

    if (quantidade > MAX_RANKING)
        quantidade = MAX_RANKING;

    if (!gravaRanking(ranking, quantidade))
        printf("Nao foi possivel atualizar o ranking.\n");
}

void mostraRanking(void) {
    Ranking ranking[MAX_RANKING];
    int quantidade = leRanking(ranking);

    printf("\n===== RANKING =====\n");

    if (quantidade == 0) {
        printf("Ainda nao ha pontuacoes registradas.\n");
        return;
    }

    for (int i = 0; i < quantidade; i++) {
        const char *nivel =
            ranking[i].nivel == 3 ? "Dificil" :
            ranking[i].nivel == 2 ? "Medio" : "Facil";

        printf("%2d. %-20s | %-7s | %d movimentos\n",
               i + 1, ranking[i].nome, nivel,
               ranking[i].movimentos);
    }
}

/* ---------- Fluxo da partida ---------- */

void executaPartida(Partida *jogo) {
    Historico hist;
    int origem, destino;

    iniciaHistorico(&hist);

    for (;;) {
        mostraFrascos(jogo);

        if (verificaVitoria(jogo)) {
            printf("\nParabens, %s! Voce venceu!\n", jogo->nome);
            printf("Total de movimentos: %d\n", jogo->movimentos);
            atualizaRanking(jogo);
            break;
        }

        printf("\nDigite origem e destino (1 a %d).\n", jogo->Nfrascos);
        printf("Digite 0 na origem para voltar ao menu.\n");
        printf("Comandos: U = desfazer; H = historico\n");
        printf("Origem/comando: ");

        char entrada[32];
        if (fgets(entrada, sizeof(entrada), stdin) == NULL)
            break;

        if (entrada[0] == '\n')
            continue;

        char comando = (char)toupper((unsigned char)entrada[0]);

        if (comando == 'U') {
            desfazJogada(jogo, &hist);
            continue;
        }

        if (comando == 'H') {
            mostraHistorico(&hist);
            continue;
        }

        char *fim;
        long valorOrigem = strtol(entrada, &fim, 10);

        if (fim == entrada || valorOrigem < 0 ||
            valorOrigem > jogo->Nfrascos) {
            printf("Origem invalida.\n");
            continue;
        }

        if (valorOrigem == 0) {
            char confirma;
            printf("Deseja voltar ao menu? (S/N): ");
            if (scanf(" %c", &confirma) != 1) {
                limpaEntrada();
                continue;
            }
            limpaEntrada();
            converteMaiusculo(&confirma);
            if (confirma == 'S')
                break;
            continue;
        }

        origem = (int)valorOrigem;

        printf("Destino: ");
        if (scanf("%d", &destino) != 1) {
            limpaEntrada();
            printf("Destino invalido.\n");
            continue;
        }
        limpaEntrada();

        realizaMovimento(jogo, &hist, origem, destino);
    }

    liberaHistorico(&hist);
}

/* ---------- Nova partida e menu ---------- */

int novaPartida(Partida *jogo) {
    Partida nova = {0};

    leTexto("Nome do jogador: ", nova.nome, MAX_NOME);
    if (nova.nome[0] == '\0')
        strcpy(nova.nome, "Jogador");

    configuraNivel(&nova);

    if (!AlocaJogos(&nova)) {
        printf("Nao foi possivel alocar os frascos.\n");
        return 0;
    }

    geraFrascos(&nova);

    /* Se a alocação do vetor temporário falhou, a matriz ficará vazia.
       A checagem abaixo impede iniciar uma partida evidentemente inválida. */
    int total = 0;
    for (int i = 0; i < nova.Nfrascos; i++)
        for (int j = 0; j < CAPACIDADE; j++)
            if (nova.frasco[i][j] != 0)
                total++;

    if (total != (nova.Nfrascos - 2) * CAPACIDADE) {
        liberaJogo(&nova);
        printf("Falha ao gerar as cores.\n");
        return 0;
    }

    liberaJogo(jogo);
    *jogo = nova;
    return 1;
}

int menu(Partida *jogo) {
    char opcao;
    char arquivo[128];

    for (;;) {
        printf("\n========== POTION SORT ==========\n");
        printf("N - Novo jogo\n");
        printf("C - Carregar jogo\n");
        printf("R - Ranking\n");
        printf("S - Salvar jogo atual\n");
        printf("A - Ajuda\n");
        printf("X - Sair\n");
        printf("Opcao: ");

        if (scanf(" %c", &opcao) != 1)
            return 0;

        limpaEntrada();
        converteMaiusculo(&opcao);

        switch (opcao) {
            case OP_NOVO:
                if (novaPartida(jogo))
                    executaPartida(jogo);
                break;

            case OP_CARREGAR:
                leTexto("Nome do arquivo .POTION: ",
                        arquivo, sizeof(arquivo));
                if (carregaPartida(jogo, arquivo))
                    executaPartida(jogo);
                break;

            case OP_RANKING:
                mostraRanking();
                break;

            case OP_SALVAR:
                if (jogo->frasco == NULL) {
                    printf("Nao ha partida ativa.\n");
                } else {
                    leTexto("Nome do arquivo .POTION: ",
                            arquivo, sizeof(arquivo));
                    salvaPartida(jogo, arquivo);
                }
                break;

            case OP_AJUDA:
                mostraAjuda();
                break;

            case OP_SAIR:
                return 0;

            default:
                printf("Opcao invalida.\n");
        }
    }
}

int main(void) {
    Partida jogo = {0};

    srand((unsigned int)time(NULL));
    iniciarModoTexto();

    menu(&jogo);

    liberaJogo(&jogo);
    finalizarModoTexto();

    return 0;

}
