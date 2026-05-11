# Quiz Master Pro 🎯

A **professional** terminal-based quiz game written in **pure C**.

## Features
- 🎮 3 Categories — C Programming, General Knowledge, Science
- ❤️ Lives system (3 hearts per game)
- ⭐ Difficulty levels — Easy / Medium / Hard
- 🏆 Persistent leaderboard (file handling)
- 🎨 Coloured terminal UI with ANSI codes
- 🔀 Randomised question order each game

## Project Structure
```
Quiz game/
├── src/
│   ├── main.c       ← Entry point
│   ├── ui.c         ← All menus and screens
│   ├── quiz.c       ← Question bank + game engine
│   ├── score.c      ← High-score save/load (file I/O)
│   └── utils.c      ← clearScreen, flushInput, printBorder
├── include/
│   ├── types.h      ← Shared structs, constants, colours
│   ├── ui.h
│   ├── quiz.h
│   ├── score.h
│   └── utils.h
├── data/
│   └── highscores.dat   ← Auto-created on first save
├── build/
│   └── quiz.exe         ← Compiled output
├── Makefile
└── README.md
```

## How to Build

### Prerequisites — Install GCC (MinGW-w64)
1. Download from <https://www.mingw-w64.org/> **or** install via winget:
   ```powershell
   winget install -e --id MSYS2.MSYS2
   ```
2. Add `C:\msys64\mingw64\bin` (or equivalent) to your `PATH`.

### Build & Run
```powershell
# From the project root
make        # build only  → build/quiz.exe
make run    # build + run
make clean  # remove binary
```

### Manual compile (no make)
```powershell
gcc -Wall -Wextra -std=c11 -Iinclude `
    src/main.c src/ui.c src/quiz.c src/score.c src/utils.c `
    -o build/quiz.exe
```

## Scoring
| Difficulty | Points |
|------------|--------|
| Easy       | 10     |


## Ranks
| % Score | Rank            |
|---------|-----------------|
| 90%+    | LEGEND          |
| 75%+    | GOLD MEDALIST   |
| 60%+    | SILVER MEDALIST |
| 40%+    | BRONZE MEDALIST |
| <40%    | KEEP PRACTICING |
