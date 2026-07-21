#include "raylib.h"
#include <stdbool.h>
#include "config.h"
#include "estruturas.h"
#include "auxiliares.h"
#include "math.h"
#include <stdio.h>

bool jogador_no_limite(Jogador jogador)
{
    bool jogadorNoLimiteHorizontal = (jogador.posicaoX > 0 && jogador.posicaoX < LARGURA);
    bool jogadorNoLimiteVertical = (jogador.posicaoY > 0 && jogador.posicaoY < ALTURA);
    return jogadorNoLimiteVertical && jogadorNoLimiteHorizontal;
}
bool jogador_sofreu_dano(Rectangle hitboxJogador, Inimigo listaInimigos[], int numInimigos)
{
    for(int i = 0; i < numInimigos; i++)
    {
        Rectangle hitboxInimigo = listaInimigos[i].hitbox;
        if(CheckCollisionRecs(hitboxJogador, hitboxInimigo))
        {
            return true;
        }
    }
    return false;
}

bool jogador_morto(Jogador jogador)
{
    return jogador.numVidasAtual <= 0;
}

bool jogador_no_chao(Jogador jogador, char mapa[][DIMENSAO_MATRIZ])
{
    Rectangle hitboxPeJogador = jogador.hitboxPe;
    Coordenada coordenadasPontaEsquerda = posicaoNaMatriz(hitboxPeJogador.x, hitboxPeJogador.y);
    Coordenada coordenadasPontaDireita = posicaoNaMatriz(hitboxPeJogador.x + hitboxPeJogador.width, hitboxPeJogador.y);
    return mapa[coordenadasPontaEsquerda.y][coordenadasPontaEsquerda.x] == 'Z' || mapa[coordenadasPontaDireita.y][coordenadasPontaDireita.x] == 'Z';
}

bool jogador_estara_no_chao(Jogador jogador, char mapa[][DIMENSAO_MATRIZ])
{
    float tempo = GetFrameTime();
    float velocidadeInicial = jogador.velocidadeY;
    float deslocamento = (velocidadeInicial * tempo) + (((GRAVIDADE) / 2) * (tempo * tempo));
    Rectangle hitboxPeJogador = jogador.hitboxPe;
    Coordenada coordenadasPontaEsquerda = posicaoNaMatriz(hitboxPeJogador.x, hitboxPeJogador.y + deslocamento * 1.5);
    Coordenada coordenadasPontaDireita = posicaoNaMatriz(hitboxPeJogador.x + hitboxPeJogador.width, hitboxPeJogador.y + deslocamento * 1.5);
    return mapa[coordenadasPontaEsquerda.y][coordenadasPontaEsquerda.x] == 'Z' || mapa[coordenadasPontaDireita.y][coordenadasPontaDireita.x] == 'Z';
}

bool jogador_na_escada(Jogador jogador, char mapa[DIMENSAO_MATRIZ][DIMENSAO_MATRIZ])
{
    Coordenada coordenadas = posicaoNaMatriz(jogador.posicaoX, jogador.posicaoY);
    return mapa[coordenadas.y][coordenadas.x] == 'H' || mapa[coordenadas.y][coordenadas.x] == 'D' || mapa[coordenadas.y][coordenadas.x] == 'S';
}

bool jogador_no_final(Jogador jogador, char mapa[DIMENSAO_MATRIZ][DIMENSAO_MATRIZ])
{
    Coordenada coordenadas = posicaoNaMatriz(jogador.posicaoX, jogador.posicaoY);
    return mapa[coordenadas.y][coordenadas.x] == 'F';
}

bool jogador_bateu_cabeca(Jogador jogador, char mapa[][DIMENSAO_MATRIZ])
{
    Rectangle hitboxCabecaJogador = jogador.hitboxCabeca;
    Coordenada coordenadasEsquerda = posicaoNaMatriz(hitboxCabecaJogador.x, hitboxCabecaJogador.y);
    Coordenada coordenadasDireita = posicaoNaMatriz(hitboxCabecaJogador.x + hitboxCabecaJogador.width, hitboxCabecaJogador.y);
    return mapa[coordenadasEsquerda.y][coordenadasEsquerda.x] == 'Z' || mapa[coordenadasDireita.y][coordenadasDireita.x] == 'Z';
}

void inicializa_jogador(char mapa[][DIMENSAO_MATRIZ], Jogador* jogador)
{
    jogador -> velocidadeX = VELOCIDADE_X_JOGADOR;
    char caracterPosicaoAtual;
    float larguraTile = (float) LARGURA / (float) DIMENSAO_MATRIZ;
    float alturaTile = (float) ALTURA / (float) DIMENSAO_MATRIZ;

    for(int i = 0; i < DIMENSAO_MATRIZ; i++)
    {
        for(int j = 0; j < DIMENSAO_MATRIZ; j++)
        {
            caracterPosicaoAtual = mapa[i][j];
            switch(caracterPosicaoAtual)
            {
                case 'P':
                    jogador->posicaoX = larguraTile * j + larguraTile / 2;
                    jogador->posicaoY = alturaTile * i + alturaTile;
                    return;
            }
        }
    }
}

void movimenta_verticalmente(Jogador* jogador)
{
    float tempo = GetFrameTime();
    float velocidadeInicial = jogador -> velocidadeY;
    float posicaoInicialY = jogador -> posicaoY;
    float posicaoFinalY = posicaoInicialY + (velocidadeInicial * tempo * (float)(ALTURA / 900.0)) + (((GRAVIDADE) / 2) * (tempo * tempo));
    jogador -> posicaoY = posicaoFinalY;
    jogador -> velocidadeY = velocidadeInicial + (GRAVIDADE * tempo);
}

//dado um jogador e uma matriz, retorna se o jogador pode subir escada
bool pode_subir(Jogador jogador, char mapa[][DIMENSAO_MATRIZ])
{
    Coordenada coordenada = posicaoNaMatriz(jogador.posicaoX, jogador.posicaoY);
    char caracterAtual = mapa[coordenada.y][coordenada.x];
    eh_bloco_subida(mapa, coordenada.x, coordenada.y);
}

//dado um jogador e uma matriz, retorna se o jogador pode descer a escada
bool pode_descer(Jogador jogador, char mapa[][DIMENSAO_MATRIZ])
{
    Coordenada coordenada = posicaoNaMatriz(jogador.posicaoX, jogador.posicaoY);
    char caracterAtual = mapa[coordenada.y][coordenada.x];
    eh_bloco_descida(mapa, coordenada.x, coordenada.y);
}

bool pode_andar_direita(Jogador jogador, char mapa[][DIMENSAO_MATRIZ])
{
    Rectangle hitboxDireita = jogador.hitboxDireita;
    Coordenada coordenadaCima = posicaoNaMatriz(hitboxDireita.x, hitboxDireita.y);
    Coordenada coordenadaBaixo = posicaoNaMatriz(hitboxDireita.x, hitboxDireita.y + hitboxDireita.height);
    char caracterDireitaPontaCima = mapa[coordenadaCima.y][coordenadaCima.x];
    char caracterDireitaPontaBaixo = mapa[coordenadaBaixo.y][coordenadaBaixo.x];
    if((caracterDireitaPontaCima == 'Z' || caracterDireitaPontaBaixo == 'Z'))
    {
        return false;
    }
    return true;
}

bool pode_andar_esquerda(Jogador jogador, char mapa[][DIMENSAO_MATRIZ])
{
    Rectangle hitboxEsquerda = jogador.hitboxEsquerda;
    Coordenada coordenadaCima = posicaoNaMatriz(hitboxEsquerda.x, hitboxEsquerda.y);
    Coordenada coordenadaBaixo = posicaoNaMatriz(hitboxEsquerda.x, hitboxEsquerda.y + hitboxEsquerda.height);
    char caracterEsquerdaPontaCima = mapa[coordenadaCima.y][coordenadaCima.x];
    char caracterEsquerdaPontaBaixo = mapa[coordenadaBaixo.y][coordenadaBaixo.x];
    if((caracterEsquerdaPontaCima == 'Z' || caracterEsquerdaPontaBaixo == 'Z'))
    {
        return false;
    }
    return true;
}

void atualiza_hitbox_jogador(Jogador* jogadorPonteiro)
{
    Jogador jogador = *jogadorPonteiro;
    float larguraBoneco = (float)(LARGURA) / (float)(DIMENSAO_MATRIZ); 
    float alturaBoneco = (float)(ALTURA) / (float)(DIMENSAO_MATRIZ);
    float coordenadaX = (float)(jogador.posicaoX) - ((float)larguraBoneco / 2.0);
    float coordenadaY = jogador.posicaoY - alturaBoneco;

    float meioJogador = coordenadaX + (larguraBoneco / 2);
    float larguraHitboxExtremidades = larguraBoneco / 2;

    Rectangle hitbox = {coordenadaX, coordenadaY, larguraBoneco, alturaBoneco};
    Rectangle hitboxPe = {meioJogador - (larguraHitboxExtremidades / 2), coordenadaY + alturaBoneco + 1, larguraHitboxExtremidades, 1};
    Rectangle hitboxCabeca = {meioJogador - (larguraHitboxExtremidades / 2), coordenadaY - 1, larguraHitboxExtremidades, alturaBoneco / 10};
    Rectangle hitboxEsquerda = {coordenadaX + (larguraBoneco / 10), coordenadaY + (alturaBoneco / 4), 1, alturaBoneco / 1.5};
    Rectangle hitboxDireita = {coordenadaX + larguraBoneco - (larguraBoneco / 10), coordenadaY + (alturaBoneco / 4), 1, alturaBoneco / 1.5};
    jogadorPonteiro -> hitbox = hitbox;
    jogadorPonteiro -> hitboxPe = hitboxPe;
    jogadorPonteiro -> hitboxCabeca = hitboxCabeca;
    jogadorPonteiro -> hitboxEsquerda = hitboxEsquerda;
    jogadorPonteiro -> hitboxDireita = hitboxDireita;
}

void reseta_ociosidade(Jogador* jogador)
{
    jogador -> ocioso = false;
}

void reseta_invencibilidade(Jogador* jogador, float* temporizadorInvencibilidade)
{
    *temporizadorInvencibilidade = 0.0;
    jogador -> invencivel = false;
}

void ativa_acao_andar(Jogador* jogador)
{
    jogador -> acao = ACAO_ANDAR;
}

void ativa_acao_morrer(Jogador* jogador)
{
    jogador -> acao = ACAO_DANO;
}

void atualiza_dano_jogador(Jogador* jogador, float* tempoAnimacao)
{
    reseta_ociosidade(jogador);
    ativa_acao_morrer(jogador);
    jogador -> frameAtualAnimacao = 0;
    *tempoAnimacao = 0;
    jogador -> numVidasAtual -= 1;
    jogador -> invencivel = true;
}

void mover_jogador_horizontalmente(Jogador* jogador, float tempoFrame, char direcao)
{
    //Se direção for direita, move para a direita
    if(direcao == 'D')
    {
        jogador -> direcao = 1;
        jogador -> posicaoX += jogador -> velocidadeX * tempoFrame * (LARGURA / 1100.0);
    }
    //Se direção não for direita (Esquerda), move para a esquerda
    else
    {
        jogador -> direcao = -1;
        jogador -> posicaoX -= jogador -> velocidadeX * tempoFrame * (LARGURA / 1100.0);
    }
    reseta_ociosidade(jogador);
    ativa_acao_andar(jogador);
}

void move_jogador_escada(Jogador* jogador, float tempoFrame, char direcao)
{
    //Se direção for para cima, move para cima
    if(direcao == 'C')
    {
        jogador -> posicaoY -= VELOCIDADE_ESCADA * tempoFrame * (ALTURA / 900.0);
    }
    //Se direção não for para cima (Baixo), move para baixo
    else
    {
        jogador -> posicaoY += VELOCIDADE_ESCADA * tempoFrame * (ALTURA / 900.0);
    }
    reseta_ociosidade(jogador);
    ativa_acao_andar(jogador);
}

void ativa_acao_ocioso(Jogador* jogador)
{
    jogador -> acao = ACAO_OCIOSO;
}

void atualiza_animacao_jogador(Jogador* jogador)
{
    jogador -> frameAtualAnimacao++;
    if (jogador -> frameAtualAnimacao > 5)
    {
        jogador -> frameAtualAnimacao = 0;
    }
}