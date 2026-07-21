#ifndef RANKING_H
#define RANKING_H

#include "config.h"
#include "estruturas.h"

void le_ranking(TIPO_PLACAR placar[]);
void cria_novo_ranking(TIPO_PLACAR placarNovo[], TIPO_PLACAR placar[MAX_JOGADORES_RANKING], int posicaoNoRanking, TIPO_PLACAR placarJogador);
void escreve_ranking(TIPO_PLACAR placarNovo[MAX_JOGADORES_RANKING]);
void imprime_ranking(TIPO_PLACAR ranking[MAX_JOGADORES_RANKING], Font fonte);
void preenche_ranking_vazio(TIPO_PLACAR ranking[]);
int posicao_jogador_no_ranking(int pontuacao, TIPO_PLACAR placar[MAX_JOGADORES_RANKING]);
bool pontuacao_suficiente_para_ranking(int pontuacao, TIPO_PLACAR placar[MAX_JOGADORES_RANKING]);

#endif