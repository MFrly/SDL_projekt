#ifndef FONT_H
#define FONT_H

#include <SDL2/SDL.h>

void drawText(SDL_Renderer* renderer, const char* text, int x, int y, int scale, SDL_Color color);

#endif