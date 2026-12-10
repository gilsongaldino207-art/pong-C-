#include "bibtela.h"

#define LINHAS 20
#define COLUNAS 60
#define TAM 4
#define ESQUERDA 3
#define DIREITA (COLUNAS - 4)
#define PONTOS_PARA_VENCER 5
#define TOPO 2
#define FUNDO (LINHAS - 2)

#define ACAO_SAIR 0
#define ACAO_REINICIAR 1
#define ACAO_MENU 2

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

/* Exibe a tela de controles ate o jogador pressionar uma tecla. */
static void tela_controles(void) {
    limpar_entrada();
    for (;;) {
        clear_screen();
        definir_cor(COR_PADRAO);
        xywindow(0, 0, LINHAS - 1, COLUNAS - 1, 2);

        definir_cor(COR_AMARELO);
        xyprint_centralizado(3, COLUNAS, "=== CONTROLES ===");

        definir_cor(COR_CIANO);
        xyprint_centralizado(6, COLUNAS, "W / S ou Setas : Mover raquete");
        definir_cor(COR_PADRAO);
        xyprint_centralizado(8, COLUNAS, "R : Reiniciar partida");
        xyprint_centralizado(10, COLUNAS, "M : Voltar ao menu");
        xyprint_centralizado(12, COLUNAS, "Q : Sair do jogo");

        definir_cor(COR_VERDE);
        xyprint_centralizado(16, COLUNAS, "Pressione qualquer tecla para voltar");
        resetar_cor();

        mostrar_quadro();
        napms(40);
        if (ler_tecla() != ERR) break;
    }
}

/* Retorna 1 para jogar, 2 para controles ou 0 para sair. */
static int menu_inicial(void) {
    const char *opcoes[3] = {
        "Iniciar Partida",
        "Controles",
        "Sair"
    };
    int selecionada = 0, tecla;

    limpar_entrada();
    for (;;) {
        clear_screen();
        definir_cor(COR_PADRAO);
        xywindow(0, 0, LINHAS - 1, COLUNAS - 1, 2);

        definir_cor(COR_AMARELO);
        xyprint_centralizado(3, COLUNAS, "=== P O N G ===");

        definir_cor(COR_PADRAO);
        xyprint_centralizado(5, COLUNAS, "Use W/S ou setas e pressione ENTER");

        for (int i = 0; i < 3; i++) {
            int linha_opcao = 8 + i * 2;
            if (i == selecionada) {
                definir_cor(COR_CIANO);
                xyprint(linha_opcao, 19, "> ");
                xyprint(linha_opcao, 21, opcoes[i]);
            } else {
                definir_cor(COR_PADRAO);
                xyprint(linha_opcao, 21, opcoes[i]);
            }
        }

        definir_cor(COR_VERDE);
        xyprint_centralizado(16, COLUNAS, "Atalhos: [1] Jogar  [2] Controles  [Q] Sair");
        resetar_cor();

        mostrar_quadro();
        napms(40);

        while ((tecla = ler_tecla()) != ERR) {
            if (tecla == 'q' || tecla == 'Q') return 0;
            if (tecla == '1') return 1;
            if (tecla == '2') return 2;

            int passo = passo_da_tecla(tecla);
            if (passo != 0) {
                selecionada = (selecionada + passo + 3) % 3;
            }
            if (tecla == '\n' || tecla == '\r' || tecla == KEY_ENTER) {
                if (selecionada == 0) return 1;
                if (selecionada == 1) return 2;
                return 0;
            }
        }
    }
}

/* Retorna ACAO_REINICIAR, ACAO_MENU ou ACAO_SAIR. */
static int jogar(void) {
    int esquerda = LINHAS / 2 - TAM / 2, direita = esquerda;
    int linha = LINHAS / 2, coluna = COLUNAS / 2;
    int vertical = 1, horizontal = 1;
    int pontos1 = 0, pontos2 = 0, tecla;

    limpar_entrada();
    for (;;) {
        desenhar(esquerda, direita, linha, coluna, pontos1, pontos2);
        int terminou = pontos1 == PONTOS_PARA_VENCER || pontos2 == PONTOS_PARA_VENCER;
        if (terminou) {
            definir_cor(pontos1 > pontos2 ? COR_VERDE : COR_VERMELHO);
            xyprint_centralizado(9, COLUNAS, pontos1 > pontos2 ? "Voce venceu!" : "CPU venceu!");
            definir_cor(COR_PADRAO);
            xyprint_centralizado(11, COLUNAS, "[R] Nova partida  [M] Menu  [Q] Sair");
            resetar_cor();
        }

        mostrar_quadro();
        napms(65);
        while ((tecla = ler_tecla()) != ERR) {
            if (tecla == 'q' || tecla == 'Q') return ACAO_SAIR;
            if (tecla == 'r' || tecla == 'R') return ACAO_REINICIAR;
            if (tecla == 'm' || tecla == 'M') return ACAO_MENU;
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
    for (;;) {
        int escolha = menu_inicial();
        if (escolha == 0) break;
        if (escolha == 2) {
            tela_controles();
            continue;
        }
        int acao;
        do {
            acao = jogar();
        } while (acao == ACAO_REINICIAR);
        if (acao == ACAO_SAIR) break;
    }
    end_screen();
    return 0;
}
