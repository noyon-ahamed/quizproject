/*
 * types.h  —  Shared types, constants, Windows color codes
 */
#ifndef TYPES_H
#define TYPES_H

#include <windows.h>

/* ── Platform ── */
#define CLEAR    "cls"
#define SLEEP(s) Sleep((s) * 1000)

/* ── Windows Console Color Codes ── */
#define COLOR_NORMAL   7   /* Gray (default)  */
#define COLOR_WHITE    15  /* Bright White     */
#define COLOR_RED      12  /* Bright Red       */
#define COLOR_GREEN    10  /* Bright Green     */
#define COLOR_YELLOW   14  /* Bright Yellow    */
#define COLOR_BLUE      9  /* Bright Blue      */
#define COLOR_CYAN     11  /* Bright Cyan      */
#define COLOR_MAGENTA  13  /* Bright Magenta   */

/* ── Game Constants ── */
#define MAX_QUESTIONS       30
#define MAX_HIGHSCORES       5
#define QUESTIONS_PER_GAME  10
#define MAX_LIVES            3
#define HIGHSCORE_FILE      "data/highscores.dat"

/* ── Structs ── */
typedef struct {
    char text[256];
    char options[4][80];
    char correct;       /* 'A', 'B', 'C', or 'D'          */
    int  category;      /* 0=C Prog, 1=General, 2=Science  */
    int  difficulty;    /* 1=Easy,   2=Medium,  3=Hard     */
} Question;

typedef struct {
    char name[50];
    int  score;
    int  correct;
    int  total;
    char rank[20];
} HighScore;

#endif /* TYPES_H */
