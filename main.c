#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

#define ENEMY_ROWS 4
#define ENEMY_COLS 8
#define ENEMY_WIDTH 44
#define ENEMY_HEIGHT 32
#define ENEMY_PADDING 15


const char* enemySprite[8] = {
    "00100000100",
    "00010001000",
    "00111111100",
    "01101110110",
    "11111111111",
    "10111111101",
    "10100000101",
    "00011011000"
};


const char* playerSprite[7] = {
    "00000100000",
    "00001110000",
    "00001110000",
    "01111111110",
    "11111111111",
    "11111111111",
    "11111111111"
};


void drawSprite(SDL_Renderer* renderer, const char* sprite[], int rows, int cols, int x, int y, int pixelSize) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (sprite[r][c] == '1') {
                SDL_Rect pixel = { x + c * pixelSize, y + r * pixelSize, pixelSize, pixelSize };
                SDL_RenderFillRect(renderer, &pixel);
            }
        }
    }
}

typedef struct {
    SDL_Rect rect;
    bool active;
} Bullet;

typedef struct {
    SDL_Rect rect;
    bool alive;
    int points; 
} Enemy;

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL chyba: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("Space Invaders | Skore: 0",
                                          SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED,
                                          SCREEN_WIDTH, SCREEN_HEIGHT,
                                          SDL_WINDOW_SHOWN);
    if (!window) {
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Rect player = { SCREEN_WIDTH / 2 - 22, SCREEN_HEIGHT - 55, 44, 28 };
    int playerSpeed = 6;
    int score = 0;
    char titleBuffer[64];

    Bullet bullet = { {0, 0, 4, 14}, false };
    int bulletSpeed = 10;

    Enemy enemies[ENEMY_ROWS][ENEMY_COLS];
    for (int r = 0; r < ENEMY_ROWS; r++) {
        for (int c = 0; c < ENEMY_COLS; c++) {
            enemies[r][c].rect.x = 100 + c * (ENEMY_WIDTH + ENEMY_PADDING);
            enemies[r][c].rect.y = 50 + r * (ENEMY_HEIGHT + ENEMY_PADDING);
            enemies[r][c].rect.w = ENEMY_WIDTH;
            enemies[r][c].rect.h = ENEMY_HEIGHT;
            enemies[r][c].alive = true;
            enemies[r][c].points = (ENEMY_ROWS - r) * 10;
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

                            
                            score += enemies[r][c].points;
                            sprintf(titleBuffer, "Space Invaders | Skore: %d", score);
                            SDL_SetWindowTitle(window, titleBuffer);
                            printf("Zasah! +%d bodu | Celkove skore: %d\n", enemies[r][c].points, score);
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

        
        SDL_SetRenderDrawColor(renderer, 10, 10, 20, 255); 
        SDL_RenderClear(renderer);

        
        SDL_SetRenderDrawColor(renderer, 0, 255, 100, 255);
        drawSprite(renderer, playerSprite, 7, 11, player.x, player.y, 4);

        
        if (bullet.active) {
            SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
            SDL_RenderFillRect(renderer, &bullet.rect);
        }

        
        for (int r = 0; r < ENEMY_ROWS; r++) {
            if (r == 0) SDL_SetRenderDrawColor(renderer, 255, 80, 80, 255);       
            else if (r == 1) SDL_SetRenderDrawColor(renderer, 255, 165, 0, 255); 
            else if (r == 2) SDL_SetRenderDrawColor(renderer, 200, 100, 255, 255); 
            else SDL_SetRenderDrawColor(renderer, 80, 200, 255, 255);            

            for (int c = 0; c < ENEMY_COLS; c++) {
                if (enemies[r][c].alive) {
                    drawSprite(renderer, enemySprite, 8, 11, enemies[r][c].rect.x, enemies[r][c].rect.y, 4);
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