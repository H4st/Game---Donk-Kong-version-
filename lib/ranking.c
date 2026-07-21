#include "config.h"
#include "estruturas.h"
#include "desenho.h"
#include <stdio.h>

void le_ranking(TIPO_PLACAR placar[])
{
    FILE *arquivo;
    int indice = 0;
    if(!(arquivo = fopen("ranking/ranking.bin","rb")))
    {
        printf("Erro na abertura!");
    }
    else
    {
        for(int i = 0; i < MAX_JOGADORES_RANKING; i++)
        {
            fread(&placar[i], sizeof(TIPO_PLACAR), 1, arquivo);
        }
        fclose(arquivo);
    }
}

bool pontuacao_suficiente_para_ranking(int pontuacao, TIPO_PLACAR placar[MAX_JOGADORES_RANKING])
{
    //verifica se a pontuação do jogador é maior que a do último do ranking atual
    return pontuacao >= placar[MAX_JOGADORES_RANKING-1].pontuacao;
}

int posicao_jogador_no_ranking(int pontuacao, TIPO_PLACAR placar[MAX_JOGADORES_RANKING])
{
    int pontuacaoRankingAtual = 0;
    for(int i = 0; i < MAX_JOGADORES_RANKING; i++)
    {
        pontuacaoRankingAtual = placar[i].pontuacao;
        if(pontuacao >= pontuacaoRankingAtual)
        {
            return i;
        }
    }
}

void cria_novo_ranking(TIPO_PLACAR placarNovo[], TIPO_PLACAR placar[MAX_JOGADORES_RANKING], int posicaoNoRanking, TIPO_PLACAR placarAtual)
{
    for(int i = MAX_JOGADORES_RANKING - 1; i > posicaoNoRanking; i--)
    {
        placarNovo[i] = placar[i - 1];
    }

    placarNovo[posicaoNoRanking] = placarAtual;
}

void escreve_ranking(TIPO_PLACAR placarNovo[MAX_JOGADORES_RANKING])
{
    FILE *arquivo;
    if(!(arquivo = fopen("ranking/ranking.bin","wb")))
    {
        printf("Erro na abertura 2\n"); 
    }
    else
    {
        if (fwrite(placarNovo, sizeof(TIPO_PLACAR), MAX_JOGADORES_RANKING, arquivo) != MAX_JOGADORES_RANKING)
        {
            printf("Erro na escrita!\n");
        }
    }
    fclose(arquivo);
}

void imprime_ranking(TIPO_PLACAR ranking[MAX_JOGADORES_RANKING], Font fonte)
{
    FILE* arquivoBin;
    TIPO_PLACAR placar;
    int indice = 0;
    arquivoBin = fopen("ranking/ranking.bin", "rb");
    if(arquivoBin != NULL)
    {
        while(fread(&placar, sizeof(placar), 1, arquivoBin) == 1)
        {
            desenha_pontuacao_jogador(placar, fonte, indice);
            indice++;
        }
    }
    fclose(arquivoBin);
}

void preenche_ranking_vazio(TIPO_PLACAR ranking[])
{
    for(int i = 0; i < MAX_JOGADORES_RANKING; i++)
    {
        ranking[i] = (TIPO_PLACAR){"", 0.0};
    }
}