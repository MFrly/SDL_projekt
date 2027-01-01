#ifndef HIGHSCORE_H
#define HIGHSCORE_H

#define MAX_HIGHSCORES 5
#define HIGHSCORE_FILE "highscores.txt"

typedef struct {
    int scores[MAX_HIGHSCORES];
    int count;
} HighScores;

void loadHighScores(HighScores* hs);
void addHighScore(HighScores* hs, int newScore);
void saveHighScores(const HighScores* hs);

#endif