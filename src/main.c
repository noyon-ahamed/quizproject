/*
 * main.c  —  Entry point for Quiz Master Pro
 */
#include <stdio.h>
#include <windows.h>
#include "../include/types.h"
#include "../include/ui.h"

int main(void) {
    CreateDirectoryA("data", NULL);

    /* Set console title */
    SetConsoleTitleA("Quiz Master v1.0");

    /* Make console window larger for better UI */
    system("mode con: cols=70 lines=35");

    splashScreen();
    showMainMenu();
    return 0;
}
