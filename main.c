#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

#define ENEMY_ROWS 4
#define ENEMY_COLS 8
#define ENEMY_WIDTH 40
#define ENEMY_HEIGHT 30
#define ENEMY_PADDING 15

typedef struct {
    SDL_Rect rect;
    bool active;
} Bullet;

typedef struct {
    SDL_Rect rect;
    bool alive;
} Enemy;

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL se nepodařilo inicializovat! Chyba: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("Space Invaders",
                                          SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED,
                                          SCREEN_WIDTH, SCREEN_HEIGHT,
                                          SDL_WINDOW_SHOWN);
    if (!window) {
        printf("Okno se nepodařilo vytvořit! Chyba: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        printf("Renderer se nepodařilo vytvořit! Chyba: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    
    SDL_Rect player = { SCREEN_WIDTH / 2 - 25, SCREEN_HEIGHT - 50, 50, 20 };
    int playerSpeed = 6;

    
    Bullet bullet = { {0, 0, 6, 15}, false };
    int bulletSpeed = 10;

    
    Enemy enemies[ENEMY_ROWS][ENEMY_COLS];
    for (int r = 0; r < ENEMY_ROWS; r++) {
        for (int c = 0; c < ENEMY_COLS; c++) {
            enemies[r][c].rect.x = 100 + c * (ENEMY_WIDTH + ENEMY_PADDING);
            enemies[r][c].rect.y = 50 + r * (ENEMY_HEIGHT + ENEMY_PADDING);
            enemies[r][c].rect.w = ENEMY_WIDTH;
            enemies[r][c].rect.h = ENEMY_HEIGHT;
            enemies[r][c].alive = true;
        }
    }
    int enemyDir = 1;      
    int enemySpeed = 2;

    
    bool running = true;
    SDL_Event event;

    while (running) {
        
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_SPACE && !bullet.active) {
                    bullet.rect.x = player.x + player.w / 2 - bullet.rect.w / 2;
                    bullet.rect.y = player.y;
                    bullet.active = true;
                }
            }
        }

        
        const Uint8* keystate = SDL_GetKeyboardState(NULL);
        if (keystate[SDL_SCANCODE_LEFT] || keystate[SDL_SCANCODE_A]) {
            player.x -= playerSpeed;
            if (player.x < 0) player.x = 0;
        }
        if (keystate[SDL_SCANCODE_RIGHT] || keystate[SDL_SCANCODE_D]) {
            player.x += playerSpeed;
            if (player.x + player.w > SCREEN_WIDTH) player.x = SCREEN_WIDTH - player.w;
        }

        
        if (bullet.active) {
            bullet.rect.y -= bulletSpeed;
            if (bullet.rect.y + bullet.rect.h < 0) {
                bullet.active = false;
            } else {
                for (int r = 0; r < ENEMY_ROWS; r++) {
                    for (int c = 0; c < ENEMY_COLS; c++) {
                        if (enemies[r][c].alive && SDL_HasIntersection(&bullet.rect, &enemies[r][c].rect)) {
                            enemies[r][c].alive = false;
                            bullet.active = false;
                        }
                    }
                }
            }
        }

        
        bool hitEdge = false;
        for (int r = 0; r < ENEMY_ROWS; r++) {
            for (int c = 0; c < ENEMY_COLS; c++) {
                if (enemies[r][c].alive) {
                    enemies[r][c].rect.x += enemyDir * enemySpeed;
                    if (enemies[r][c].rect.x <= 0 || enemies[r][c].rect.x + ENEMY_WIDTH >= SCREEN_WIDTH) {
                        hitEdge = true;
                    }
                }
            }
        }
        if (hitEdge) {
            enemyDir *= -1;
            for (int r = 0; r < ENEMY_ROWS; r++) {
                for (int c = 0; c < ENEMY_COLS; c++) {
                    enemies[r][c].rect.y += 20;
                }
            }
        }

        
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Černé pozadí
        SDL_RenderClear(renderer);

        
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderFillRect(renderer, &player);

        
        if (bullet.active) {
            SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
            SDL_RenderFillRect(renderer, &bullet.rect);
        }

        
        SDL_SetRenderDrawColor(renderer, 255, 50, 50, 255);
        for (int r = 0; r < ENEMY_ROWS; r++) {
            for (int c = 0; c < ENEMY_COLS; c++) {
                if (enemies[r][c].alive) {
                    SDL_RenderFillRect(renderer, &enemies[r][c].rect);
                }
            }
        }

        SDL_RenderPresent(renderer);

        
        SDL_Delay(16);
    }

    
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}