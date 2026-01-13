#include "../include/cub3d.h"

/*
 * LÓGICA DE MOVIMENTAÇÃO DO JOGADOR
 * Aqui processamos as teclas e atualizamos a posição e rotação.
 */
void handle_input(t_game *game)
{
    const bool *keys = SDL_GetKeyboardState(NULL);
    double moveSpeed = 0.05; // Velocidade de caminhada //

    // MOVER PARA FRENTE (W)
    if (keys[SDL_SCANCODE_W])
    {
        if (worldMap[(int)(game->player.posX + game->player.dirX * moveSpeed)][(int)game->player.posY] == 0)
            game->player.posX += game->player.dirX * moveSpeed;
        if (worldMap[(int)game->player.posX][(int)(game->player.posY + game->player.dirY * moveSpeed)] == 0)
            game->player.posY += game->player.dirY * moveSpeed;
    }

    // MOVER PARA TRÁS (S)
    if (keys[SDL_SCANCODE_S])
    {
        if (worldMap[(int)(game->player.posX - game->player.dirX * moveSpeed)][(int)game->player.posY] == 0)
            game->player.posX -= game->player.dirX * moveSpeed;
        if (worldMap[(int)game->player.posX][(int)(game->player.posY - game->player.dirY * moveSpeed)] == 0)
            game->player.posY -= game->player.dirY * moveSpeed;
    }

    // GIRAR PARA A DIREITA (D)
    if (keys[SDL_SCANCODE_D])
    {
        // Usamos uma matriz de rotação 2D para girar os vetores de direção e plano
        double oldDirX = game->player.dirX;
        game->player.dirX = game->player.dirX * game->cosRot - game->player.dirY * (-game->sinRot);
        game->player.dirY = oldDirX * (-game->sinRot) + game->player.dirY * game->cosRot;

        double oldPlaneX = game->player.planeX;
        game->player.planeX = game->player.planeX * game->cosRot - game->player.planeY * (-game->sinRot);
        game->player.planeY = oldPlaneX * (-game->sinRot) + game->player.planeY * game->cosRot;
    }

    // GIRAR PARA A ESQUERDA (A)
    if (keys[SDL_SCANCODE_A])
    {
        double oldDirX = game->player.dirX;
        game->player.dirX = game->player.dirX * game->cosRot - game->player.dirY * game->sinRot;
        game->player.dirY = oldDirX * game->sinRot + game->player.dirY * game->cosRot;

        double oldPlaneX = game->player.planeX;
        game->player.planeX = game->player.planeX * game->cosRot - game->player.planeY * game->sinRot;
        game->player.planeY = oldPlaneX * game->sinRot + game->player.planeY * game->cosRot;
    }
}
