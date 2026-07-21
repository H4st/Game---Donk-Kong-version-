#include <stdio.h>
#include "raylib.h"
#include "config.h"
#include "estruturas.h"
#include "auxiliares.h"
#include "ranking.h"

void desenha_botao(Rectangle botao, char *texto, Font fonte, Sound somHover)
{
    //Texto dentro do botão
    int tamanhoFonte = 30;
    float espacamento = 1.0;
    Color corBotao = {0};
    //largura em pixels do texto na fonte
    Vector2 tamanhoTexto = MeasureTextEx(fonte, texto, tamanhoFonte, espacamento);
    float posTextoX = botao.x + (botao.width - tamanhoTexto.x) / 2;
    float posTextoY = botao.y + (botao.height - tamanhoTexto.y) / 2;
    //Muda a cor se o mouse está sobre o botão. Hover
    bool mouseSobreBotao = CheckCollisionPointRec(GetMousePosition(), botao);
    if(mouseSobreBotao)
    {
        corBotao = (Color){80, 60, 120, 255};
        PlaySound(somHover);
    }
    else
    {
        corBotao = (Color){50, 35, 80, 255};
    }
    //desenha o botão base
    DrawRectangleRounded(botao, 0.2, 10, corBotao);
    // Desenha texto no botão
    DrawTextEx(fonte, texto, (Vector2){posTextoX, posTextoY}, tamanhoFonte, espacamento, GOLD);
    // Borda dourada
    DrawRectangleRoundedLines(botao, 0.2, 10, GOLD);
}

void desenha_coracoes(Texture2D spriteSheetCoracoes, Jogador jogador)
{
    float altura = ALTURA / DIMENSAO_MATRIZ;
    float largura = LARGURA / DIMENSAO_MATRIZ;
    int vidasTomadas = jogador.numMaxVidas - jogador.numVidasAtual;
    Rectangle coracaoInteiro = {0, 0, 16, 16};
    Rectangle coracaoVazio = {64, 0, 16, 16};
    Rectangle destCoracao = {0, 0, largura, altura};

    //desenha corações
    for(int i = 0; i < jogador.numMaxVidas; i++)
    {
        destCoracao.x = (1 + i) * largura;
        if(i < jogador.numVidasAtual)
        {
            DrawTexturePro(spriteSheetCoracoes, coracaoInteiro, destCoracao, (Vector2){0,0}, 0, WHITE);
        }
        else
        {
            DrawTexturePro(spriteSheetCoracoes, coracaoVazio, destCoracao, (Vector2){0,0}, 0, WHITE);
        }
    }
}

void desenha_pontuacao(Jogo jogo, Font fonte)
{
    int tamanhoFonte = 20;
    float espacamento = 1.0;
    char texto[11];
    //largura em pixels do texto na fonte
    sprintf(texto, "Pontuacao: %d", jogo.pontuacao);
    Vector2 tamanhoTexto = MeasureTextEx(fonte, "Pontuação", tamanhoFonte, espacamento);
    DrawTextEx(fonte, texto, (Vector2){(LARGURA / 2) - (tamanhoTexto.x ), 0}, tamanhoFonte, espacamento, GOLD);
}

void desenha_icone(Texture2D spriteIcone)
{
    float altura = ALTURA / DIMENSAO_MATRIZ;
    float largura = LARGURA / DIMENSAO_MATRIZ;
    Rectangle icone = {4, 4, 23, 23};
    Rectangle destIcone = {0, 0, largura, altura};
    DrawTexturePro(spriteIcone, icone, destIcone, (Vector2){0,0}, 0, WHITE);
}

void desenha_tela_final(Texture2D sprite, Rectangle botaoReiniciar, Rectangle botaoVoltarMenu, Font fonte, Sound somHover)
{
    Rectangle final = {0, 0, 1448, 1086};
    Rectangle dest = {0, 0, LARGURA, ALTURA};
    //Desenha tela final
    DrawTexturePro(sprite, final, dest, (Vector2){0,0}, 0, WHITE);
    desenha_botao(botaoReiniciar, "Reiniciar", fonte, somHover);
    desenha_botao(botaoVoltarMenu, "Menu principal", fonte, somHover);
}

void desenha_tela_hall_campeoes(Texture2D fundo, char nickname[], Font fonte)
{
    Rectangle bg = {0, 0, fundo.width,fundo.height};
    Rectangle dest = {0, 0, LARGURA, ALTURA};
    DrawTexturePro(fundo, bg, dest, (Vector2){0, 0}, 0, WHITE);
    Rectangle caixaTexto = {LARGURA/2 - (LARGURA / 4), ALTURA/2, (LARGURA / 2), (ALTURA / 15)};
    DrawRectangleRounded(caixaTexto, 0.2f, 10, Fade(BLACK, 0.7f));
    DrawRectangleRoundedLines(caixaTexto, 0.2f, 10, GOLD);
    DrawTextEx(fonte, nickname, (Vector2){caixaTexto.x + 15, caixaTexto.y + (caixaTexto.height / 4)}, 35, 1, GOLD);
    DrawTextEx(fonte, "Digite seu nome:", (Vector2){caixaTexto.x, caixaTexto.y - 50}, 30, 1, WHITE);
}

void desenha_menu(Texture2D spriteMenu, Rectangle botaoNovoJogo, Rectangle botaoRanking, Rectangle botaoSair, Font fonte, Sound somHover)
{
    Rectangle menu = {0, 0, 1402, 1122};
    Rectangle destMenu = {0, 0, LARGURA, ALTURA};
    //Desenha menu
    DrawTexturePro(spriteMenu, menu, destMenu, (Vector2){0,0}, 0, WHITE);
    desenha_botao(botaoNovoJogo, "Novo jogo", fonte, somHover);
    desenha_botao(botaoRanking, "Ranking", fonte, somHover);
    desenha_botao(botaoSair, "Sair", fonte, somHover);
}

void desenha_nivel_fase(Jogo jogo, Font fonte)
{
    int tamanhoFonte = 20;
    float espacamento = 1.0;
    char texto[10];
    sprintf(texto, "Fase: %d", jogo.fase);
    Vector2 tamanhoTexto = MeasureTextEx(fonte, "Fase", tamanhoFonte, espacamento);
    DrawTextEx(fonte, texto, (Vector2){(LARGURA) - (tamanhoTexto.x * 2), 0}, tamanhoFonte, espacamento, GOLD);
}

void desenha_hud(Texture2D spriteSheetCoracoes, Texture2D spriteIcone, Jogador jogador, Jogo jogo, Font fonte)
{
    desenha_icone(spriteIcone);
    desenha_coracoes(spriteSheetCoracoes, jogador);
    desenha_pontuacao(jogo, fonte);
    desenha_nivel_fase(jogo, fonte);
}

void desenha_background(Texture2D spriteBackground)
{
    Rectangle background = {0, 0, 1536, 1024};
    Rectangle destBackground = {0, 0, LARGURA, ALTURA};
    DrawTexturePro(spriteBackground, background, destBackground, (Vector2){0,0}, 0, WHITE);
}

void desenha_pause(Texture2D spriteMenu, Rectangle botaoMenuContinuar, Rectangle botaoMenuVoltarAoMenu, Rectangle botaoMenuSair, Font fonte, Sound somHover)
{
    Rectangle menu = {0, 0, 534, 643};
    Rectangle destMenu = {(LARGURA / 2) - (LARGURA / 4), (ALTURA / 2) - (ALTURA / 3), LARGURA / 2, ALTURA / 1.5};
    //Desenha fundo
    DrawRectangle(0,0, LARGURA, ALTURA, Fade(BLACK, 0.75f));
    //Desenha menu
    DrawTexturePro(spriteMenu, menu, destMenu, (Vector2){0,0}, 0, WHITE);
    desenha_botao(botaoMenuContinuar, "Continuar", fonte, somHover);
    desenha_botao(botaoMenuVoltarAoMenu, "Menu principal", fonte, somHover);
    desenha_botao(botaoMenuSair, "Sair", fonte, somHover);
}

void desenha_tile(float posicaoX, float posicaoY, Texture2D spriteSheet)
{
    float larguraTile = (float) LARGURA / (float) DIMENSAO_MATRIZ;
    float alturaTile = (float) ALTURA / (float) DIMENSAO_MATRIZ;
    Rectangle tile = {160, 464, 147, 40};
    Rectangle dest_tile = {posicaoX, posicaoY, larguraTile, alturaTile};

    DrawTexturePro(spriteSheet, tile, dest_tile, (Vector2){0,0}, 0, WHITE);
}

void desenha_escada(float posicaoX, float posicaoY, Texture2D spriteSheet)
{
    float larguraTile = (float) LARGURA / (float) DIMENSAO_MATRIZ;
    float alturaTile = (float) ALTURA / (float) DIMENSAO_MATRIZ;
    Rectangle tile = {195, 94, 35, 70};
    Rectangle dest_tile = {posicaoX, posicaoY, larguraTile * 1.5, alturaTile};
    DrawTexturePro(spriteSheet, tile, dest_tile, (Vector2){0,0}, 0, WHITE);
}

void desenha_jogador(Jogador* jogador, Texture2D spriteSheet)
{
    float larguraBoneco = (float) LARGURA / DIMENSAO_MATRIZ;
    float alturaBoneco = (float) ALTURA / DIMENSAO_MATRIZ;

    Rectangle jogadorAnimacao = {40 + (100 * jogador -> frameAtualAnimacao), 37 + (100 * jogador -> acao), 20 * jogador -> direcao, 20}; //qual pedaço da imagem do soldier.png vai ser pega (40, 37), largura e altura (100, 100) padrão
    Rectangle destPlayer = {jogador -> posicaoX, jogador -> posicaoY, larguraBoneco, alturaBoneco}; //x e y do player e largura e altura redimensionada do boneco
    DrawTexturePro(spriteSheet, jogadorAnimacao, destPlayer, (Vector2){larguraBoneco / 2, alturaBoneco}, 0, WHITE);
}
void desenha_inimigos(Inimigo listaInimigos[], Texture2D spriteSheet, int numInimigos)
{
    float larguraBoneco = (float) LARGURA /  (float) DIMENSAO_MATRIZ;
    float alturaBoneco = (float) ALTURA / (float) DIMENSAO_MATRIZ;

    for(int i = 0; i < numInimigos; i++)
    {
        Rectangle inimigoAnimacao = {40 + (100 * listaInimigos[i].frameAtualAnimacao), 137, 20 * listaInimigos[i].direcao, 20}; //qual pedaço da imagem do orc.png vai ser pega (40, 37), largura e altura (100, 100) padrão
        Rectangle destInimigo = {listaInimigos[i].posicaoX, listaInimigos[i].posicaoY, larguraBoneco, alturaBoneco}; //x e y do inimigo e largura e altura redimensionada do boneco
        DrawTexturePro(spriteSheet, inimigoAnimacao, destInimigo, (Vector2){larguraBoneco/2, alturaBoneco}, 0, WHITE);
    }
}

void desenha_final(int posicaoX, int posicaoY, Texture2D spriteSheet)
{
    float larguraTile = LARGURA / DIMENSAO_MATRIZ;
    float alturaTile = ALTURA / DIMENSAO_MATRIZ;
    Rectangle tile = {70, 30, 45, 55};
    Rectangle dest_tile = {posicaoX, posicaoY, larguraTile*1.25, alturaTile};

    DrawTexturePro(spriteSheet, tile, dest_tile, (Vector2){0,0}, 0, WHITE);
}

void desenha_mapa(char mapa[][DIMENSAO_MATRIZ], Texture2D* spriteSheetCenario, Texture2D* spriteSheetObjetos)
{
    float posicaoX = 0.0, posicaoY = 0.0;
    char caracterPosicaoAtual;
    
    for(int i = 0; i < DIMENSAO_MATRIZ; i++)
    {
        posicaoY = ((float) ALTURA / DIMENSAO_MATRIZ) * i;
        for(int j = 0; j < DIMENSAO_MATRIZ; j++)
        {
            posicaoX = ((float) LARGURA / DIMENSAO_MATRIZ) * j;
            caracterPosicaoAtual = mapa[i][j];
            switch(caracterPosicaoAtual)
            {
                //tiles
                case 'Z':
                    desenha_tile(posicaoX, posicaoY, *spriteSheetCenario);
                    break;
                //escadas
                case 'H':
                case 'S':
                case 'D':
                    desenha_escada(posicaoX, posicaoY, *spriteSheetObjetos);
                    break;
                case 'F':
                    desenha_final(posicaoX, posicaoY, *spriteSheetObjetos);
                    break;
            }
        }
    }
}

void desenha_pontuacao_jogador(TIPO_PLACAR placar, Font fonte, int i)
{
    char texto[100];
    float y = (ALTURA/4) + i * (ALTURA / 18);
    sprintf(texto, "%d", i + 1);
    DrawTextEx(fonte, texto, (Vector2){LARGURA / 5, y}, 30 , 1, GOLD);
    DrawTextEx(fonte, placar.nome, (Vector2){LARGURA / 3.5, y}, 30, 1, WHITE);
    sprintf(texto, "%d", placar.pontuacao);
    DrawTextEx(fonte, texto, (Vector2){LARGURA / 1.4, y}, 30, 1, GOLD);
}

void desenha_ranking(TIPO_PLACAR ranking[MAX_JOGADORES_RANKING], Texture2D spriteRanking, Font fonte, Rectangle botaoMenu, Sound somHover)
{
    Rectangle final = {0, 0, 1536, 1024};
    Rectangle dest = {0, 0, LARGURA, ALTURA};
    DrawTexturePro(spriteRanking, final, dest, (Vector2){0,0}, 0, WHITE);
    imprime_ranking(ranking, fonte);
    desenha_botao(botaoMenu, "Menu principal", fonte, somHover);
}