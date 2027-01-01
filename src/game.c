#include "game.h"
#include "font.h"
#include <stdio.h>
#include <stdlib.h>

static const char* PLAYER_SPRITE[7] = {
    "00000100000",
    "00001110000",
    "00001110000",
    "01111111110",
    "11111111111",
    "11111111111",
    "11111111111"
};

static const char* ENEMY_SPRITE[8] = {
    "00100000100",
    "00010001000",
    "00111111100",
    "01101110110",
    "11111111111",
    "10111111101",
    "10100000101",
    "00011011000"
};

static void drawSprite(SDL_Renderer* r, const char* sprite[], int rows, int cols, int x, int y, int px) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (sprite[i][j] == '1') {
                SDL_Rect rect = { x + j * px, y + i * px, px, px };
                SDL_RenderFillRect(r, &rect);
            }
        }
    }
}

static void spawnBullet(Game* g, int x, int y, bool fromPlayer) {
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!g->bullets[i].active) {
            g->bullets[i].active = true;
            g->bullets[i].fromPlayer = fromPlayer;
            g->bullets[i].rect.x = x;
            g->bullets[i].rect.y = y;
            g->bullets[i].rect.w = 4;
            g->bullets[i].rect.h = fromPlayer ? 14 : 12;
            return;
        }
    }
}

void gameInit(Game* g) {
    g->state = STATE_MENU;
    g->difficulty = DIFF_MEDIUM;
    loadHighScores(&g->highScores);
    g->score = 0;
    g->lives = 3;
    g->scoreSaved = false;
}

void gameStartRound(Game* g) {
    g->state = STATE_PLAYING;
    g->score = 0;
    g->lives = (g->difficulty == DIFF_EASY) ? 4 : (g->difficulty == DIFF_MEDIUM ? 3 : 2);
    g->scoreSaved = false;

    g->player.w = 44;
    g->player.h = 28;
    g->player.x = SCREEN_WIDTH / 2 - g->player.w / 2;
    g->player.y = SCREEN_HEIGHT - 65;
    g->playerSpeed = 6;

    g->lastShotTime = 0;
    g->shootCooldownMs = 350;

    for (int i = 0; i < MAX_BULLETS; i++) g->bullets[i].active = false;

    int baseHp = (g->difficulty == DIFF_HARD) ? 2 : 1;
    for (int r = 0; r < ENEMY_ROWS; r++) {
        for (int c = 0; c < ENEMY_COLS; c++) {
            Enemy* e = &g->enemies[r][c];
            e->rect.x = 120 + c * 68;
            e->rect.y = 75 + r * 48;
            e->rect.w = 44;
            e->rect.h = 32;
            e->alive = true;
            e->maxHp = (r == 0) ? baseHp + 1 : baseHp;
            e->hp = e->maxHp;
            e->points = (ENEMY_ROWS - r) * 10 * (g->difficulty + 1);
        }
    }

    g->enemyDir = 1;
    g->enemySpeed = 10 + (int)g->difficulty * 4;
    g->enemyMoveInterval = (Uint32)(500 - (int)g->difficulty * 120);
    g->enemyShotInterval = (Uint32)(1100 - (int)g->difficulty * 250);
    g->lastEnemyMove = SDL_GetTicks();
    g->lastEnemyShot = SDL_GetTicks();


    int spacing = SCREEN_WIDTH / (BUNKER_COUNT + 1);
    for (int b = 0; b < BUNKER_COUNT; b++) {
        int startX = spacing * (b + 1) - (BUNKER_COLS * 12) / 2;
        int startY = SCREEN_HEIGHT - 145;
        for (int r = 0; r < BUNKER_ROWS; r++) {
            for (int c = 0; c < BUNKER_COLS; c++) {
                BunkerBlock* blk = &g->bunkers[b].blocks[r][c];
                blk->rect.x = startX + c * 12;
                blk->rect.y = startY + r * 10;
                blk->rect.w = 12;
                blk->rect.h = 10;
            
                if (r == BUNKER_ROWS - 1 && (c == 2 || c == 3)) blk->hp = 0;
                else blk->hp = 3;
            }
        }
    }
}

void gameHandleEvent(Game* g, const SDL_Event* e) {
    if (e->type != SDL_KEYDOWN) return;
    SDL_Keycode key = e->key.keysym.sym;

    if (g->state == STATE_MENU) {
        if (key == SDLK_UP || key == SDLK_w) {
            g->difficulty = (Difficulty)((g->difficulty + 2) % 3);
        } else if (key == SDLK_DOWN || key == SDLK_s) {
            g->difficulty = (Difficulty)((g->difficulty + 1) % 3);
        } else if (key == SDLK_RETURN || key == SDLK_SPACE) {
            gameStartRound(g);
        }
    } else if (g->state == STATE_PLAYING) {
        if (key == SDLK_SPACE) {
            Uint32 now = SDL_GetTicks();
            if (now - g->lastShotTime >= g->shootCooldownMs) {
                spawnBullet(g, g->player.x + g->player.w / 2 - 2, g->player.y - 10, true);
                g->lastShotTime = now;
            }
        }
    } else if (g->state == STATE_GAMEOVER || g->state == STATE_WIN) {
        if (key == SDLK_RETURN) {
            g->state = STATE_MENU;
        } else if (key == SDLK_r) {
            gameStartRound(g);
        }
    }
}

void gameUpdate(Game* g, const Uint8* keystate) {
    if (g->state != STATE_PLAYING) return;

    
    if (keystate[SDL_SCANCODE_LEFT] || keystate[SDL_SCANCODE_A]) {
        g->player.x -= g->playerSpeed;
        if (g->player.x < 10) g->player.x = 10;
    }
    if (keystate[SDL_SCANCODE_RIGHT] || keystate[SDL_SCANCODE_D]) {
        g->player.x += g->playerSpeed;
        if (g->player.x + g->player.w > SCREEN_WIDTH - 10) {
            g->player.x = SCREEN_WIDTH - 10 - g->player.w;
        }
    }

    Uint32 now = SDL_GetTicks();


    if (now - g->lastEnemyMove >= g->enemyMoveInterval) {
        g->lastEnemyMove = now;
        bool hitEdge = false;
        for (int r = 0; r < ENEMY_ROWS; r++) {
            for (int c = 0; c < ENEMY_COLS; c++) {
                Enemy* e = &g->enemies[r][c];
                if (!e->alive) continue;
                e->rect.x += g->enemyDir * g->enemySpeed;
                if (e->rect.x <= 15 || e->rect.x + e->rect.w >= SCREEN_WIDTH - 15) {
                    hitEdge = true;
                }
            }
        }
        if (hitEdge) {
            g->enemyDir *= -1;
            for (int r = 0; r < ENEMY_ROWS; r++) {
                for (int c = 0; c < ENEMY_COLS; c++) {
                    if (!g->enemies[r][c].alive) continue;
                    g->enemies[r][c].rect.y += 18;
                    if (g->enemies[r][c].rect.y + g->enemies[r][c].rect.h >= g->player.y) {
                        g->state = STATE_GAMEOVER;
                    }
                }
            }
        }
    }


    if (now - g->lastEnemyShot >= g->enemyShotInterval) {
        g->lastEnemyShot = now;
        int aliveCount = 0;
        for (int r = 0; r < ENEMY_ROWS; r++)
            for (int c = 0; c < ENEMY_COLS; c++)
                if (g->enemies[r][c].alive) aliveCount++;

        if (aliveCount > 0) {
            int pick = rand() % aliveCount;
            int idx = 0;
            for (int r = 0; r < ENEMY_ROWS; r++) {
                for (int c = 0; c < ENEMY_COLS; c++) {
                    if (g->enemies[r][c].alive) {
                        if (idx == pick) {
                            spawnBullet(g, g->enemies[r][c].rect.x + 20, g->enemies[r][c].rect.y + 32, false);
                        }
                        idx++;
                    }
                }
            }
        }
    }


    for (int i = 0; i < MAX_BULLETS; i++) {
        Bullet* b = &g->bullets[i];
        if (!b->active) continue;

        b->rect.y += b->fromPlayer ? -9 : 5;
        if (b->rect.y < 0 || b->rect.y > SCREEN_HEIGHT) {
            b->active = false;
            continue;
        }

        for (int k = 0; k < BUNKER_COUNT && b->active; k++) {
            for (int r = 0; r < BUNKER_ROWS && b->active; r++) {
                for (int c = 0; c < BUNKER_COLS && b->active; c++) {
                    BunkerBlock* blk = &g->bunkers[k].blocks[r][c];
                    if (blk->hp > 0 && SDL_HasIntersection(&b->rect, &blk->rect)) {
                        blk->hp--;
                        b->active = false;
                    }
                }
            }
        }
        if (!b->active) continue;

        if (b->fromPlayer) {
            for (int r = 0; r < ENEMY_ROWS && b->active; r++) {
                for (int c = 0; c < ENEMY_COLS && b->active; c++) {
                    Enemy* e = &g->enemies[r][c];
                    if (e->alive && SDL_HasIntersection(&b->rect, &e->rect)) {
                        e->hp--;
                        b->active = false;
                        if (e->hp <= 0) {
                            e->alive = false;
                            g->score += e->points;
                        }
                    }
                }
            }
        } else {
            if (SDL_HasIntersection(&b->rect, &g->player)) {
                b->active = false;
                g->lives--;
                if (g->lives <= 0) {
                    g->state = STATE_GAMEOVER;
                }
            }
        }
    }


    int remaining = 0;
    for (int r = 0; r < ENEMY_ROWS; r++)
        for (int c = 0; c < ENEMY_COLS; c++)
            if (g->enemies[r][c].alive) remaining++;

    if (remaining == 0) {
        g->state = STATE_WIN;
    }

    if ((g->state == STATE_GAMEOVER || g->state == STATE_WIN) && !g->scoreSaved) {
        addHighScore(&g->highScores, g->score);
        g->scoreSaved = true;
    }
}

void gameRender(const Game* g, SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 10, 12, 22, 255);
    SDL_RenderClear(renderer);

    SDL_Color white = {240, 240, 240, 255};
    SDL_Color green = {0, 255, 110, 255};
    SDL_Color yellow = {255, 220, 40, 255};
    SDL_Color red = {255, 80, 80, 255};

    if (g->state == STATE_MENU) {
        drawText(renderer, "SPACE INVADERS", 180, 70, 5, green);
        drawText(renderer, "VYBER OBTIZNOST:", 245, 170, 3, white);

        const char* diffNames[3] = {"LEHKA", "STREDNI", "TEZKA"};
        for (int i = 0; i < 3; i++) {
            char line[32];
            sprintf(line, "%s %s", (g->difficulty == i) ? ">" : " ", diffNames[i]);
            drawText(renderer, line, 300, 225 + i * 40, 3, (g->difficulty == i) ? yellow : white);
        }

        drawText(renderer, "ENTER - START", 275, 375, 3, green);

        drawText(renderer, "NEJLEPSI SKORE:", 260, 435, 2, yellow);
        for (int i = 0; i < MAX_HIGHSCORES; i++) {
            char buf[32];
            if (i < g->highScores.count) sprintf(buf, "%d. %d", i + 1, g->highScores.scores[i]);
            else sprintf(buf, "%d. -", i + 1);
            drawText(renderer, buf, 340, 465 + i * 22, 2, white);
        }
        SDL_RenderPresent(renderer);
        return;
    }

    
    char hud[64];
    sprintf(hud, "SKORE: %d", g->score);
    drawText(renderer, hud, 20, 15, 3, white);
    sprintf(hud, "ZIVOTY: %d", g->lives);
    drawText(renderer, hud, SCREEN_WIDTH - 200, 15, 3, green);

    
    SDL_SetRenderDrawColor(renderer, 0, 255, 100, 255);
    drawSprite(renderer, PLAYER_SPRITE, 7, 11, g->player.x, g->player.y, 4);

    
    Uint32 elapsed = SDL_GetTicks() - g->lastShotTime;
    float ready = (elapsed >= g->shootCooldownMs) ? 1.0f : (float)elapsed / (float)g->shootCooldownMs;
    SDL_Rect cdBg = { 20, SCREEN_HEIGHT - 22, 120, 10 };
    SDL_Rect cdFg = { 20, SCREEN_HEIGHT - 22, (int)(120 * ready), 10 };
    SDL_SetRenderDrawColor(renderer, 60, 60, 70, 255);
    SDL_RenderFillRect(renderer, &cdBg);
    SDL_SetRenderDrawColor(renderer, ready >= 1.0f ? 0 : 255, ready >= 1.0f ? 255 : 180, 80, 255);
    SDL_RenderFillRect(renderer, &cdFg);

    
    for (int k = 0; k < BUNKER_COUNT; k++) {
        for (int r = 0; r < BUNKER_ROWS; r++) {
            for (int c = 0; c < BUNKER_COLS; c++) {
                const BunkerBlock* blk = &g->bunkers[k].blocks[r][c];
                if (blk->hp <= 0) continue;
                if (blk->hp == 3) SDL_SetRenderDrawColor(renderer, 50, 220, 120, 255);
                else if (blk->hp == 2) SDL_SetRenderDrawColor(renderer, 220, 200, 50, 255);
                else SDL_SetRenderDrawColor(renderer, 220, 80, 50, 255);
                SDL_RenderFillRect(renderer, &blk->rect);
            }
        }
    }

    
    for (int r = 0; r < ENEMY_ROWS; r++) {
        for (int c = 0; c < ENEMY_COLS; c++) {
            const Enemy* e = &g->enemies[r][c];
            if (!e->alive) continue;
            if (e->hp >= 3) SDL_SetRenderDrawColor(renderer, 255, 60, 120, 255);
            else if (e->hp == 2) SDL_SetRenderDrawColor(renderer, 255, 160, 40, 255);
            else SDL_SetRenderDrawColor(renderer, 80, 200, 255, 255);
            drawSprite(renderer, ENEMY_SPRITE, 8, 11, e->rect.x, e->rect.y, 4);
        }
    }

    
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!g->bullets[i].active) continue;
        if (g->bullets[i].fromPlayer) SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
        else SDL_SetRenderDrawColor(renderer, 255, 70, 70, 255);
        SDL_RenderFillRect(renderer, &g->bullets[i].rect);
    }

    if (g->state == STATE_GAMEOVER || g->state == STATE_WIN) {
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 175);
        SDL_Rect overlay = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
        SDL_RenderFillRect(renderer, &overlay);
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);

        drawText(renderer, g->state == STATE_WIN ? "VYHRAL JSI!" : "GAME OVER", 230, 210, 5,
                 g->state == STATE_WIN ? green : red);
        sprintf(hud, "SKORE: %d", g->score);
        drawText(renderer, hud, 290, 285, 3, yellow);
        drawText(renderer, "R - HRAT ZNOVU", 275, 345, 3, white);
        drawText(renderer, "ENTER - MENU", 290, 390, 3, white);
    }

    SDL_RenderPresent(renderer);
}