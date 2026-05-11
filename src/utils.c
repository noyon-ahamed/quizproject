/*
 * utils.c  —  Utility helpers
 */
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "../include/utils.h"
#include "../include/types.h"

void clearScreen(void) {
    system(CLEAR);
}

void flushInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void printBorder(char ch, int width) {
    int i;
    for (i = 0; i < width; i++) putchar(ch);
    putchar('\n');
}

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void resetColor(void) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), COLOR_NORMAL);
}
