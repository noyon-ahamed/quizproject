/*
 * ui.c  —  All user-interface screens
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/types.h"
#include "../include/ui.h"
#include "../include/quiz.h"
#include "../include/score.h"
#include "../include/utils.h"

/* ================================================================
   SPLASH SCREEN
   ================================================================ */
void splashScreen(void) {
    clearScreen();
    printf("\n\n");

    setColor(COLOR_CYAN);
    printBorder('=', 52);
    printf("                                                    \n");
    printf("     ___  _   _ ___ _____   __  __    _    ____    \n");
    printf("    / _ \\| | | |_ _|__  /  |  \\/  |  / \\  / ___|   \n");
    printf("   | | | | | | || |  / /   | |\\/| | / _ \\ \\___ \\   \n");
    printf("   | |_| | |_| || | / /_   | |  | |/ ___ \\ ___) |  \n");
    printf("    \\__\\_\\\\___/|___/____|  |_|  |_/_/   \\_\\____/   \n");
    printf("                                                    \n");
    printf("         P R O F E S S I O N A L   E D I T I O N   \n");
    printf("                                                    \n");
    printBorder('=', 52);
    resetColor();

    setColor(COLOR_YELLOW);
    printf("          >> Professional Quiz Game  v1.0 <<\n");
    resetColor();
    setColor(COLOR_WHITE);
   // printf("               Built in Pure C Language\n\n");
    resetColor();

    setColor(COLOR_GREEN);
    printf("   Press ENTER to start...\n");
    resetColor();

    flushInput();
}

/* ================================================================
   MAIN MENU
   ================================================================ */
void showMainMenu(void) {
    int  choice;
    char playerName[50];

    while (1) {
        clearScreen();
        printf("\n");

        setColor(COLOR_CYAN);
        printBorder('=', 52);
        printf("          QUIZ MASTER PRO  --  MAIN MENU         \n");
        printBorder('=', 52);
        resetColor();

        printf("\n");
        setColor(COLOR_WHITE);  printf("   [1]  Start New Game\n");    resetColor();
        setColor(COLOR_YELLOW); printf("   [2]  View High Scores\n");  resetColor();
        setColor(COLOR_BLUE);   printf("   [3]  How To Play\n");       resetColor();
        setColor(COLOR_RED);    printf("   [4]  Exit\n");              resetColor();

        printf("\n");
        setColor(COLOR_CYAN);
        printBorder('-', 52);
        resetColor();
        setColor(COLOR_YELLOW);
        printf("   Select Option (1-4): ");
        resetColor();

        if (scanf("%d", &choice) != 1) { flushInput(); continue; }
        flushInput();

        switch (choice) {
            case 1:
                clearScreen();
                setColor(COLOR_CYAN);
                printf("\n");
                printBorder('=', 52);
                printf("              ENTER YOUR NAME                   \n");
                printBorder('=', 52);
                resetColor();
                setColor(COLOR_YELLOW);
                printf("\n   Your Name: ");
                resetColor();
                fgets(playerName, sizeof(playerName), stdin);
                playerName[strcspn(playerName, "\n")] = '\0';
                if (strlen(playerName) == 0) strcpy(playerName, "Player");
                showCategoryMenu(playerName);
                break;

            case 2: showHighScores(); break;
            case 3: howToPlay();      break;

            case 4:
                clearScreen();
                setColor(COLOR_CYAN);
                printf("\n   Thanks for playing QUIZ MASTER PRO!\n");
                resetColor();
                printf("   Goodbye -- see you next time!\n\n");
                exit(0);

            default:
                setColor(COLOR_RED);
                printf("\n   Invalid choice! Press ENTER.\n");
                resetColor();
                flushInput();
        }
    }
}

/* ================================================================
   CATEGORY SELECTION
   ================================================================ */
void showCategoryMenu(char *playerName) {
    int choice;
    while (1) {
        clearScreen();
        printf("\n");

        setColor(COLOR_MAGENTA);
        printBorder('=', 52);
        printf("              SELECT YOUR CATEGORY                \n");
        printBorder('=', 52);
        resetColor();

        setColor(COLOR_CYAN);
        printf("\n   Hello, ");
        setColor(COLOR_WHITE);
        printf("%s", playerName);
        setColor(COLOR_CYAN);
        printf("! Choose your category:\n\n");
        resetColor();

        setColor(COLOR_GREEN);  printf("   [1]  C Programming\n");     resetColor();
        setColor(COLOR_YELLOW); printf("   [2]  General Knowledge\n"); resetColor();
        setColor(COLOR_CYAN);   printf("   [3]  Science\n");           resetColor();
        setColor(COLOR_WHITE);  printf("   [4]  Back to Main Menu\n"); resetColor();

        printf("\n");
        setColor(COLOR_MAGENTA);
        printBorder('-', 52);
        resetColor();
        setColor(COLOR_YELLOW);
        printf("   Select (1-4): ");
        resetColor();

        if (scanf("%d", &choice) != 1) { flushInput(); continue; }
        flushInput();

        if (choice >= 1 && choice <= 3) {
            runQuiz(choice - 1, playerName);
            return;
        } else if (choice == 4) {
            return;
        } else {
            setColor(COLOR_RED);
            printf("   Invalid! Try again.\n");
            resetColor();
            Sleep(1000);
        }
    }
}

/* ================================================================
   HIGH SCORES SCREEN
   ================================================================ */
void showHighScores(void) {
    HighScore scores[MAX_HIGHSCORES];
    int count = 0, i, pct;
    const char *medals[] = {"1st", "2nd", "3rd", "4th", "5th"};
    int medalColors[]    = {COLOR_YELLOW, COLOR_WHITE, COLOR_RED, COLOR_NORMAL, COLOR_NORMAL};

    loadHighScores(scores, &count);

    clearScreen();
    printf("\n");

    setColor(COLOR_YELLOW);
    printBorder('=', 58);
    printf("                   TOP HIGH SCORES                       \n");
    printBorder('=', 58);
    resetColor();

    printf("\n");

    if (count == 0) {
        setColor(COLOR_WHITE);
        printf("   No high scores yet -- play a game!\n");
        resetColor();
    } else {
        setColor(COLOR_CYAN);
        printf("   %-4s  %-16s  %6s  %10s  %5s\n",
               "Rank", "Name", "Score", "Correct", "Pct");
        printBorder('-', 58);
        resetColor();

        for (i = 0; i < count; i++) {
            pct = (scores[i].total > 0)
                  ? scores[i].correct * 100 / scores[i].total : 0;
            setColor(medalColors[i]);
            printf("   %-4s  %-16s  %6d  %4d/%-4d   %3d%%\n",
                   medals[i],
                   scores[i].name,
                   scores[i].score,
                   scores[i].correct,
                   scores[i].total,
                   pct);
            resetColor();
        }
    }

    printf("\n");
    setColor(COLOR_YELLOW);
    printBorder('=', 58);
    resetColor();
    printf("\n   Press ENTER to go back...\n");
    flushInput();
}

/* ================================================================
   HOW TO PLAY
   ================================================================ */
void howToPlay(void) {
    clearScreen();
    printf("\n");

    setColor(COLOR_BLUE);
    printBorder('=', 58);
    printf("                     HOW TO PLAY                         \n");
    printBorder('=', 58);
    resetColor();

    printf("\n");
    setColor(COLOR_WHITE); printf("  1. "); setColor(COLOR_CYAN);
    printf("Choose a category: C Programming, General Knowledge, Science.\n"); resetColor();

    setColor(COLOR_WHITE); printf("  2. "); setColor(COLOR_CYAN);
    printf("Answer %d questions per game session.\n", QUESTIONS_PER_GAME); resetColor();

    setColor(COLOR_WHITE); printf("  3. "); setColor(COLOR_CYAN);
    printf("You have %d lives. Wrong answer = -1 life.\n", MAX_LIVES); resetColor();

    setColor(COLOR_WHITE); printf("  4. "); setColor(COLOR_CYAN);
    printf("Points per question:\n"); resetColor();

    setColor(COLOR_GREEN);  printf("        Easy   --> 10 pts\n"); resetColor();
    setColor(COLOR_YELLOW); printf("        Medium --> 20 pts\n"); resetColor();
    setColor(COLOR_RED);    printf("        Hard   --> 30 pts\n"); resetColor();

    setColor(COLOR_WHITE); printf("  5. "); setColor(COLOR_CYAN);
    printf("Ranks based on percentage:\n"); resetColor();

    setColor(COLOR_YELLOW); printf("        90%%+  --> LEGEND\n");          resetColor();
    setColor(COLOR_YELLOW); printf("        75%%+  --> GOLD MEDALIST\n");   resetColor();
    setColor(COLOR_WHITE);  printf("        60%%+  --> SILVER MEDALIST\n"); resetColor();
    setColor(COLOR_MAGENTA);printf("        40%%+  --> BRONZE MEDALIST\n"); resetColor();
    setColor(COLOR_RED);    printf("        Below --> KEEP PRACTICING\n");  resetColor();

    setColor(COLOR_WHITE); printf("  6. "); setColor(COLOR_CYAN);
    printf("Top %d scores saved to leaderboard.\n", MAX_HIGHSCORES); resetColor();

    printf("\n");
    setColor(COLOR_BLUE);
    printBorder('=', 58);
    resetColor();
    printf("\n   Press ENTER to go back...\n");
    flushInput();
}
