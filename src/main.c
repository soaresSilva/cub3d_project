#include "../include/cub3d.h"

/*
 * PONTO DE ENTRADA E LOOP PRINCIPAL
 * Este arquivo coordena a inicialização, o loop de eventos e a limpeza final.
 */
int main(int argc, char *argv[])
{
    t_game game;

    // 1. INICIALIZAÇÃO DA SDL3
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Erro ao inicializar SDL: %s", SDL_GetError());
        return 1;
    }

    // 2. CRIAÇÃO DA JANELA E RENDERIZADOR
    game.win = SDL_CreateWindow("cub3d - Motor 3D Profissional", SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    if (!game.win)
    {
        SDL_Log("Erro ao criar janela: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    game.ren = SDL_CreateRenderer(game.win, NULL);

    // 3. CRIAÇÃO DA TEXTURA (BUFFER DE PIXELS)
    // Usamos o modo STREAMING para poder atualizar os pixels a cada frame
    game.tex = SDL_CreateTexture(game.ren, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, SCREEN_WIDTH, SCREEN_HEIGHT);

    // 4. ESTADO INICIAL DO JOGADOR
    game.player.posX = 12.0;
    game.player.posY = 5.0;
    game.player.dirX = -1.0;
    game.player.dirY = 0.0;
    game.player.planeX = 0.0;
    game.player.planeY = 0.66; // FOV de 66 graus
    game.running = true;
    double rotSpeed = 0.03;
    game.cosRot = cos(rotSpeed);
    game.sinRot = sin(rotSpeed);

    // 5. LOOP PRINCIPAL DO JOGO (GAME LOOP)
    SDL_Event e;
    while (game.running)
    {
        // Processar eventos (como fechar a janela)
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_EVENT_QUIT)
                game.running = false;
        }

        // Atualizar lógica (Movimento)
        handle_input(&game);

        // Renderizar o mundo no buffer de pixels
        render_walls(&game);

        // Atualizar a textura com os novos pixels e desenhar na tela
        SDL_UpdateTexture(game.tex, NULL, game.pixels, SCREEN_WIDTH * sizeof(uint32_t));
        SDL_RenderClear(game.ren);
        SDL_RenderTexture(game.ren, game.tex, NULL, NULL);
        SDL_RenderPresent(game.ren);
    }

    // 6. LIMPEZA (BOAS PRÁTICAS)
    SDL_DestroyTexture(game.tex);
    SDL_DestroyRenderer(game.ren);
    SDL_DestroyWindow(game.win);
    SDL_Quit();

    return 0;
}