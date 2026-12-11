# Terminal Snake Game in C

A lightweight, real-time Windows terminal Snake game written in C using parallel 1D coordinate arrays, non-blocking keyboard input, flicker-free ANSI cursor rendering, and persistent high-score storage.

## Features

- **Parallel 1D Coordinate Arrays:** Tracks up to 199 body segments via `snakeX[200]` and `snakeY[200]`, shifting tail segments forward each frame.
- **Non-Blocking Real-Time Controls:** Reads `W` / `A` / `S` / `D` movement and `X` quit immediately using `_kbhit()` and `_getch()` (`<conio.h>`) without pausing for `Enter`, while preventing instant 180° self-reversals.
- **Flicker-Free Rendering:** Hides the console cursor (`\033[?25l`), repositions to the top-left (`\033[H`) each frame instead of repeatedly clearing the screen, and paces gameplay at `Sleep(120)` (`<windows.h>`).
- **Safe Food Spawning & Collisions:** Checks wall bounds (`30 x 15` arena), self-collisions, and ensures new food (`*`) never spawns on top of an existing snake segment.
- **Persistent High Score:** Loads and saves the all-time high score in `highscore.txt` via `fopen()`, `fscanf()`, and `fprintf()`.

## Build & Run (Windows)

```powershell
gcc Snake_game.c -o snake.exe
.\snake.exe
```

## Controls

| Key | Action |
| --- | --- |
| `W` | Move Up |
| `A` | Move Left |
| `S` | Move Down |
| `D` | Move Right |
| `X` | Quit Game |
