#include <stdbool.h>
#include "config.h"
#include "estruturas.h"
#include <math.h>
#include <dirent.h>
#include <stdio.h>


//retorna um tile (largura do tile do mapa e altura do tile)
Tile dimensaoTile()
{
    float larguraTile = (float) LARGURA / (float) DIMENSAO_MATRIZ;
    float alturaTile = (float) ALTURA / (float) DIMENSAO_MATRIZ;
    Tile tile = {larguraTile, alturaTile};
    return tile;
}

//dadas duas coordenadas, retorna sua posição na matriz
Coordenada posicaoNaMatriz(float x, float y)
{
    Tile dimensao = dimensaoTile();
    int posicaoXMatriz = floor(x / dimensao.larguraTile);
    int posicaoYMatriz = floor((y - 1) / dimensao.alturaTile);
    Coordenada coordenada = {posicaoXMatriz, posicaoYMatriz};
    return coordenada;
}

bool eh_bloco_subida(char mapa[DIMENSAO_MATRIZ][DIMENSAO_MATRIZ], int x, int y)
{
    char caracterAtual = mapa[y][x];
    //caso base, caracter atual == 'S'
    if(caracterAtual == 'S')
    {
        return true;
    }
    //caso base em que dá falso
    if(caracterAtual == 'Z' || caracterAtual == 'D' || caracterAtual == 'E' || caracterAtual == 'P' || caracterAtual == 'F' || caracterAtual == ' ')
    {
        return false;
    }
    eh_bloco_subida(mapa, x, y+1);
}

bool eh_bloco_descida(char mapa[DIMENSAO_MATRIZ][DIMENSAO_MATRIZ], int x, int y)
{
    char caracterAtual = mapa[y][x];
    //caso base, caracter atual == 'D'
    if(caracterAtual == 'D')
    {
        return true;
    }
    //caso base em que dá falso
    if(caracterAtual == 'Z' || caracterAtual == 'E' || caracterAtual == 'P' || caracterAtual == 'F' || caracterAtual == ' ')
    {
        return false;
    }
    eh_bloco_descida(mapa, x, y-1);
}

bool tecla_subir_segurada()
{
    return IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
}

bool tecla_descer_segurada()
{
    return IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);
}

bool tecla_andar_direita_segurada()
{
    return IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);
}

bool tecla_andar_esquerda_segurada()
{
    return IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
}

int num_fases()
{
    DIR *dir;
    struct dirent *entrada;
    int contador = 0;

    dir = opendir("mapas/");

    // Verificação se o diretório foi aberto
    if (dir == NULL) 
    {
        printf("Não foi possível abrir o diretório");
        return 0;
    }

    // Lê cada entrada (arquivo ou pasta) dentro do diretório
    while ((entrada = readdir(dir)) != NULL) 
    {
        contador++;
    }

    closedir(dir);
    return contador - 2;
}

void le_mapa_txt(int faseAtual, char mapa[][DIMENSAO_MATRIZ])
{
    FILE* arquivo;
    int i = 0, j = 0;
    char caracter = 0;
    char caminhoFase[20];

    //formata a string, concatenando fases/ com o nome da fase, para pegar o caminho do .txt automaticamente
    snprintf(caminhoFase, 20, "mapas/mapa%d.txt", faseAtual);

    arquivo = fopen(caminhoFase, "r");

    if (arquivo == NULL)
    {
        printf("Erro ao abrir arquivo\n");
        return;
    }

    while((caracter = fgetc(arquivo)) != EOF)
    {
        //ignora quebra de linha
        if (caracter == '\n') 
        {
            i++;
            j = 0;
            continue; 
        }
        if (i < DIMENSAO_MATRIZ && j < DIMENSAO_MATRIZ) 
        {
            mapa[i][j] = caracter;
            j++; // Avança para a próxima coluna
        } 
    }
    fclose(arquivo);
}