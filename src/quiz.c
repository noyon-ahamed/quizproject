/*
 * quiz.c  —  Question bank + core game engine
 */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include "../include/types.h"
#include "../include/quiz.h"
#include "../include/score.h"
#include "../include/utils.h"

/* ================================================================
   QUESTION BANK  (30 questions, 3 categories)
   ================================================================ */
Question questionBank[MAX_QUESTIONS] = {

    /*  Category 0 : C Programming */
    {"Who is the father of C language?",
     {"A. Steve Jobs", "B. Dennis Ritchie", "C. James Gosling", "D. Rasmus Lerdorf"}, 'B', 0, 1},

    {"Which symbol is used for comments in C?",
     {"A. //", "B. #", "C. <!--", "D. %%"}, 'A', 0, 1},

    {"Which one is a valid integer declaration?",
     {"A. integer x;", "B. int x;", "C. float x;", "D. x int;"}, 'B', 0, 1},

    {"What is the last character in every string in C?",
     {"A. \\n", "B. \\t", "C. \\0", "D. #"}, 'C', 0, 1},

    {"Which function is used to print text on screen?",
     {"A. scanf()", "B. output()", "C. print()", "D. printf()"}, 'D', 0, 1},

    {"Every C program must have a ______ function.",
     {"A. start()", "B. begin()", "C. main()", "D. setup()"}, 'C', 0, 1},

    {"Which header file is used for printf()?",
     {"A. conio.h", "B. stdio.h", "C. stdlib.h", "D. string.h"}, 'B', 0, 1},

    {"How do you end a statement in C?",
     {"A. . (dot)", "B. : (colon)", "C. ; (semicolon)", "D. , (comma)"}, 'C', 0, 1},

    {"Which of these is used for a new line?",
     {"A. \\t", "B. \\a", "C. \\n", "D. \\b"}, 'C', 0, 1},

    {"Is C a case-sensitive language?",
     {"A. Yes", "B. No", "C. Depends", "D. None"}, 'A', 0, 1},

    /*  Category 1 : General Knowledge  */
    {"What is the capital of Bangladesh?",
     {"A. Sylhet", "B. Khulna", "C. Dhaka", "D. Chittagong"}, 'C', 1, 1},

    {"How many days are in a week?",
     {"A. 5", "B. 6", "C. 7", "D. 8"}, 'C', 1, 1},

    {"Which is the national fruit of Bangladesh?",
     {"A. Mango", "B. Jackfruit", "C. Apple", "D. Banana"}, 'B', 1, 1},

    {"Which animal is known as the Ship of the Desert?",
     {"A. Horse", "B. Lion", "C. Camel", "D. Elephant"}, 'C', 1, 1},

    {"How many colors are there in a rainbow?",
     {"A. 5", "B. 6", "C. 7", "D. 8"}, 'C', 1, 1},

    {"Which is the largest planet in our solar system?",
     {"A. Earth", "B. Mars", "C. Jupiter", "D. Saturn"}, 'C', 1, 1},

    {"What is the name of our galaxy?",
     {"A. Milky Way", "B. Andromeda", "C. Black Hole", "D. Sun"}, 'A', 1, 1},

    {"Which is the longest sea beach in the world?",
     {"A. Miami", "B. Cox's Bazar", "C. Bali", "D. Pattaya"}, 'B', 1, 1},

    {"Who is the national poet of Bangladesh?",
     {"A. Rabindranath", "B. Jashimuddin", "C. Kazi Nazrul Islam", "D. Jibonanando"}, 'C', 1, 1},

    {"Which bird can fly backwards?",
     {"A. Parrot", "B. Hummingbird", "C. Eagle", "D. Crow"}, 'B', 1, 1},

    /*  Category 2 : Science  */
    {"What is the chemical symbol for Water?",
     {"A. CO2", "B. O2", "C. H2O", "D. NaCl"}, 'C', 2, 1},

    {"Which gas do humans breathe in to survive?",
     {"A. Nitrogen", "B. Carbon Dioxide", "C. Oxygen", "D. Hydrogen"}, 'C', 2, 1},

    {"Which part of the plant conducts photosynthesis?",
     {"A. Root", "B. Stem", "C. Leaf", "D. Flower"}, 'C', 2, 1},

    {"How many bones are in the adult human body?",
     {"A. 200", "B. 206", "C. 210", "D. 250"}, 'B', 2, 1},

    {"Which planet is known as the Blue Planet?",
     {"A. Venus", "B. Mars", "C. Earth", "D. Neptune"}, 'C', 2, 1},

    {"Which instrument is used to measure temperature?",
     {"A. Barometer", "B. Thermometer", "C. Speedometer", "D. Compass"}, 'B', 2, 1},

    {"What is the boiling point of water in Celsius?",
     {"A. 50C", "B. 90C", "C. 100C", "D. 120C"}, 'C', 2, 1},

    {"Which organ pumps blood in our body?",
     {"A. Brain", "B. Lungs", "C. Heart", "D. Kidney"}, 'C', 2, 1},

    {"The center of an atom is called?",
     {"A. Electron", "B. Proton", "C. Nucleus", "D. Cell"}, 'C', 2, 1},

    {"How many legs does a spider have?",
     {"A. 4", "B. 6", "C. 8", "D. 10"}, 'C', 2, 1}
};

int totalQuestions = 30;

/* ================================================================
   QUESTION SELECTOR
   ================================================================ */
int selectQuestions(int category, int indices[]) {
    int pool[MAX_QUESTIONS], count = 0, pick, i, j, tmp;

    for (i = 0; i < totalQuestions; i++)
        if (questionBank[i].category == category)
            pool[count++] = i;

    srand((unsigned int)time(NULL));
    for (i = count - 1; i > 0; i--) {
        j   = rand() % (i + 1);
        tmp = pool[i]; pool[i] = pool[j]; pool[j] = tmp;
    }

    pick = (count < QUESTIONS_PER_GAME) ? count : QUESTIONS_PER_GAME;
    for (i = 0; i < pick; i++) indices[i] = pool[i];
    return pick;
}

/* ================================================================
   CORE QUIZ LOOP
   ================================================================ */
void runQuiz(int category, char *playerName) {
    int indices[MAX_QUESTIONS];
    int numQ    = selectQuestions(category, indices);
    int score   = 0;
    int lives   = MAX_LIVES;
    int correct = 0;
    int valid, pts, l, i, j;
    char answer;

    const char *catNames[]  = {"C Programming", "General Knowledge", "Science"};
    const char *diffLabel[] = {"", "Easy", "Medium", "Hard"};
    int         diffColor[] = {0, COLOR_GREEN, COLOR_YELLOW, COLOR_RED};

    for (i = 0; i < numQ && lives > 0; i++) {
        Question *q = &questionBank[indices[i]];

        clearScreen();
        printf("\n");

        setColor(COLOR_CYAN);
        printBorder('=', 56);
        printf("  %-20s  SCORE:%3d  LIVES: ", catNames[category], score);
        resetColor();
        for (l = 0; l < MAX_LIVES; l++) {
            if (l < lives) { setColor(COLOR_RED); printf("<3 "); }
            else           { setColor(COLOR_NORMAL); printf("   "); }
        }
        printf("\n");
        setColor(COLOR_CYAN);
        printf("  QUESTION: %2d / %2d\n", i + 1, numQ);
        printBorder('=', 56);
        resetColor();

        printf("\n");
        setColor(COLOR_WHITE);
        printf("  Q: %s\n\n", q->text);
        resetColor();

        for (j = 0; j < 4; j++) {
            setColor(COLOR_YELLOW);
            printf("     %s\n", q->options[j]);
        }
        resetColor();

        printf("\n");
        setColor(COLOR_CYAN);
        printf("  Difficulty: ");
        setColor(diffColor[q->difficulty]);
        printf("%s\n", diffLabel[q->difficulty]);
        setColor(COLOR_CYAN);
        printBorder('-', 56);
        resetColor();

        valid = 0;
        while (!valid) {
            setColor(COLOR_WHITE);
            printf("  Your Answer (A/B/C/D): ");
            resetColor();
            if (scanf(" %c", &answer) != 1) { flushInput(); continue; }
            flushInput();
            answer = (char)toupper((unsigned char)answer);
            if (answer=='A' || answer=='B' || answer=='C' || answer=='D')
                valid = 1;
            else {
                setColor(COLOR_RED);
                printf("  Invalid! Enter A, B, C or D.\n");
                resetColor();
            }
        }

        if (answer == q->correct) {
            pts     = 10; /* Fixed score for every question */
            score  += pts;
            correct++;
            setColor(COLOR_GREEN);
            printf("\n  [CORRECT!] +%d points!\n", pts);
            resetColor();
        } else {
            lives--;
            setColor(COLOR_RED);
            printf("\n  [WRONG!] Correct answer: %c\n", q->correct);
            if (lives > 0)
                printf("  Lives remaining: %d\n", lives);
            else
                printf("  No lives left -- Game Over!\n");
            resetColor();
        }

        printf("\n  Press ENTER to continue...");
        flushInput();
    }

    displayResult(playerName, score, correct, numQ);
}
