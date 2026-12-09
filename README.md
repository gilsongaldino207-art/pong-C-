# Pong em C com bibtela

Projeto acadêmico de um jogo Pong interativo em ANSI C, desenvolvido com a biblioteca **bibtela** adaptada pela equipe e com entrada pelo teclado usando **ncurses**.

## Objetivo

Estender a bibtela com funções para interação e movimentação das raquetes e utilizá-las no desenvolvimento do jogo.

## Requisitos do jogo

- Exibir o placar no topo da matriz.
- Tratar colisões da bola com as bordas e as raquetes.
- Permitir movimentar as duas raquetes.
- Permitir iniciar uma nova partida.

## Equipe

- Gilson Galdino da Silva Filho
- Pedro Vinicios

## Entregáveis

O projeto final deverá incluir o código-fonte compactado em ZIP. Se a equipe utilizar IA, deverá incluir também o registro das interações e as instruções para configurar o ambiente de desenvolvimento utilizado.

## Status

Você controla a raquete esquerda com WASD ou as setas. W, A, cima ou esquerda sobem a raquete. S, D, baixo ou direita descem. O computador controla a raquete direita. Quem marcar 5 pontos vence. R reinicia e Q sai.

## Como executar no Ubuntu ou WSL com Ubuntu

Abra o terminal na pasta do projeto e execute:

```sh
sudo apt install build-essential libncurses-dev
make
./pong
```

Use uma janela de pelo menos 60 colunas por 20 linhas.

## Como explicar o jogo

A bibtela desenha a quadra, lê o teclado e limita o movimento das raquetes. Em t04_pong.c, cada volta do laço desenha a posição atual, lê as teclas e avança a bola uma célula em cada eixo. Bater no teto ou no chão inverte a direção vertical. Acertar uma raquete inverte a direção horizontal. Chegar à lateral dá um ponto ao adversário e leva a bola ao centro.

