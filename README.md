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
- Pedro Vinicius Dias Almeida

## Entregáveis

O projeto final deverá incluir o código-fonte compactado em ZIP. Se a equipe utilizar IA, deverá incluir também o registro das interações e as instruções para configurar o ambiente de desenvolvimento utilizado.

## Como jogar no VS Code (Windows)

Abra a pasta do projeto no VS Code e pressione **Ctrl+F5** (Executar sem Depuração). Se aparecer uma lista, escolha **Jogar Pong**. O botão usa o Cygwin instalado em `%LOCALAPPDATA%\Pong-Cygwin`, com os pacotes `gcc-core`, `make` e `libncurses-devel`. Quando a quadra aparecer, clique no terminal para usar o teclado.

## Controles

| Ação | Teclas |
| --- | --- |
| Subir a raquete | W, A, ↑ ou ← |
| Descer a raquete | S, D, ↓ ou → |
| Reiniciar a partida e zerar o placar | R |
| Sair do jogo | Q |

Você controla a raquete esquerda e o computador controla a direita. Cada número no topo mostra os pontos daquele lado. Vence quem fizer 5 pontos primeiro.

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

