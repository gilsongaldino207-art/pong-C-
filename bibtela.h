#ifndef _BIBTELA
#define _BIBTELA

/*
* Includes
*/
#include <stdio.h>
#include <stdlib.h>
#include <ncursesw/ncurses.h>
#include <unistd.h>
#include <locale.h>
#include <string.h>
#include <wchar.h>

/*
* Function prototypes
*/
void init_screen(int x, int y);
void end_screen(void);
void clear_screen(void);
void mostrar_quadro(void);
void xygoto(int x, int y);
int xyprint(int x, int y, const char* str);
void xyprintch(int x, int y, const char ch);
void xyprintint(int x, int y, const char* mask, const int num);
void xyprintfloat(int x, int y, const char* mask, const float num);

void xyhline(int x, int y1, int y2, const char *ch);
void xyvline(int y, int x1, int x2, const char *ch);
void xyvline_tracejada(int y, int x1, int x2, const char *ch);
void xywindow(int x1, int y1, int x2, int y2, int border);
void xyscanfstr(int x, int y, const char* mask, char* str);
void xyscanfint(int x, int y, const char* mask, int* number);
void xyscanfloat(int x, int y, const char* mask, float* number);
char xygetch(int x, int y);

/*
* Color pairs
*/
#define COR_PADRAO   0
#define COR_CIANO    1
#define COR_VERMELHO 2
#define COR_AMARELO  3
#define COR_VERDE    4
#define COR_AZUL     5
#define COR_MAGENTA  6

void ativar_controles(void);
void ativar_cores(void);
void definir_cor(int cor);
void resetar_cor(void);
void xyprint_centralizado(int linha, int largura, const char *str);
void limpar_entrada(void);
int ler_tecla(void);
int passo_da_tecla(int tecla);
int passo_jogador1(int tecla);
int passo_jogador2(int tecla);
int mover_raquete(int topo, int passo, int minimo, int maximo);

#endif

