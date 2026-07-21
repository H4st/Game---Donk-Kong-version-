#include "config.h"
#include "estruturas.h"
#include "auxiliares.h"

void movimenta_inimigo(Inimigo* inimigo)
{
    inimigo -> posicaoX += VELOCIDADE_X_JOGADOR * 1.1 * GetFrameTime() * inimigo->direcao * (LARGURA / 1100.0);
}

bool inimigo_chegou_no_limite(Inimigo inimigo, char mapa[][DIMENSAO_MATRIZ])
{
    Coordenada coordenadaInimigo = posicaoNaMatriz(inimigo.posicaoX - (inimigo.hitbox.width * inimigo.direcao), inimigo.posicaoY);
    int proximaColuna = coordenadaInimigo.x + inimigo.direcao;
    //limites da matriz
    if(proximaColuna < 0 || proximaColuna >= DIMENSAO_MATRIZ)
    {
        return true;
    }
    //se encontrar um buraco no próximo bloco de chão ou uma parede
    if(mapa[coordenadaInimigo.y+1][proximaColuna] == ' ' || mapa[coordenadaInimigo.y][proximaColuna] == 'Z' || mapa[coordenadaInimigo.y+1][proximaColuna] == 'H')
    {
        return true;
    }
    return false;
}

void inicializa_inimigos(char mapa[][DIMENSAO_MATRIZ], Inimigo listaInimigos[], int* numInimigos)
{
    char caracterPosicaoAtual;
    float larguraTile = (float) LARGURA / (float) DIMENSAO_MATRIZ;
    float alturaTile = (float) ALTURA / (float) DIMENSAO_MATRIZ;
    float posicaoX = 0.0, posicaoY = 0.0;
    int quantidadeInimigos = *numInimigos;

    for(int i = 0; i < DIMENSAO_MATRIZ; i++)
    {
        for(int j = 0; j < DIMENSAO_MATRIZ; j++)
        {
            caracterPosicaoAtual = mapa[i][j];
            switch(caracterPosicaoAtual)
            {
                case 'E':
                    posicaoX = larguraTile * j + larguraTile / 2;
                    posicaoY = alturaTile * i + alturaTile;
                    Inimigo inimigo = {posicaoX, posicaoY, 1, 0, 0};
                    listaInimigos[quantidadeInimigos] = inimigo;
                    quantidadeInimigos++;
            }
            //não lê mais se quantidade for igual ao numero máximo
            if(quantidadeInimigos == MAX_INIMIGOS)
            {
                break;
            }
        }
    }
    *numInimigos = quantidadeInimigos;
}

void atualiza_hitbox_inimigos(Inimigo listaInimigos[], int numInimigos)
{
    Inimigo inimigo;
    int larguraBoneco = LARGURA / DIMENSAO_MATRIZ; 
    int alturaBoneco = ALTURA / DIMENSAO_MATRIZ;
    float coordenadaX = 0.0, coordenadaY = 0.0;

    for(int i = 0; i < numInimigos; i++)
    {
        inimigo = listaInimigos[i];
        coordenadaX = inimigo.posicaoX - (larguraBoneco / 2);
        coordenadaY = inimigo.posicaoY - alturaBoneco;
        Rectangle hitbox = {coordenadaX + (larguraBoneco / 4), coordenadaY + (alturaBoneco / 4), larguraBoneco / 2, alturaBoneco / 2};
        listaInimigos[i].hitbox = hitbox;
    }
}

void atualiza_animacao_inimigos(Inimigo listaInimigos[], int numInimigos)
{
    for(int i = 0; i < numInimigos; i++)
    {
        listaInimigos[i].frameAtualAnimacao++;
        if (listaInimigos[i].frameAtualAnimacao > 5)
        {
            listaInimigos[i].frameAtualAnimacao = 0;
        }
    }
}