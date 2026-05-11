/*
 * quiz.h  —  Core quiz-engine function prototypes
 */
#ifndef QUIZ_H
#define QUIZ_H

#include "types.h"

/* Question bank (defined in quiz.c, shared read-only) */
extern Question questionBank[MAX_QUESTIONS];
extern int      totalQuestions;

void runQuiz(int category, char *playerName);
int  selectQuestions(int category, int indices[]);

#endif /* QUIZ_H */
