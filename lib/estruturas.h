#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H
#include "raylib.h"

//Estruturas
typedef struct jogador
{
    int numMaxVidas; //número máximo de vidas do jogador
    int numVidasAtual; //número atual de vidas do jogador
    float posicaoX; //posicaoX do jogador no mapa
    float posicaoY; //posicaoY do jogador no mapa
    float velocidadeX;
    float velocidadeY;
    int acao; //0 se estiver ocioso, 1 se estiver andando, 5 se levar dano 
    int direcao; //direção que o jogador se movimenta: 1 para a direita, -1 para a esquerda
    int frameAtualAnimacao; //frame atual da animação do jogador
    Rectangle hitbox; //hitbox do jogador
    Rectangle hitboxPe; //hitbox no pé do jogador
    Rectangle hitboxCabeca; //hitbox na cabeça do jogador
    Rectangle hitboxDireita;
    Rectangle hitboxEsquerda;
    bool naEscada; //jogador está na escada
    bool noChao; //jogador está no chão
    bool bateuCabeca; //jogador bateu a cabeça
    bool invencivel; //jogador está invencivel
    bool vivo;
    bool ocioso;
} Jogador;

typedef struct inimigo
{
    float posicaoX;
    float posicaoY;
    int direcao;
    int frameAtualAnimacao; //frame atual da animação do inimigo
    Rectangle hitbox;
} Inimigo;

typedef struct tile
{
    float larguraTile;
    float alturaTile;
} Tile;

typedef struct coordenada
{
    int x;
    int y;
} Coordenada;

typedef enum
{
    MENU,
    PAUSADO,
    RANKING,
    VITORIA,
    DERROTA,
    INICIADO
} EstadoJogo;

typedef struct jogo
{
    int fase; //número que representa a fase atual do jogador
    int pontuacao;
    EstadoJogo estadoJogo;
} Jogo;

typedef struct tipo_placar
{
    char nome[20];
    int pontuacao;
} TIPO_PLACAR;

#endif