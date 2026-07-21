#ifndef INIMIGO_H
#define INIMIGO_H

#include "config.h"
#include "estruturas.h"

void inicializa_inimigos(char mapa[][DIMENSAO_MATRIZ], Inimigo listaInimigos[], int* numInimigos);
void movimenta_inimigo(Inimigo* inimigo);
bool inimigo_chegou_no_limite(Inimigo inimigo, char mapa[][DIMENSAO_MATRIZ]);
void atualiza_hitbox_inimigos(Inimigo listaInimigos[], int numInimigos);
void atualiza_animacao_inimigos(Inimigo listaInimigos[], int numInimigos);

#endif