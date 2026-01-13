#include "../include/cub3d.h"

/*
 * MOTOR DE RENDERIZAÇÃO (RAYCASTING)
 * Este arquivo contém o algoritmo DDA que transforma o mapa 2D em visão 3D.
 */

uint32_t get_wall_color(int map_value, int side)
{
    uint32_t color;
    switch (map_value)
    {
    case 1:
        color = 0xFF0000; // Vermelho
        break;
    case 2:
        color = 0x00FF00; // Verde
        break;
    case 3:
        color = 0x0000FF; // Azul
        break;
    case 4:
        color = 0xFFFF00; // Amarelo
        break;
    case 5:
        color = 0xFF00FF; // Magenta
        break;
    default:
        color = 0xFFFFFF; // Branco
        break;
    }

    // Efeito de sombra para paredes laterais
    if (side == 1)
        color = (color >> 1) & 0x7F7F7F;

    return color;
}

void render_walls(t_game *game)
{
    t_ray ray;
    // 1. DESENHAR TETO E CHÃO
    // Preenchemos a metade superior com cinza escuro e a inferior com cinza claro
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++)
    {

        game->pixels[i] = (i < (SCREEN_WIDTH * SCREEN_HEIGHT) / 2) ? 0x000022 : 0x111111;
    }

    // 2. LOOP DE RAYCASTING (Uma iteração para cada coluna vertical da tela)
    for (int x = 0; x < SCREEN_WIDTH; x++)
    {
        // cameraX vai de -1 (esquerda) a 1 (direita)
        double cameraX = 2 * x / (double)SCREEN_WIDTH - 1;
        ray.dirX = game->player.dirX + game->player.planeX * cameraX;
        ray.dirY = game->player.dirY + game->player.planeY * cameraX;

        // Posição atual no mapa (inteiros)
        ray.mapX = (int)game->player.posX;
        ray.mapY = (int)game->player.posY;

        // Distância que o raio percorre de uma linha da grade para a próxima
        ray.deltaDistX = (ray.dirX == 0) ? 1e30 : fabs(1 / ray.dirX);
        ray.deltaDistY = (ray.dirY == 0) ? 1e30 : fabs(1 / ray.dirY);

        int hit = 0; // 1 se atingiu uma parede

        // CALCULAR STEP E SIDEDIST INICIAL
        if (ray.dirX < 0)
        {
            ray.stepX = -1;
            ray.sideDistX = (game->player.posX - ray.mapX) * ray.deltaDistX;
        }
        else
        {
            ray.stepX = 1;
            ray.sideDistX = (ray.mapX + 1.0 - game->player.posX) * ray.deltaDistX;
        }
        if (ray.dirY < 0)
        {
            ray.stepY = -1;
            ray.sideDistY = (game->player.posY - ray.mapY) * ray.deltaDistY;
        }
        else
        {
            ray.stepY = 1;
            ray.sideDistY = (ray.mapY + 1.0 - game->player.posY) * ray.deltaDistY;
        }

        // ALGORITMO DDA (Digital Differential Analyzer)
        // O raio "pula" de quadrado em quadrado no mapa até bater em algo
        while (hit == 0)
        {
            if (ray.sideDistX < ray.sideDistY)
            {
                ray.sideDistX += ray.deltaDistX;
                ray.mapX += ray.stepX;
                ray.side = 0;
            }
            else
            {
                ray.sideDistY += ray.deltaDistY;
                ray.mapY += ray.stepY;
                ray.side = 1;
            }
            if (worldMap[ray.mapX][ray.mapY] > 0)
                hit = 1;
        }

        // CALCULAR DISTÂNCIA PERPENDICULAR (Evita o efeito olho de peixe)
        double perpWallDist;
        if (ray.side == 0)
            perpWallDist = (ray.sideDistX - ray.deltaDistX);
        else
            perpWallDist = (ray.sideDistY - ray.deltaDistY);

        // CALCULAR ALTURA DA LINHA NA TELA
        int lineHeight = (int)(SCREEN_HEIGHT / perpWallDist);

        // Onde começar e terminar de desenhar a linha vertical
        int drawStart = -lineHeight / 2 + SCREEN_HEIGHT / 2;
        if (drawStart < 0)
            drawStart = 0;
        int drawEnd = lineHeight / 2 + SCREEN_HEIGHT / 2;
        if (drawEnd >= SCREEN_HEIGHT)
            drawEnd = SCREEN_HEIGHT - 1;

        // DEFINIR COR BASEADA NO TIPO DE BLOCO NO MAPA
        uint32_t color = get_wall_color(worldMap[ray.mapX][ray.mapY], ray.side);

        // EFEITO DE DISTÂNCIA: Paredes mais distantes ficam mais escuras
        // int brightness = 255 - (int)(perpWallDist * 15);
        // if (brightness < 0)
        //     brightness = 0;
        // color = brightness << 16 | brightness << 8 | brightness;

        // DESENHAR A COLUNA NO BUFFER DE PIXELS
        for (int y = drawStart; y < drawEnd; y++)
        {
            game->pixels[y * SCREEN_WIDTH + x] = color;
        }
    }
}
