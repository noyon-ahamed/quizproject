# ============================================================
#  Makefile — Quiz Master Pro
#  Usage:
#    make          → build  (output: build/quiz.exe)
#    make run      → build + run
#    make clean    → remove build artifacts
# ============================================================

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -Iinclude
SRC     = src/main.c src/ui.c src/quiz.c src/score.c src/utils.c
TARGET  = build/quiz.exe

.PHONY: all run clean

all: build_dir $(TARGET)

build_dir:
	@if not exist build mkdir build
	@if not exist data  mkdir data

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)
	@echo BUILD SUCCESS — $(TARGET)

run: all
	$(TARGET)

clean:
	@if exist build\quiz.exe del /Q build\quiz.exe
	@echo Cleaned.
