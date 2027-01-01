#ifndef GAME_H
#define GAME_H

#include <SDL2/SDL.h>
#include <stdbool.h>
#include "highscore.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

#define MAX_BULLETS 64
#define ENEMY_ROWS 4
#define ENEMY_COLS 8
#define BUNKER_COUNT 4
#define BUNKER_ROWS 4
#define BUNKER_COLS 6

typedef enum {
    STATE_MENU,
    STATE_PLAYING,
    STATE_GAMEOVER,
    STATE_WIN
} GameState;

typedef enum {
    DIFF_EASY = 0,
    DIFF_MEDIUM = 1,
    DIFF_HARD = 2
} Difficulty;

typedef struct {
    SDL_Rect rect;
    bool active;
    bool fromPlayer;
} Bullet;

typedef struct {
    SDL_Rect rect;
    bool alive;
    int hp;
    int maxHp;
    int points;
} Enemy;

typedef struct {
    SDL_Rect rect;
    int hp; 
} BunkerBlock;

typedef struct {
    BunkerBlock blocks[BUNKER_ROWS][BUNKER_COLS];
} Bunker;

typedef struct {
    GameState state;
    Difficulty difficulty;
    HighScores highScores;

    SDL_Rect player;
    int playerSpeed;
    int lives;
    int score;

    Uint32 lastShotTime;
    Uint32 shootCooldownMs;

    Bullet bullets[MAX_BULLETS];

    Enemy enemies[ENEMY_ROWS][ENEMY_COLS];
    int enemyDir;
    int enemySpeed;
    Uint32 lastEnemyMove;
    Uint32 enemyMoveInterval;
    Uint32 lastEnemyShot;
    Uint32 enemyShotInterval;

    Bunker bunkers[BUNKER_COUNT];
    bool scoreSaved;
} Game;

void gameInit(Game* g);
void gameStartRound(Game* g);
void gameHandleEvent(Game* g, const SDL_Event* e);
void gameUpdate(Game* g, const Uint8* keystate);
void gameRender(const Game* g, SDL_Renderer* renderer);

#endif