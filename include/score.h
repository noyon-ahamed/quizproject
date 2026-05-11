/*
 * score.h  —  High-score / file-handling prototypes
 */
#ifndef SCORE_H
#define SCORE_H

#include "types.h"

char *getRank(int percentage);
void  displayResult(char *name, int score, int correct, int total);
void  saveHighScore(HighScore *hs);
void  loadHighScores(HighScore scores[], int *count);

#endif /* SCORE_H */
