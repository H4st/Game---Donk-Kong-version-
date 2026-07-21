#ifndef AUXILIARES_H
#define AUXILIARES_H

#include <stdbool.h>
#include "config.h"
#include "estruturas.h"

Tile dimensaoTile();
Coordenada posicaoNaMatriz(float x, float y);
bool eh_bloco_descida(char mapa[DIMENSAO_MATRIZ][DIMENSAO_MATRIZ], int x, int y);
bool eh_bloco_subida(char mapa[DIMENSAO_MATRIZ][DIMENSAO_MATRIZ], int x, int y);
bool tecla_subir_segurada();
bool tecla_descer_segurada();
bool tecla_andar_direita_segurada();
bool tecla_andar_esquerda_segurada();
int num_fases();
void le_mapa_txt(int faseAtual, char mapa[][DIMENSAO_MATRIZ]);

#endif