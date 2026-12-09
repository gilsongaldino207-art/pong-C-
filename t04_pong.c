#include "bibtela.h"

#define LINHAS 20
#define COLUNAS 60
#define TAM 4
#define ESQUERDA 3
#define DIREITA (COLUNAS - 4)
#define TOPO 2
#define FUNDO (LINHAS - 2)

static void desenhar(int esquerda, int direita, int linha, int coluna,
                     int pontos1, int pontos2) {
    clear_screen();
    xywindow(0, 0, LINHAS - 1, COLUNAS - 1, 2);
    xyprintint(1, 2, "Voce: %d", pontos1);
    xyprintint(1, 10, "CPU: %d", pontos2);
    xyprint(1, 19, "WASD | Setas | R: reiniciar | Q: sair");
    xyvline(ESQUERDA, esquerda, esquerda + TAM - 1, "|");
    xyvline(DIREITA, direita, direita + TAM - 1, "|");
    xyprintch(linha, coluna, 'O');
}

/* Retorna 1 para jogar novamente ou 0 para sair. */
static int jogar(void) {
    int esquerda = LINHAS / 2 - TAM / 2, direita = esquerda;
    int linha = LINHAS / 2, coluna = COLUNAS / 2;
    int vertical = 1, horizontal = 1;
    int pontos1 = 0, pontos2 = 0, tecla;

    for (;;) {
        desenhar(esquerda, direita, linha, coluna, pontos1, pontos2);
        if (pontos1 == 5 || pontos2 == 5)
            xyprint(10, 8, pontos1 == 5 ? "Voce venceu! R: nova partida | Q: sair"
                                        : "CPU venceu! R: nova partida | Q: sair");
        napms(65);
        while ((tecla = ler_tecla()) != ERR) {
            switch (tecla) {
                case 'q': case 'Q': return 0;
                case 'r': case 'R': return 1;
                case 'w': case 'a': case KEY_UP: case KEY_LEFT:
                    esquerda = mover_raquete(esquerda, -1, TOPO, FUNDO - TAM + 1);
                    break;
                case 's': case 'd': case KEY_DOWN: case KEY_RIGHT:
                    esquerda = mover_raquete(esquerda, 1, TOPO, FUNDO - TAM + 1);
                    break;
            }
        }
        if (pontos1 == 5 || pontos2 == 5) continue;

        /* O computador segue a bola a cada duas colunas. */
        if (horizontal > 0 && coluna % 2 == 0) {
            if (linha < direita)
                direita = mover_raquete(direita, -1, TOPO, FUNDO - TAM + 1);
            else if (linha >= direita + TAM)
                direita = mover_raquete(direita, 1, TOPO, FUNDO - TAM + 1);
        }

        if (linha + vertical < TOPO || linha + vertical > FUNDO)
            vertical = -vertical;
        linha += vertical;

        /* Verifica se a proxima coluna da bola toca uma raquete. */
        if (horizontal < 0 && coluna - 1 == ESQUERDA &&
            linha >= esquerda && linha < esquerda + TAM)
            horizontal = 1;
        if (horizontal > 0 && coluna + 1 == DIREITA &&
            linha >= direita && linha < direita + TAM)
            horizontal = -1;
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
    while (jogar()) {
        /* Cada chamada inicia as posicoes e o placar do zero. */
    }
    end_screen();
    return 0;
}
