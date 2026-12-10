#include "bibtela.h"

#define LINHAS 20
#define COLUNAS 60
#define TAM 4
#define ESQUERDA 3
#define DIREITA (COLUNAS - 4)
#define PONTOS_PARA_VENCER 5
#define TOPO 2
#define FUNDO (LINHAS - 2)

static void desenhar(int esquerda, int direita, int linha, int coluna,
                     int pontos1, int pontos2) {
    clear_screen();

    definir_cor(COR_PADRAO);
    xywindow(0, 0, LINHAS - 1, COLUNAS - 1, 2);

    definir_cor(COR_CIANO);
    xyprintint(1, COLUNAS / 4, "%d", pontos1);
    xyvline(ESQUERDA, esquerda, esquerda + TAM - 1, "|");

    definir_cor(COR_VERMELHO);
    xyprintint(1, 3 * COLUNAS / 4, "%d", pontos2);
    xyvline(DIREITA, direita, direita + TAM - 1, "|");

    definir_cor(COR_AMARELO);
    xyprintch(linha, coluna, 'O');

    resetar_cor();
}

/* Retorna 1 para jogar novamente ou 0 para sair. */
static int jogar(void) {
    int esquerda = LINHAS / 2 - TAM / 2, direita = esquerda;
    int linha = LINHAS / 2, coluna = COLUNAS / 2;
    int vertical = 1, horizontal = 1;
    int pontos1 = 0, pontos2 = 0, tecla;

    for (;;) {
        desenhar(esquerda, direita, linha, coluna, pontos1, pontos2);
        int terminou = pontos1 == PONTOS_PARA_VENCER || pontos2 == PONTOS_PARA_VENCER;
        if (terminou) {
            definir_cor(pontos1 > pontos2 ? COR_VERDE : COR_VERMELHO);
            xyprint(10, 20, pontos1 > pontos2 ? "Voce venceu!" : "CPU venceu!");
            resetar_cor();
        }

        mostrar_quadro();
        napms(65);
        while ((tecla = ler_tecla()) != ERR) {
            if (tecla == 'q' || tecla == 'Q') return 0;
            if (tecla == 'r' || tecla == 'R') return 1;
            if (!terminou)
                esquerda = mover_raquete(esquerda, passo_da_tecla(tecla), TOPO, FUNDO - TAM + 1);
        }
        if (terminou) continue;

        /* A CPU tenta acompanhar a bola a cada duas colunas. */
        if (horizontal > 0 && coluna % 2 == 0) {
            int passo = 0;
            if (linha < direita) passo = -1;
            if (linha >= direita + TAM) passo = 1;
            direita = mover_raquete(direita, passo, TOPO, FUNDO - TAM + 1);
        }

        if (linha + vertical < TOPO || linha + vertical > FUNDO)
            vertical = -vertical;
        linha += vertical;

        /* Verifica se a proxima coluna da bola toca uma raquete. */
        int proxima_coluna = coluna + horizontal;
        int topo_raquete = horizontal < 0 ? esquerda : direita;
        int coluna_raquete = horizontal < 0 ? ESQUERDA : DIREITA;
        if (proxima_coluna == coluna_raquete &&
            linha >= topo_raquete && linha < topo_raquete + TAM)
            horizontal = -horizontal;
        coluna += horizontal;

        if (coluna == 0 || coluna == COLUNAS - 1) {
            if (coluna == 0) pontos2++;
            else pontos1++;
            linha = LINHAS / 2;
            coluna = COLUNAS / 2;
            horizontal = -horizontal;
        }
    }
}

int main(void) {
    setlocale(LC_ALL, "");
    init_screen(LINHAS, COLUNAS);
    if (LINES < LINHAS || COLS < COLUNAS) {
        end_screen();
        puts("Use um terminal com pelo menos 60 colunas e 20 linhas.");
        return 1;
    }
    ativar_controles();
    ativar_cores();
    while (jogar()) {
        /* Cada chamada inicia as posicoes e o placar do zero. */
    }
    end_screen();
    return 0;
}
