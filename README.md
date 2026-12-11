# Terminal Snake Game in C

A lightweight, real-time Windows terminal Snake game written in C using parallel 1D coordinate arrays, non-blocking keyboard input, ANSI cursor updates, and persistent high-score storage.

## Features

- **Real-Time Controls:** Non-blocking `W` / `A` / `S` / `D` movement via `_kbhit()` and `_getch()` (`<conio.h>`), plus `X` to quit.
- **Flicker-Free Terminal Rendering:** Uses ANSI escape sequences (`\033[?25l` to hide cursor, `\033[H` to redraw in place) and `Sleep(120)` frame pacing (`<windows.h>`).
- **Collision & Safe Food Spawning:** Detects border-wall and self-collisions, grows snake segments up to 199 units, and ensures food never spawns on the snake's body.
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
