#ifndef CUB3D_H
#define CUB3D_H

#include <SDL3/SDL.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

// Configurações Globais
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define MAP_WIDTH 24
#define MAP_HEIGHT 24

// Struct do Jogador: Guarda posição e para onde ele olha
typedef struct s_player
{
    double posX, posY;     // Posição no mapa (ex: 12.5, 5.0)
    double dirX, dirY;     // Vetor de direção (para onde olha)
    double planeX, planeY; // Vetor do plano da câmera (gera o FOV/perspectiva)
} t_player;

typedef struct s_ray
{
    double dirX, dirY;
    double deltaDistX, deltaDistY;
    double sideDistX, sideDistY;
    double perpWallDist;
    int mapX, mapY;
    int stepX, stepY;
    int side;
} t_ray;

// Struct Principal do Jogo: O "container" de tudo
typedef struct s_game
{
    SDL_Window *win;
    SDL_Renderer *ren;
    SDL_Texture *tex;
    uint32_t pixels[SCREEN_WIDTH * SCREEN_HEIGHT]; // Nosso buffer de pixels
    t_player player;
    double cosRot;
    double sinRot;
    bool running;
} t_game;

// Protótipos: Avisamos que estas funções existem e serão criadas nos arquivos .c
void render_walls(t_game *game);
void handle_input(t_game *game);
extern int worldMap[MAP_WIDTH][MAP_HEIGHT]; // O mapa será definido em map.c

#endif