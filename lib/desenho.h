#ifndef DESENHO_H
#define DESENHO_H

#include "config.h"
#include "estruturas.h"

//Funções de desenho
void desenha_escada(int posicaoX, int posicaoY, Texture2D spriteSheet);
void desenha_final(int posicaoX, int posicaoY, Texture2D spriteSheet);
void desenha_mapa(char mapa[DIMENSAO_MATRIZ][DIMENSAO_MATRIZ], Texture2D* spriteSheetCenario, Texture2D* spriteSheetObjetos);
void desenha_tile(int posicaoX, int posicaoY, Texture2D spriteSheet);
void desenha_jogador(Jogador* jogador, Texture2D spriteSheet);
void desenha_inimigos(Inimigo listaInimigos[], Texture2D spriteSheet, int numInimigos);
void desenha_hud(Texture2D spriteSheetCoracoes, Texture2D spriteIcone, Jogador jogador, Jogo jogo, Font fonte);
void desenha_background(Texture2D spriteBackground);
void desenha_pause(Texture2D spriteMenu, Rectangle botaoMenuContinuar, Rectangle botaoMenuVoltarAoMenu, Rectangle botaoMenuSair, Font fonte, Sound somHover);
void desenha_botao(Rectangle botao, char *texto, Font fonte, Sound somHover);
void desenha_menu(Texture2D spriteMenu, Rectangle botaoNovoJogo, Rectangle botaoRanking, Rectangle botaoSair, Font fonte, Sound somHover);
void desenha_icone(Texture2D spriteIcone);
void desenha_coracoes(Texture2D spriteSheetCoracoes, Jogador jogador);
void desenha_pontuacao(Jogo jogo, Font fonte);
void desenha_nivel_fase(Jogo jogo, Font fonte);
void desenha_tela_final(Texture2D sprite, Rectangle botaoReiniciar, Rectangle botaoVoltarMenu, Font fonte, Sound somHover);
void desenha_tela_hall_campeoes(Texture2D fundo, char nickname[], Font fonte);
void desenha_ranking(TIPO_PLACAR ranking[MAX_JOGADORES_RANKING], Texture2D spriteRanking, Font fonte, Rectangle botaoMenu, Sound somHover);
void desenha_pontuacao_jogador(TIPO_PLACAR placar, Font fonte, int i);

#endif