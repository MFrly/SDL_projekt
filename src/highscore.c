#include "highscore.h"
#include <stdio.h>
#include <stdlib.h>

static int compareDesc(const void* a, const void* b) {
    return (*(const int*)b) - (*(const int*)a);
}

void loadHighScores(HighScores* hs) {
    hs->count = 0;
    for (int i = 0; i < MAX_HIGHSCORES; i++) hs->scores[i] = 0;

    FILE* f = fopen(HIGHSCORE_FILE, "r");
    if (!f) return;

    while (hs->count < MAX_HIGHSCORES && fscanf(f, "%d", &hs->scores[hs->count]) == 1) {
        hs->count++;
    }
    fclose(f);
    qsort(hs->scores, (size_t)hs->count, sizeof(int), compareDesc);
}

void addHighScore(HighScores* hs, int newScore) {
    if (newScore <= 0) return;
    if (hs->count < MAX_HIGHSCORES) {
        hs->scores[hs->count++] = newScore;
    } else if (newScore > hs->scores[MAX_HIGHSCORES - 1]) {
        hs->scores[MAX_HIGHSCORES - 1] = newScore;
    }
    qsort(hs->scores, (size_t)hs->count, sizeof(int), compareDesc);
    saveHighScores(hs);
}

void saveHighScores(const HighScores* hs) {
    FILE* f = fopen(HIGHSCORE_FILE, "w");
    if (!f) return;
    for (int i = 0; i < hs->count; i++) {
        fprintf(f, "%d\n", hs->scores[i]);
    }
    fclose(f);
}