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

#define MODO_1J 1
#define MODO_2J 2

#define DIF_FACIL 1
#define DIF_MEDIO 2
#define DIF_DIFICIL 3

static void desenhar(int esquerda, int direita, int linha, int coluna,
                     int pontos1, int pontos2, int modo) {
    clear_screen();

    definir_cor(COR_PADRAO);
    xywindow(0, 0, LINHAS - 1, COLUNAS - 1, 2);
    xyvline_tracejada(COLUNAS / 2, TOPO, FUNDO, ":");
    xyprint_centralizado(LINHAS - 1, COLUNAS, " [R] Reiniciar  [M] Menu  [Q] Sair ");

    definir_cor(COR_CIANO);
    xyprint(1, COLUNAS / 4 - 4, "P1:");
    xyprintint(1, COLUNAS / 4, "%d", pontos1);
    xyvline(ESQUERDA, esquerda, esquerda + TAM - 1, "|");

    definir_cor(COR_VERMELHO);
    xyprint(1, 3 * COLUNAS / 4 - 5, modo == MODO_2J ? "P2: " : "CPU:");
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
        xyprint_centralizado(6, COLUNAS, "Jogador 1 (Esq.) : W / S");
        definir_cor(COR_VERMELHO);
        xyprint_centralizado(8, COLUNAS, "Jogador 2 (Dir.) : Setas Cima / Baixo");
        definir_cor(COR_PADRAO);
        xyprint_centralizado(10, COLUNAS, "Modo 1 Jogador   : W / S ou Setas");
        xyprint_centralizado(12, COLUNAS, "R: Reiniciar   M: Menu   Q: Sair");

        definir_cor(COR_VERDE);
        xyprint_centralizado(16, COLUNAS, "Pressione qualquer tecla para voltar");
        resetar_cor();

        mostrar_quadro();
        napms(40);
        if (ler_tecla() != ERR) break;
    }
}

/* Retorna 1 (1J), 2 (2J), 3 (Controles) ou 0 (Sair). */
static int menu_inicial(void) {
    const char *opcoes[4] = {
        "1 Jogador (vs CPU)",
        "2 Jogadores (Local)",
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

        for (int i = 0; i < 4; i++) {
            int linha_opcao = 7 + i * 2;
            if (i == selecionada) {
                definir_cor(COR_CIANO);
                xyprint(linha_opcao, 18, "> ");
                xyprint(linha_opcao, 20, opcoes[i]);
            } else {
                definir_cor(COR_PADRAO);
                xyprint(linha_opcao, 20, opcoes[i]);
            }
        }

        definir_cor(COR_VERDE);
        xyprint_centralizado(17, COLUNAS, "Atalhos: [1] 1P  [2] 2P  [3] Controles  [Q] Sair");
        resetar_cor();

        mostrar_quadro();
        napms(40);

        while ((tecla = ler_tecla()) != ERR) {
            if (tecla == 'q' || tecla == 'Q') return 0;
            if (tecla == '1') return 1;
            if (tecla == '2') return 2;
            if (tecla == '3') return 3;

            int passo = passo_da_tecla(tecla);
            if (passo != 0) {
                selecionada = (selecionada + passo + 4) % 4;
            }
            if (tecla == '\n' || tecla == '\r' || tecla == KEY_ENTER) {
                if (selecionada == 0) return 1;
                if (selecionada == 1) return 2;
                if (selecionada == 2) return 3;
                return 0;
            }
        }
    }
}

/* Retorna DIF_FACIL, DIF_MEDIO, DIF_DIFICIL ou 0 para voltar. */
static int menu_dificuldade(void) {
    const char *opcoes[4] = {
        "Facil",
        "Medio",
        "Dificil",
        "Voltar"
    };
    int selecionada = 1, tecla;

    limpar_entrada();
    for (;;) {
        clear_screen();
        definir_cor(COR_PADRAO);
        xywindow(0, 0, LINHAS - 1, COLUNAS - 1, 2);

        definir_cor(COR_AMARELO);
        xyprint_centralizado(3, COLUNAS, "=== DIFICULDADE (CPU) ===");

        definir_cor(COR_PADRAO);
        xyprint_centralizado(5, COLUNAS, "Escolha o nivel de desafio");

        for (int i = 0; i < 4; i++) {
            int linha_opcao = 7 + i * 2;
            if (i == selecionada) {
                definir_cor(COR_CIANO);
                xyprint(linha_opcao, 23, "> ");
                xyprint(linha_opcao, 25, opcoes[i]);
            } else {
                definir_cor(COR_PADRAO);
                xyprint(linha_opcao, 25, opcoes[i]);
            }
        }

        definir_cor(COR_VERDE);
        xyprint_centralizado(17, COLUNAS, "Atalhos: [1] Facil  [2] Medio  [3] Dificil  [M] Voltar");
        resetar_cor();

        mostrar_quadro();
        napms(40);

        while ((tecla = ler_tecla()) != ERR) {
            if (tecla == 'q' || tecla == 'Q' || tecla == 'm' || tecla == 'M') return 0;
            if (tecla == '1') return DIF_FACIL;
            if (tecla == '2') return DIF_MEDIO;
            if (tecla == '3') return DIF_DIFICIL;

            int passo = passo_da_tecla(tecla);
            if (passo != 0) {
                selecionada = (selecionada + passo + 4) % 4;
            }
            if (tecla == '\n' || tecla == '\r' || tecla == KEY_ENTER) {
                if (selecionada == 0) return DIF_FACIL;
                if (selecionada == 1) return DIF_MEDIO;
                if (selecionada == 2) return DIF_DIFICIL;
                return 0;
            }
        }
    }
}

/* Retorna ACAO_REINICIAR, ACAO_MENU ou ACAO_SAIR. */
static int jogar(int modo, int dificuldade) {
    int esquerda = LINHAS / 2 - TAM / 2, direita = esquerda;
    int linha = LINHAS / 2, coluna = COLUNAS / 2;
    int vertical = 1, horizontal = 1;
    int pontos1 = 0, pontos2 = 0, tecla;
    int atraso = 65;
    int reacao_cpu = 2;

    if (modo == MODO_1J) {
        if (dificuldade == DIF_FACIL) {
            atraso = 80;
            reacao_cpu = 3;
        } else if (dificuldade == DIF_DIFICIL) {
            atraso = 48;
            reacao_cpu = 1;
        }
    }

    limpar_entrada();
    for (;;) {
        desenhar(esquerda, direita, linha, coluna, pontos1, pontos2, modo);
        int terminou = pontos1 == PONTOS_PARA_VENCER || pontos2 == PONTOS_PARA_VENCER;
        if (terminou) {
            if (modo == MODO_2J) {
                definir_cor(pontos1 > pontos2 ? COR_CIANO : COR_VERMELHO);
                xyprint_centralizado(9, COLUNAS,
                    pontos1 > pontos2 ? "Jogador 1 venceu!" : "Jogador 2 venceu!");
            } else {
                definir_cor(pontos1 > pontos2 ? COR_VERDE : COR_VERMELHO);
                xyprint_centralizado(9, COLUNAS,
                    pontos1 > pontos2 ? "Voce venceu!" : "CPU venceu!");
            }
            definir_cor(COR_PADRAO);
            xyprint_centralizado(11, COLUNAS, "[R] Nova partida  [M] Menu  [Q] Sair");
            resetar_cor();
        }

        mostrar_quadro();
        napms(atraso);
        while ((tecla = ler_tecla()) != ERR) {
            if (tecla == 'q' || tecla == 'Q') return ACAO_SAIR;
            if (tecla == 'r' || tecla == 'R') return ACAO_REINICIAR;
            if (tecla == 'm' || tecla == 'M') return ACAO_MENU;
            if (!terminou) {
                if (modo == MODO_2J) {
                    esquerda = mover_raquete(esquerda, passo_jogador1(tecla), TOPO, FUNDO - TAM + 1);
                    direita = mover_raquete(direita, passo_jogador2(tecla), TOPO, FUNDO - TAM + 1);
                } else {
                    esquerda = mover_raquete(esquerda, passo_da_tecla(tecla), TOPO, FUNDO - TAM + 1);
                }
            }
        }
        if (terminou) continue;

        /* No modo 1 jogador, a CPU acompanha a bola conforme a dificuldade. */
        if (modo == MODO_1J && horizontal > 0 && coluna % reacao_cpu == 0) {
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
        if (escolha == 3) {
            tela_controles();
            continue;
        }

        int modo = (escolha == 1) ? MODO_1J : MODO_2J;
        int dificuldade = DIF_MEDIO;
        if (modo == MODO_1J) {
            dificuldade = menu_dificuldade();
            if (dificuldade == 0) continue;
        }

        int acao;
        do {
            acao = jogar(modo, dificuldade);
        } while (acao == ACAO_REINICIAR);
        if (acao == ACAO_SAIR) break;
    }
    end_screen();
    return 0;
}
