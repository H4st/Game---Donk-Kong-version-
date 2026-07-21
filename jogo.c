#include "raylib.h"
#include "lib/jogador.h"
#include "lib/config.h"
#include "lib/auxiliares.h"
#include "lib/inimigo.h"
#include "lib/desenho.h"
#include "lib/ranking.h"
#include <search.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

//Contratos de funções

void atualiza_pontuacao(float tempoFrame, float* acumuladorTempoFrameTime, Jogo* jogo);
void reseta_variaveis(Inimigo listaInimigos[], Jogador* jogador, int* numInimigos, float *temporizadorInvencibilidade);
void reinicia_jogo(char mapa[][DIMENSAO_MATRIZ], Jogo* jogo, Inimigo listaInimigos[], Jogador* jogador, int* numInimigos, float *temporizadorInvencibilidade, TIPO_PLACAR ranking[MAX_JOGADORES_RANKING]);
void inicializa_componentes(char mapa[][DIMENSAO_MATRIZ], Jogo* jogo, Inimigo listaInimigos[], Jogador* jogador, int* numInimigos);
void atualiza_input_nick(char nickname[], int *tamanho, Jogo jogo);
void reseta_nickname(TIPO_PLACAR* placarAtual, char nickname[], int* tamanhoNickname);
void alterna_tela_pause(Jogo* jogo);
bool venceu_jogo(Jogo jogo, int numFases);
void incrementa_fase(Jogo* jogo);
void atualiza_estado_jogo_vitoria(Jogo* jogo);
void incrementa_pontuacao_vitoria(Jogo* jogo, Jogador jogador);
void limpa_mapa(char mapa[][DIMENSAO_MATRIZ]);

int main(void)
{
    InitWindow(LARGURA, ALTURA, "Jogo"); //Inicializa janela, com certo tamanho e titulo
    InitAudioDevice();
    SetTargetFPS(60);// Ajusta a janela para 60 frames por segundo

    //Carrega os sprite sheets
    Texture2D spriteSheetPlayer = LoadTexture("Sprites/Personagens/Soldier/Soldier/Soldier.png");
    Texture2D spriteSheetCenario = LoadTexture("Sprites/Cenario/Medieval_tiles.png");
    Texture2D spriteSheetObjetos = LoadTexture("Sprites/Cenario/Medieval_props.png");
    Texture2D spriteSheetInimigos = LoadTexture("Sprites/Personagens/Orc/Orc/Orc.png");
    Texture2D spriteSheetCoracoes = LoadTexture("Sprites/Hud/Health_04_Heart_Red.png");
    Texture2D spriteIcone = LoadTexture("Sprites/Hud/Inventory_Slot_4.png");
    Texture2D spriteBackground = LoadTexture("Sprites/Background/cenario.png");
    Texture2D spriteMenuPause = LoadTexture("Sprites/Background/menu.png");
    Texture2D spriteMenuInicio = LoadTexture("Sprites/Background/inicio.png");
    Texture2D spriteVitoria = LoadTexture("Sprites/Background/vitoria.png");
    Texture2D spriteDerrota = LoadTexture("Sprites/Background/derrota.png");
    Texture2D spriteHallCampeoes = LoadTexture("Sprites/Background/hall-campeoes.png");
    Texture2D spriteRanking = LoadTexture("Sprites/Background/ranking.png");

    //Carrega fonte medieval
    Font fonteMedieval = LoadFontEx("Fontes/GermaniaOne-Regular.ttf", 48, NULL, 0);

    //Carrega áudios
    Music somTelaInicial = LoadMusicStream("Audio/telaInicial.mp3");
    Music somAmbiente = LoadMusicStream("Audio/dread castle.ogg");
    Sound somDerrota = LoadSound("Audio/derrota.mp3");
    Sound somPulo = LoadSound("Audio/pulo.ogg");
    Sound somDano = LoadSound("Audio/dano.mp3");
    Sound somPorta = LoadSound("Audio/porta.mp3");
    Sound somHover = LoadSound("Audio/hover-menu.mp3");
    Sound somVitoria = LoadSound("Audio/vitoria.wav");

    SetMusicVolume(somTelaInicial, VOLUME_AMBIENTE * 2);
    SetMusicVolume(somAmbiente, VOLUME_AMBIENTE);
    SetSoundVolume(somPulo, VOLUME_AMBIENTE);
    SetSoundVolume(somDano, VOLUME_AMBIENTE);
    SetSoundVolume(somPorta, VOLUME_AMBIENTE);
    SetSoundVolume(somHover, VOLUME_AMBIENTE * 0.5);

    //Variáveis de inicialização
    float tempoFrame = 0.0; //variável para armazenar os vals de GetFrameTime()
    float acumuladorTempoFrameTime = 0.0;
    bool rodando = true;
    Jogo jogo = {1, PONTUACAO_INICIAL, MENU};
    Inimigo listaInimigos[MAX_INIMIGOS] = {};
    char mapaJogo[DIMENSAO_MATRIZ][DIMENSAO_MATRIZ] = {};
    Jogador jogador = {0};
    int numInimigos = 0;
    float temporizadorInvencibilidade = 0.0;
    TIPO_PLACAR ranking[MAX_JOGADORES_RANKING] = {0};
    TIPO_PLACAR placarAtual = {0};
    char nickname[MAX_LETRAS_NICKNAME+1] = {};
    int tamanhoNickname = 0;

    //Variáveis de áudio
    bool tocouDerrota = false;

    //Botões
    float larguraBotoes = LARGURA / 3;
    float alturaBotoes = ALTURA / 12;
    float posicaoXBotoes = (LARGURA / 2) - (larguraBotoes / 2);
    float posicaoYBotoes = (ALTURA / 2) - (alturaBotoes / 2);
    float gapEntreBotoes = 10;
    //botões de pause
    Rectangle botaoMenuContinuar = {posicaoXBotoes, posicaoYBotoes, larguraBotoes, alturaBotoes};
    Rectangle botaoMenuVoltarAoMenu = {posicaoXBotoes, posicaoYBotoes + alturaBotoes + gapEntreBotoes, larguraBotoes, alturaBotoes};
    Rectangle botaoMenuSair = {posicaoXBotoes, posicaoYBotoes + (2 * alturaBotoes) + 2 * gapEntreBotoes, larguraBotoes, alturaBotoes};
    //botões do menu inicial
    Rectangle botaoInicioNovoJogo = {posicaoXBotoes, posicaoYBotoes / 1.3, larguraBotoes, 1.5 * alturaBotoes};
    Rectangle botaoInicioRanking = {posicaoXBotoes, (posicaoYBotoes + alturaBotoes + gapEntreBotoes) / 1.1, larguraBotoes, 1.5 * alturaBotoes};
    Rectangle botaoInicioSair = {posicaoXBotoes, posicaoYBotoes + (2 * alturaBotoes) + 2 * gapEntreBotoes, larguraBotoes, 1.5 * alturaBotoes};
    //botões de reiniciar e voltar ao menu das telas de derrota e vitória
    Rectangle botaoReiniciar = {posicaoXBotoes, posicaoYBotoes / 1.3, larguraBotoes, 1.5 * alturaBotoes};
    Rectangle botaoVoltarMenu = {posicaoXBotoes, (posicaoYBotoes + alturaBotoes + gapEntreBotoes) / 1.1, larguraBotoes, 1.5 * alturaBotoes};
    //botão de voltar ao menu da tela de ranking
    Rectangle botaoVoltarMenuRanking = {posicaoXBotoes, ALTURA - (alturaBotoes * 1.5), larguraBotoes, alturaBotoes};

    int numFases = num_fases();
    int alturaTile = ALTURA / DIMENSAO_MATRIZ;

    //variáveis de animação
    float tempoAnimacao = 0.0;
    float velocidadeAnimacao = 0.15;

    //Este laco repete enquanto a janela nao for fechada
    //Utilizamos ele para atualizar o estado do programa / jogo
    while (!WindowShouldClose() && rodando)
    {
        UpdateMusicStream(somTelaInicial);
        
        //TESTA TECLA DE PAUSE SE JOGO FOI INICIADO OU ESTÁ PAUSADO
        if(IsKeyPressed(KEY_TAB) && (jogo.estadoJogo == INICIADO || jogo.estadoJogo == PAUSADO))
        {
            alterna_tela_pause(&jogo);
        }
        //TODOS OS AJUSTES SÓ SÃO FEITOS SE O JOGO NÃO ESTIVER PAUSADO E FOR INICIADO, E NÃO FOR ESTABELECIDA NENHUMA CONDIÇÃO DE VITÓRIA OU DERROTA
        if(jogo.estadoJogo == INICIADO)
        {
            UpdateMusicStream(somAmbiente);
            tempoFrame = GetFrameTime();
            if(!IsMusicStreamPlaying(somAmbiente))
            {
                PlayMusicStream(somAmbiente);
            }
            if(jogo.pontuacao > 0)
            {
                atualiza_pontuacao(tempoFrame, &acumuladorTempoFrameTime, &jogo);
            }
            //ajusta animação
            tempoAnimacao += tempoFrame;
            if (tempoAnimacao >= velocidadeAnimacao)
            {
                tempoAnimacao = 0;
                //animação para o jogador
                atualiza_animacao_jogador(&jogador);
                //animação para os inimigos
                atualiza_animacao_inimigos(listaInimigos, numInimigos);
            }

            //padrão da animação = ocioso
            jogador.ocioso = true;
            jogador.noChao = jogador_no_chao(jogador, mapaJogo);
            jogador.bateuCabeca = jogador_bateu_cabeca(jogador, mapaJogo);

            if((tecla_subir_segurada() || tecla_descer_segurada()) && jogador_na_escada(jogador, mapaJogo))
            {
                jogador.naEscada = true;
                jogador.velocidadeY = 0;
            }
            if(!jogador_na_escada(jogador, mapaJogo))
            {
                jogador.naEscada = false;
            }
            
            //andar para a direita
            if(tecla_andar_direita_segurada() && pode_andar_direita(jogador, mapaJogo))
            {
                mover_jogador_horizontalmente(&jogador, tempoFrame, 'D');
            }
            //andar para a esquerda
            if(tecla_andar_esquerda_segurada() && pode_andar_esquerda(jogador, mapaJogo))
            {
                mover_jogador_horizontalmente(&jogador, tempoFrame, 'E');
            }
            //subir escada
            if(tecla_subir_segurada())
            {
                if(pode_subir(jogador, mapaJogo))
                {
                    move_jogador_escada(&jogador, tempoFrame, 'C');
                }
            }
            //descer escada
            if(tecla_descer_segurada())
            {
                if(pode_descer(jogador, mapaJogo) && !jogador_no_chao(jogador, mapaJogo))
                {
                    move_jogador_escada(&jogador, tempoFrame, 'D');
                }
            }

            //PULO
            if(IsKeyPressed(KEY_SPACE) && jogador.noChao && !jogador.naEscada)
            {
                jogador.velocidadeY -= FORCA_PULO;
                PlaySound(somPulo);
            }
            //ABRIR PORTA E PASSAR DE FASE
            if(IsKeyPressed(KEY_ENTER) && jogador_no_final(jogador, mapaJogo))
            {
                PlaySound(somPorta);
                WaitTime(0.1);
                if(venceu_jogo(jogo, numFases))
                {
                    //atualiza estado do jogo e aumenta pontuação com base na vida
                    PlaySound(somVitoria);
                    atualiza_estado_jogo_vitoria(&jogo);
                    incrementa_pontuacao_vitoria(&jogo, jogador);
                }
                else
                {
                    incrementa_fase(&jogo);
                    reseta_variaveis(listaInimigos, &jogador, &numInimigos, &temporizadorInvencibilidade);
                    inicializa_componentes(mapaJogo, &jogo, listaInimigos, &jogador, &numInimigos);
                }
            }

            //MOVIMENTO VERTICAL DO JOGADOR
                //GATILHOS PARA A GRAVIDADE
            if((!jogador.noChao || jogador.velocidadeY != 0) && (!jogador.naEscada))
            {
                movimenta_verticalmente(&jogador);
            }
                //RESETA VELOCIDADE VERTICAL QUANDO ESTIVER NO CHÃO
            if((jogador.noChao && jogador.velocidadeY > 0) || jogador_estara_no_chao(jogador, mapaJogo))
            {
                jogador.velocidadeY = 0;
            }
                //JOGADOR BATENDO A CABEÇA
            if(jogador.bateuCabeca && !jogador.noChao)
            {
                jogador.velocidadeY = 0;
                jogador.posicaoY += 0;
            }
            //movimentação dos inimigos
            for(int i = 0; i < numInimigos; i++)
            {
                movimenta_inimigo(&listaInimigos[i]);
                if(inimigo_chegou_no_limite(listaInimigos[i], mapaJogo))
                {
                    listaInimigos[i].direcao *= -1;
                }
            }

            //checagem de dano sofrido do inimigo
            if(jogador_sofreu_dano(jogador.hitbox, listaInimigos, numInimigos) && (!jogador.invencivel))
            {
                PlaySound(somDano);
                atualiza_dano_jogador(&jogador, &tempoAnimacao);
            }
            
            //incrementa temporizador de invencibilidade
            if(jogador.invencivel)
            {
                temporizadorInvencibilidade += tempoFrame;
                //força animação de dano
                if(temporizadorInvencibilidade < 0.4)
                {
                    ativa_acao_morrer(&jogador);
                    reseta_ociosidade(&jogador);
                }
                //reseta a invencibilidade se chegar no tempo máximo de invencibilidade
                if(temporizadorInvencibilidade >= TEMPO_INVENCIBILIDADE)
                {
                    reseta_invencibilidade(&jogador, &temporizadorInvencibilidade);
                }
            }
            //reseta animação se ocioso
            if(jogador.ocioso)
            {
                ativa_acao_ocioso(&jogador);
            }
            if(jogador_morto(jogador) || !jogador_no_limite(jogador))
            {
                jogo.estadoJogo = DERROTA;
            }
        }

        // Atualiza o que e mostrado na tela a partir do estado do jogo
        BeginDrawing(); //Inicia o ambiente de desenho na tela
        ClearBackground(BLACK); //Limpa a tela e define cor de fundo
        desenha_background(spriteBackground);
        desenha_mapa(mapaJogo, &spriteSheetCenario, &spriteSheetObjetos);
        desenha_inimigos(listaInimigos, spriteSheetInimigos, numInimigos);
        desenha_jogador(&jogador, spriteSheetPlayer);
        desenha_hud(spriteSheetCoracoes, spriteIcone, jogador, jogo, fonteMedieval);
        atualiza_hitbox_jogador(&jogador);
        atualiza_hitbox_inimigos(listaInimigos, numInimigos);

        //DESENHA AS CAMADAS DE SOBREPOSIÇÃO
        //PAUSE
        if(jogo.estadoJogo == PAUSADO)
        {
            desenha_pause(spriteMenuPause, botaoMenuContinuar, botaoMenuVoltarAoMenu, botaoMenuSair, fonteMedieval, somHover);
            //CHECAGEM DAS ÁREAS CLICÁVEIS DO MENU
            if(CheckCollisionPointRec(GetMousePosition(), botaoMenuContinuar) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                jogo.estadoJogo = INICIADO;
            }
            if(CheckCollisionPointRec(GetMousePosition(), botaoMenuVoltarAoMenu) && IsMouseButtonReleased(MOUSE_LEFT_BUTTON))
            {
                jogo.estadoJogo = MENU;
                jogador.numVidasAtual = 0;
                StopMusicStream(somAmbiente);
            }
            if(CheckCollisionPointRec(GetMousePosition(), botaoMenuSair) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                rodando = false;
            }
        }
        //MENU PRINCIPAL
        if(jogo.estadoJogo == MENU)
        {
            desenha_menu(spriteMenuInicio, botaoInicioNovoJogo, botaoInicioRanking, botaoInicioSair, fonteMedieval, somHover);
            if(!IsMusicStreamPlaying(somTelaInicial))
            {
                PlayMusicStream(somTelaInicial);
            }
            //CHECAGEM DAS ÁREAS CLICÁVEIS DO MENU DE INÍCIO
            if(CheckCollisionPointRec(GetMousePosition(), botaoInicioNovoJogo) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                reinicia_jogo(mapaJogo, &jogo, listaInimigos, &jogador, &numInimigos, &temporizadorInvencibilidade, ranking);
                StopMusicStream(somTelaInicial);
            }
            if(CheckCollisionPointRec(GetMousePosition(), botaoInicioRanking) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                jogo.estadoJogo = RANKING;
            }
            if(CheckCollisionPointRec(GetMousePosition(), botaoInicioSair) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                rodando = false;
            }
        }
        //RANKING
        if(jogo.estadoJogo == RANKING)
        {
            desenha_ranking(ranking, spriteRanking, fonteMedieval, botaoVoltarMenuRanking, somHover);
            if(CheckCollisionPointRec(GetMousePosition(), botaoVoltarMenuRanking) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                jogo.estadoJogo = MENU;
            }
        }

        //DERROTA
        if(jogo.estadoJogo == DERROTA)
        {
            if(!tocouDerrota)
            {
                PlaySound(somDerrota);
                tocouDerrota = true;
            }
            desenha_tela_final(spriteDerrota, botaoReiniciar, botaoVoltarMenu, fonteMedieval, somHover);
            if(CheckCollisionPointRec(GetMousePosition(), botaoReiniciar) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                jogador.numVidasAtual = 0;
                reinicia_jogo(mapaJogo, &jogo, listaInimigos, &jogador, &numInimigos, &temporizadorInvencibilidade, ranking);
                jogo.estadoJogo = INICIADO;
                tocouDerrota = false;
            }
            if(CheckCollisionPointRec(GetMousePosition(), botaoVoltarMenu) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                jogo.estadoJogo = MENU;
                tocouDerrota = false;
            }
        }

        //VITÓRIA
        if(jogo.estadoJogo == VITORIA)
        {
            jogador.numVidasAtual = 0;
            if(pontuacao_suficiente_para_ranking(jogo.pontuacao, ranking))
            {
                tamanhoNickname = strlen(nickname);
                desenha_tela_hall_campeoes(spriteHallCampeoes, nickname, fonteMedieval);
                atualiza_input_nick(nickname, &tamanhoNickname, jogo);
                // Enter
                if (IsKeyPressed(KEY_ENTER) && tamanhoNickname > 0)
                {
                    memset(&placarAtual, 0, sizeof(TIPO_PLACAR));
                    strcpy(placarAtual.nome, nickname);
                    placarAtual.pontuacao = jogo.pontuacao;
                    cria_novo_ranking(ranking, ranking, posicao_jogador_no_ranking(jogo.pontuacao, ranking), placarAtual);
                    escreve_ranking(ranking);
                    reseta_nickname(&placarAtual, nickname, &tamanhoNickname);
                    jogo.estadoJogo = MENU;
                }
            }
            else
            {
                desenha_tela_final(spriteVitoria, botaoReiniciar, botaoVoltarMenu, fonteMedieval, somHover);
                if(CheckCollisionPointRec(GetMousePosition(), botaoReiniciar) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    reinicia_jogo(mapaJogo, &jogo, listaInimigos, &jogador, &numInimigos, &temporizadorInvencibilidade, ranking);
                    jogo.estadoJogo = INICIADO;
                }
                if(CheckCollisionPointRec(GetMousePosition(), botaoVoltarMenu) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    reinicia_jogo(mapaJogo, &jogo, listaInimigos, &jogador, &numInimigos, &temporizadorInvencibilidade, ranking);
                    jogo.estadoJogo = MENU;
                }
            }
        }
        DrawRectangleRec(jogador.hitbox, WHITE);
        EndDrawing(); //Finaliza o ambiente de desenho na tela
    }
    UnloadTexture(spriteSheetPlayer);
    UnloadTexture(spriteSheetCenario);
    UnloadTexture(spriteSheetObjetos);
    UnloadTexture(spriteSheetInimigos);
    UnloadTexture(spriteSheetCoracoes);
    UnloadTexture(spriteIcone);
    UnloadTexture(spriteBackground);
    UnloadTexture(spriteMenuPause);
    UnloadTexture(spriteMenuInicio);
    UnloadTexture(spriteVitoria);
    UnloadTexture(spriteDerrota);
    UnloadTexture(spriteHallCampeoes);
    UnloadTexture(spriteRanking);
    UnloadMusicStream(somTelaInicial);
    UnloadMusicStream(somAmbiente);
    UnloadSound(somDerrota);
    UnloadSound(somPulo);
    UnloadSound(somDano);
    UnloadSound(somPorta);
    UnloadSound(somHover);
    UnloadSound(somVitoria);   
    UnloadFont(fonteMedieval);
    CloseAudioDevice();
    CloseWindow(); // Fecha a janela
    return 0;
}

//Pontuação cai 1 ponto a cada segundo
void atualiza_pontuacao(float tempoFrame, float* acumuladorTempoFrameTime, Jogo* jogo)
{
    *acumuladorTempoFrameTime += tempoFrame;
    if(*acumuladorTempoFrameTime >= 1)
    {
        jogo -> pontuacao -= 1;
        *acumuladorTempoFrameTime = 0;
    }
}

void reseta_variaveis(Inimigo listaInimigos[], Jogador* jogador, int* numInimigos, float *temporizadorInvencibilidade)
{
    int numVidas = jogador -> numVidasAtual;
    //Zera o array de inimigos
    memset(listaInimigos, 0, sizeof(Inimigo) * MAX_INIMIGOS);
    //Zera o jogador
    *jogador = (Jogador)
    {
        .numMaxVidas = NUM_VIDAS_TOTAL,
        .numVidasAtual = NUM_VIDAS_TOTAL,
        .posicaoX = 0.0,
        .posicaoY = 0.0,
        .velocidadeX = 0.0,
        .velocidadeY = 0.0,
        .acao = 0,
        .direcao = 1,
        .frameAtualAnimacao = 0,
        .naEscada = false,
        .noChao = true,
        .bateuCabeca = false,
        .invencivel = false,
        .vivo = true,
        .ocioso = true
    };
    *numInimigos = 0;
    *temporizadorInvencibilidade = 0.0;
    if(numVidas > 0)
    {   
        jogador -> numVidasAtual = numVidas;
    }
}

void reinicia_jogo(char mapa[][DIMENSAO_MATRIZ], Jogo* jogo, Inimigo listaInimigos[], Jogador* jogador, int* numInimigos, float *temporizadorInvencibilidade, TIPO_PLACAR ranking[MAX_JOGADORES_RANKING])
{
    jogo -> estadoJogo = INICIADO;
    jogo -> fase = 1;
    limpa_mapa(mapa);
    reseta_variaveis(listaInimigos, jogador, numInimigos, temporizadorInvencibilidade);
    inicializa_componentes(mapa, jogo, listaInimigos, jogador, numInimigos);
    jogo -> pontuacao = PONTUACAO_INICIAL;
    preenche_ranking_vazio(ranking);
    le_ranking(ranking);
}

void limpa_mapa(char mapa[][DIMENSAO_MATRIZ])
{
    for(int i = 0; i < DIMENSAO_MATRIZ; i++)
    {
        for(int j = 0; j < DIMENSAO_MATRIZ; j++)
        {
            mapa[i][j] = ' ';
        }
    }
}

void inicializa_componentes(char mapa[][DIMENSAO_MATRIZ], Jogo* jogo, Inimigo listaInimigos[], Jogador* jogador, int* numInimigos)
{
    le_mapa_txt(jogo -> fase, mapa);
    inicializa_jogador(mapa, jogador);
    inicializa_inimigos(mapa, listaInimigos, numInimigos);
}

void atualiza_input_nick(char nickname[], int *tamanho, Jogo jogo)
{
    int tecla = GetCharPressed();

    //Enquanto houver tecla sendo pressionada
    while (tecla > 0)
    {
        // Letras, números e espaço
        if ((tecla >= 32) && (tecla <= 125) && (*tamanho < MAX_LETRAS_NICKNAME))
        {
            nickname[*tamanho] = (char)tecla;
            (*tamanho)++;
            //coloca como string
            nickname[*tamanho] = '\0';
        }
        tecla = GetCharPressed();
    }

    // Backspace
    if (IsKeyPressed(KEY_BACKSPACE) && *tamanho > 0)
    {
        (*tamanho)--;
        nickname[*tamanho] = '\0';
    }
}

void alterna_tela_pause(Jogo* jogo)
{
    if(jogo -> estadoJogo == INICIADO)
    {
        jogo -> estadoJogo = PAUSADO;
    }
    else
    {
        jogo -> estadoJogo = INICIADO;
    }
}

bool venceu_jogo(Jogo jogo, int numFases)
{
    return jogo.fase == numFases;
}

void incrementa_fase(Jogo* jogo)
{
    jogo -> fase += 1;
}

void atualiza_estado_jogo_vitoria(Jogo* jogo)
{
    jogo -> estadoJogo = VITORIA;
}

void reseta_nickname(TIPO_PLACAR* placarAtual, char nickname[], int* tamanhoNickname)
{
    memset(nickname, '\0', MAX_LETRAS_NICKNAME + 1);
    *tamanhoNickname = 0;
}

void incrementa_pontuacao_vitoria(Jogo* jogo, Jogador jogador)
{
    jogo -> pontuacao += jogador.numVidasAtual * 20;
}