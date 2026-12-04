/*
 * exemplo_modo_texto.c
 * Exemplo de uso da biblioteca modo_texto.h (BCC201 - DECOM/UFOP).
 *
 * O programa mostra quatro telas de demonstracao (nenhuma delas e o jogo):
 *   1 - paleta de cores        3 - quadro com moldura
 *   2 - grafico de barras      4 - catalogo de caracteres
 *
 * Compilar (Linux, macOS ou MinGW):
 *   gcc -std=c99 -Wall -Wextra exemplo_modo_texto.c -o exemplo
 *
 * Variacoes de compilacao:
 *   -DMODO_TEXTO_ASCII      somente caracteres ASCII
 *   -DMODO_TEXTO_SEM_CORES  sem codigos de cor (consoles antigos)
 *
 * Coloque modo_texto.h na mesma pasta deste arquivo.
 */
#include <stdio.h>
#include "modo_texto.h"

#define NUM_ALUNOS  5
#define LARGURA     36      /* largura interna do quadro da tela 3 */

/* Par "nome da macro" + "caractere" usado no catalogo da tela 4. */
typedef struct {
    const char *nome;
    const char *simbolo;
} Caractere;

/* ------------------------------------------------------------------ */
/* Funcoes de apoio                                                    */
/* ------------------------------------------------------------------ */

/* Le uma linha e a converte em numero. Devolve -1 se nao for um numero e 0
 * se a entrada acabou (assim o menu nunca fica preso). */
int lerOpcao(void) {
    char linha[32];
    int opcao;

    if (fgets(linha, sizeof(linha), stdin) == NULL)
        return 0;
    if (sscanf(linha, "%d", &opcao) != 1)
        return -1;
    return opcao;
}

/* Espera o usuario apertar ENTER. */
void pausar(void) {
    char linha[32];

    printf("\n  Pressione ENTER para continuar...");
    if (fgets(linha, sizeof(linha), stdin) == NULL)
        printf("\n");
}

/* Imprime 'texto' centralizado em um campo de 'largura' colunas. */
void imprimirCentralizado(const char *texto, int largura) {
    int tamanho = 0;
    int esquerda, direita;

    while (texto[tamanho] != '\0')
        tamanho++;
    esquerda = (largura - tamanho) / 2;
    direita  = largura - tamanho - esquerda;
    repetir(" ", esquerda);
    printf("%s", texto);
    repetir(" ", direita);
}

/* Uma linha horizontal de moldura: canto, 'tracos' repeticoes, canto. */
void linhaHorizontal(const char *esq, const char *meio, const char *dir, int tracos) {
    printf("  %s", esq);
    repetir(meio, tracos);
    printf("%s\n", dir);
}

/* Uma linha horizontal da tabela de duas colunas (cada coluna com 10 tracos). */
void linhaTabela(const char *esq, const char *cruz, const char *dir) {
    printf("  %s", esq);
    repetir(BOX_H, 10);
    printf("%s", cruz);
    repetir(BOX_H, 10);
    printf("%s\n", dir);
}

/* Caixa de cantos arredondados que se ajusta ao tamanho da mensagem. */
void caixaArredondada(const char *mensagem) {
    int tamanho = 0;

    while (mensagem[tamanho] != '\0')
        tamanho++;
    printf("  " BOX_ARRED_SE);
    repetir(BOX_H, tamanho + 2);
    printf(BOX_ARRED_SD "\n");
    printf("  " BOX_V " %s " BOX_V "\n", mensagem);
    printf("  " BOX_ARRED_IE);
    repetir(BOX_H, tamanho + 2);
    printf(BOX_ARRED_ID "\n");
}

/* Uma linha do quadro: " Rotulo     : valor ", cabendo exatamente em LARGURA. */
void linhaDoQuadro(const char *rotulo, const char *valor) {
    printf("  " BOX2_V " " TEXTO_CIANO "%-11s" COR_RESET ": %-21s " BOX2_V "\n",
           rotulo, valor);
}

/* ------------------------------------------------------------------ */
/* Tela 1: paleta de cores                                             */
/* ------------------------------------------------------------------ */
void telaPaleta(void) {
    int i;

    limparTela();
    printf(ESTILO_NEGRITO "  1) PALETA DE CORES" COR_RESET "\n\n");

    /* Estilos: cada macro vem antes do texto e COR_RESET depois dele. */
    printf("  Estilos: " ESTILO_NEGRITO "negrito" COR_RESET "  "
           ESTILO_SUBLINHADO "sublinhado" COR_RESET "  "
           ESTILO_ITALICO "italico" COR_RESET "  "
           ESTILO_INVERTIDO "invertido" COR_RESET "\n\n");

    /* Cores do texto: varias macros podem aparecer no mesmo printf. */
    printf("  Texto  : " TEXTO_VERMELHO "vermelho " TEXTO_VERDE "verde "
           TEXTO_AMARELO "amarelo " TEXTO_AZUL "azul " TEXTO_MAGENTA "magenta "
           TEXTO_CIANO "ciano " TEXTO_BRANCO "branco" COR_RESET "\n");
    printf("  Claras : " TEXTO_VERMELHO_CLARO "vermelho " TEXTO_VERDE_CLARO "verde "
           TEXTO_AMARELO_CLARO "amarelo " TEXTO_AZUL_CLARO "azul "
           TEXTO_MAGENTA_CLARO "magenta " TEXTO_CIANO_CLARO "ciano "
           TEXTO_CINZA "cinza" COR_RESET "\n\n");

    /* Cores de fundo: um bloco de espacos pintado. */
    printf("  Fundo  : " FUNDO_VERMELHO "    " FUNDO_VERDE "    " FUNDO_AMARELO "    "
           FUNDO_AZUL "    " FUNDO_MAGENTA "    " FUNDO_CIANO "    " FUNDO_BRANCO "    "
           COR_RESET "\n");
    printf("  Claras : " FUNDO_VERMELHO_CLARO "    " FUNDO_VERDE_CLARO "    "
           FUNDO_AMARELO_CLARO "    " FUNDO_AZUL_CLARO "    " FUNDO_MAGENTA_CLARO "    "
           FUNDO_CIANO_CLARO "    " FUNDO_CINZA "    " COR_RESET "\n\n");

    /* Texto e fundo juntos. */
    printf("  Combinado: " TEXTO_AMARELO FUNDO_AZUL " amarelo sobre azul " COR_RESET
           "  " TEXTO_PRETO FUNDO_VERDE " preto sobre verde " COR_RESET "\n\n");

    /* Paleta numerada: a cor depende do valor de uma variavel. */
    printf("  corPaleta(1..%d):\n  ", PALETA_TAMANHO);
    for (i = 1; i <= PALETA_TAMANHO; i++)
        printf("%s %d " COR_RESET " ", corPaleta(i), i);

    /* Paleta de 256 cores: macro com numero fixo ... */
    printf("\n\n  FUNDO_256(208): " FUNDO_256(208) "      " COR_RESET "\n");

    /* ... ou funcao quando o numero esta em uma variavel. */
    printf("\n  usarFundo256(16..51):\n  ");
    for (i = 16; i <= 51; i++) {
        usarFundo256(i);
        printf(" ");
    }
    printf(COR_RESET "\n");
}

/* ------------------------------------------------------------------ */
/* Tela 2: grafico de barras horizontal                                */
/* ------------------------------------------------------------------ */
void telaGrafico(void) {
    const char *nomes[NUM_ALUNOS] = {"Ana", "Bruno", "Carla", "Diego", "Elisa"};
    double notas[NUM_ALUNOS]      = {9.0, 4.5, 7.5, 2.0, 6.0};
    int i;

    limparTela();
    printf(ESTILO_NEGRITO "  2) GRAFICO DE BARRAS" COR_RESET "\n\n");
    printf("  Notas da turma (cada " BLOCO_CHEIO " vale 0,33 ponto)\n\n");

    for (i = 0; i < NUM_ALUNOS; i++) {
        const char *cor = TEXTO_VERMELHO;
        int tamanho = (int) (notas[i] * 3);

        if (notas[i] >= 7.0)
            cor = TEXTO_VERDE;
        else if (notas[i] >= 5.0)
            cor = TEXTO_AMARELO;

        printf("  %-6s ", nomes[i]);
        printf("%s", cor);
        repetir(BLOCO_CHEIO, tamanho);
        printf(COR_RESET " %.1f\n", notas[i]);
    }

    printf("\n  " TEXTO_VERDE SIM_QUADRADO COR_RESET " >= 7,0    "
           TEXTO_AMARELO SIM_QUADRADO COR_RESET " de 5,0 a 6,9    "
           TEXTO_VERMELHO SIM_QUADRADO COR_RESET " < 5,0\n");
}

/* ------------------------------------------------------------------ */
/* Tela 3: quadro com moldura                                          */
/* ------------------------------------------------------------------ */
void telaQuadro(void) {
    const char *dias[] = {"Segunda", "Sexta"};
    int aulas[]        = {2, 2};
    int i;

    limparTela();
    esconderCursor();
    printf(ESTILO_NEGRITO "  3) QUADRO COM MOLDURA" COR_RESET "\n\n");

    /* Quadro de moldura dupla, com titulo e divisoria (linhas 3 a 10). */
    linhaHorizontal(BOX2_SE, BOX2_H, BOX2_SD, LARGURA);
    printf("  " BOX2_V TEXTO_AMARELO ESTILO_NEGRITO);
    imprimirCentralizado("PAINEL DA DISCIPLINA", LARGURA);
    printf(COR_RESET BOX2_V "\n");
    linhaHorizontal(BOX2_TE, BOX2_H, BOX2_TD, LARGURA);
    linhaDoQuadro("Disciplina", "BCC201");
    linhaDoQuadro("Turma", "51");
    linhaDoQuadro("Aulas", "Seg e Sex");
    linhaDoQuadro("Prova", "Sexta-feira");
    linhaHorizontal(BOX2_IE, BOX2_H, BOX2_ID, LARGURA);

    /* Tabela de moldura simples: cantos, juncoes em T e cruzamento. */
    printf("\n");
    linhaTabela(BOX_SE, BOX_TS, BOX_SD);
    printf("  " BOX_V ESTILO_NEGRITO " Dia      " COR_RESET BOX_V
           ESTILO_NEGRITO " Aulas    " COR_RESET BOX_V "\n");
    linhaTabela(BOX_TE, BOX_X, BOX_TD);
    for (i = 0; i < 2; i++)
        printf("  " BOX_V " %-8s " BOX_V " %-8d " BOX_V "\n", dias[i], aulas[i]);
    linhaTabela(BOX_IE, BOX_TI, BOX_ID);

    /* Mensagem em uma caixa de cantos arredondados, em verde. */
    printf("\n");
    fputs(TEXTO_VERDE_CLARO, stdout);
    caixaArredondada("Tudo certo, aluno!");
    fputs(COR_RESET, stdout);

    /* moverCursor(linha, coluna) escreve em um lugar especifico da tela
     * (a tela comeca em 1,1). Aqui, ao lado do quadro (que ocupa as
     * colunas 3 a 40): linha 4 e o titulo; linha 6 e o primeiro rotulo. */
    moverCursor(4, 44);
    printf(TEXTO_CIANO SETA_ESQ " moldura dupla" COR_RESET);
    moverCursor(6, 44);
    printf(TEXTO_CIANO SETA_ESQ " texto colorido" COR_RESET);

    /* Volta o cursor para baixo do desenho e o mostra de novo. */
    moverCursor(23, 1);
    mostrarCursor();
}

/* ------------------------------------------------------------------ */
/* Tela 4: catalogo de caracteres                                      */
/* ------------------------------------------------------------------ */
void telaCatalogo(void) {
    const Caractere catalogo[] = {
        {"BOX_H", BOX_H},
        {"BOX_V", BOX_V},
        {"BOX_SE", BOX_SE},
        {"BOX_SD", BOX_SD},
        {"BOX_IE", BOX_IE},
        {"BOX_ID", BOX_ID},
        {"BOX_TE", BOX_TE},
        {"BOX_TD", BOX_TD},
        {"BOX_TS", BOX_TS},
        {"BOX_TI", BOX_TI},
        {"BOX_X", BOX_X},
        {"BOX_ARRED_SE", BOX_ARRED_SE},
        {"BOX_ARRED_SD", BOX_ARRED_SD},
        {"BOX_ARRED_IE", BOX_ARRED_IE},
        {"BOX_ARRED_ID", BOX_ARRED_ID},
        {"BOX2_H", BOX2_H},
        {"BOX2_V", BOX2_V},
        {"BOX2_SE", BOX2_SE},
        {"BOX2_SD", BOX2_SD},
        {"BOX2_IE", BOX2_IE},
        {"BOX2_ID", BOX2_ID},
        {"BOX2_TE", BOX2_TE},
        {"BOX2_TD", BOX2_TD},
        {"BOX2_TS", BOX2_TS},
        {"BOX2_TI", BOX2_TI},
        {"BOX2_X", BOX2_X},
        {"BLOCO_CHEIO", BLOCO_CHEIO},
        {"BLOCO_SUPERIOR", BLOCO_SUPERIOR},
        {"BLOCO_INFERIOR", BLOCO_INFERIOR},
        {"BLOCO_ESQUERDO", BLOCO_ESQUERDO},
        {"BLOCO_DIREITO", BLOCO_DIREITO},
        {"SOMBRA_LEVE", SOMBRA_LEVE},
        {"SOMBRA_MEDIA", SOMBRA_MEDIA},
        {"SOMBRA_FORTE", SOMBRA_FORTE},
        {"SIM_QUADRADO", SIM_QUADRADO},
        {"SIM_QUADRADO_VAZIO", SIM_QUADRADO_VAZIO},
        {"SIM_BOLA", SIM_BOLA},
        {"SIM_BOLA_VAZIA", SIM_BOLA_VAZIA},
        {"SIM_TRI_CIMA", SIM_TRI_CIMA},
        {"SIM_TRI_BAIXO", SIM_TRI_BAIXO},
        {"SIM_TRI_DIR", SIM_TRI_DIR},
        {"SIM_TRI_ESQ", SIM_TRI_ESQ},
        {"SIM_PONTO", SIM_PONTO},
        {"SIM_PONTO_GRANDE", SIM_PONTO_GRANDE},
        {"SETA_DIR", SETA_DIR},
        {"SETA_ESQ", SETA_ESQ},
        {"SETA_CIMA", SETA_CIMA},
        {"SETA_BAIXO", SETA_BAIXO},
    };
    int total = (int) (sizeof(catalogo) / sizeof(catalogo[0]));
    int i;

    limparTela();
    printf(ESTILO_NEGRITO "  4) CATALOGO DE CARACTERES" COR_RESET "\n\n");
    for (i = 0; i < total; i++) {
        printf("  [" TEXTO_AMARELO "%-2s" COR_RESET "] %-19s", catalogo[i].simbolo, catalogo[i].nome);
        if ((i + 1) % 3 == 0)
            printf("\n");
    }
    if (total % 3 != 0)
        printf("\n");
}

/* ------------------------------------------------------------------ */
int main(void) {
    int opcao;

    iniciarModoTexto();
    do {
        limparTela();
        printf(TEXTO_CIANO "  ");
        repetir(BOX2_H, 30);
        printf(COR_RESET "\n  " ESTILO_NEGRITO TEXTO_AMARELO "  EXEMPLO DE MODO TEXTO" COR_RESET "\n"
               TEXTO_CIANO "  ");
        repetir(BOX2_H, 30);
        printf(COR_RESET "\n\n"
               "  1 - Paleta de cores\n"
               "  2 - Grafico de barras\n"
               "  3 - Quadro com moldura\n"
               "  4 - Catalogo de caracteres\n"
               "  0 - Sair\n\n"
               "  Escolha uma opcao: ");
        opcao = lerOpcao();

        switch (opcao) {
            case 1: telaPaleta();   pausar(); break;
            case 2: telaGrafico();  pausar(); break;
            case 3: telaQuadro();   pausar(); break;
            case 4: telaCatalogo(); pausar(); break;
            case 0: break;
            default:
                printf("\n  " TEXTO_VERMELHO "Opcao invalida!" COR_RESET "\n");
                pausar();
        }
    } while (opcao != 0);

    limparTela();
    printf("  Ate logo!\n");
    finalizarModoTexto();
    return 0;
}
