/*
 * score.c  —  High-score management & result display
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/types.h"
#include "../include/score.h"
#include "../include/utils.h"

/* ── Rank label based on percentage ── */
char *getRank(int percentage) {
    if (percentage >= 90) return "LEGEND";
    if (percentage >= 75) return "GOLD MEDALIST";
    if (percentage >= 60) return "SILVER MEDALIST";
    if (percentage >= 40) return "BRONZE MEDALIST";
    return "KEEP PRACTICING";
}

/* ── Load top scores from binary file ── */
void loadHighScores(HighScore scores[], int *count) {
    FILE *fp;
    *count = 0;
    fp = fopen(HIGHSCORE_FILE, "rb");
    if (!fp) return;
    fread(count,  sizeof(int),       1,       fp);
    if (*count > MAX_HIGHSCORES) *count = MAX_HIGHSCORES;
    fread(scores, sizeof(HighScore), *count,  fp);
    fclose(fp);
}

/* ── Save / merge new score and persist ── */
void saveHighScore(HighScore *hs) {
    HighScore scores[MAX_HIGHSCORES];
    HighScore tmp;
    FILE *fp;
    int count = 0;
    int i, j, minIdx;

    loadHighScores(scores, &count);

    if (count < MAX_HIGHSCORES) {
        scores[count++] = *hs;
    } else {
        minIdx = 0;
        for (i = 1; i < count; i++)
            if (scores[i].score < scores[minIdx].score) minIdx = i;
        if (hs->score > scores[minIdx].score)
            scores[minIdx] = *hs;
    }

    /* Descending sort by score */
    for (i = 0; i < count - 1; i++)
        for (j = 0; j < count - i - 1; j++)
            if (scores[j].score < scores[j + 1].score) {
                tmp          = scores[j];
                scores[j]    = scores[j + 1];
                scores[j+1]  = tmp;
            }

    fp = fopen(HIGHSCORE_FILE, "wb");
    if (fp) {
        fwrite(&count,  sizeof(int),       1,     fp);
        fwrite(scores,  sizeof(HighScore),  count, fp);
        fclose(fp);
    }
}

/* ── End-of-game result screen ── */
void displayResult(char *name, int score, int correct, int total) {
    HighScore hs;
    int percentage = (total > 0) ? (correct * 100 / total) : 0;
    char *rank     = getRank(percentage);

    clearScreen();
    printf("\n");

    setColor(COLOR_MAGENTA);
    printBorder('*', 52);
    printf("                  GAME OVER!                      \n");
    printBorder('*', 52);
    resetColor();

    printf("\n");
    setColor(COLOR_CYAN);    printf("   Player       : ");
    setColor(COLOR_WHITE);   printf("%s\n",        name);
    setColor(COLOR_CYAN);    printf("   Questions    : ");
    setColor(COLOR_WHITE);   printf("%d\n",        total);
    setColor(COLOR_GREEN);   printf("   Correct      : ");
    setColor(COLOR_WHITE);   printf("%d\n",        correct);
    setColor(COLOR_RED);     printf("   Wrong        : ");
    setColor(COLOR_WHITE);   printf("%d\n",        total - correct);
    setColor(COLOR_YELLOW);  printf("   Score        : ");
    setColor(COLOR_WHITE);   printf("%d points\n", score);
    setColor(COLOR_YELLOW);  printf("   Percentage   : ");
    setColor(COLOR_WHITE);   printf("%d%%\n",      percentage);

    printf("\n");
    setColor(COLOR_MAGENTA);
    printBorder('-', 52);

    if (percentage >= 75) {
        setColor(COLOR_YELLOW);
        printf("   Rank : *** %s ***\n", rank);
    } else if (percentage >= 40) {
        setColor(COLOR_WHITE);
        printf("   Rank : %s\n", rank);
    } else {
        setColor(COLOR_RED);
        printf("   Rank : %s\n", rank);
    }

    printBorder('-', 52);
    resetColor();

    /* Persist score */
    strncpy(hs.name,  name,  49);  hs.name[49] = '\0';
    strncpy(hs.rank,  rank,  19);  hs.rank[19] = '\0';
    hs.score   = score;
    hs.correct = correct;
    hs.total   = total;
    saveHighScore(&hs);

    setColor(COLOR_GREEN);
    printf("\n   Score saved to leaderboard!\n");
    resetColor();
    printf("\n   Press ENTER to return to Main Menu...\n");
    flushInput();
}
