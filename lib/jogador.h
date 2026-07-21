#ifndef JOGADOR_H
#define JOGADOR_H

#include "raylib.h"
#include <stdbool.h>
#include "config.h"
#include "estruturas.h"


void inicializa_jogador(char mapa[DIMENSAO_MATRIZ][DIMENSAO_MATRIZ], Jogador* jogador);
bool jogador_na_escada(Jogador jogador, char mapa[DIMENSAO_MATRIZ][DIMENSAO_MATRIZ]);
bool jogador_sofreu_dano(Rectangle hitboxJogador, Inimigo listaInimigos[], int numInimigos);
bool jogador_morto(Jogador jogador);
bool jogador_no_chao(Jogador jogador, char mapa[][DIMENSAO_MATRIZ]);
bool jogador_estara_no_chao(Jogador jogador, char mapa[][DIMENSAO_MATRIZ]);
bool jogador_bateu_cabeca(Jogador jogador, char mapa[][DIMENSAO_MATRIZ]);
void movimenta_verticalmente(Jogador* jogador);
bool jogador_no_final(Jogador jogador, char mapa[DIMENSAO_MATRIZ][DIMENSAO_MATRIZ]);
bool pode_subir(Jogador jogador, char mapa[DIMENSAO_MATRIZ][DIMENSAO_MATRIZ]);
bool pode_descer(Jogador jogador, char mapa[DIMENSAO_MATRIZ][DIMENSAO_MATRIZ]);
void atualiza_hitbox_jogador(Jogador* jogador);
bool pode_andar_esquerda(Jogador jogador, char mapa[][DIMENSAO_MATRIZ]);
bool pode_andar_direita(Jogador jogador, char mapa[][DIMENSAO_MATRIZ]);
bool jogador_no_limite(Jogador jogador);
void ativa_acao_andar(Jogador* jogador);
void ativa_acao_morrer(Jogador* jogador);
void atualiza_dano_jogador(Jogador* jogador, float* tempoAnimacao);
void ativa_acao_ocioso(Jogador* jogador);
void atualiza_animacao_jogador(Jogador* jogador);
void move_jogador_escada(Jogador* jogador, float tempoFrame, char direcao);
void reseta_ociosidade(Jogador* jogador);
void mover_jogador_horizontalmente(Jogador* jogador, float tempoFrame, char direcao);
void reseta_invencibilidade(Jogador* jogador, float* temporizadorInvencibilidade);

#endif