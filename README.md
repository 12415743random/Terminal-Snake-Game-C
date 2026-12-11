# Terminal Snake Game in C

![Language](https://img.shields.io/badge/Language-C-00599C?style=flat-square&logo=c&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows%20Console-0078D6?style=flat-square&logo=windows&logoColor=white)
![Persistence](https://img.shields.io/badge/High%20Score-highscore.txt-2ea44f?style=flat-square)

A lightweight, real-time Windows terminal Snake game written in C using parallel 1D coordinate arrays, non-blocking keyboard input, flicker-free ANSI cursor rendering, and persistent high-score storage.

## Game Loop Architecture

```mermaid
flowchart LR
    A["Non-Blocking Input (_kbhit / _getch)"] --> B["Shift Tail Segments (snakeX/snakeY)"]
    B --> C["Advance Head (W/A/S/D)"]
    C --> D{"Wall or Self Collision?"}
    D -->|"Yes"| E["Restore Cursor & Game Over"]
    D -->|"No"| F{"Food Eaten?"}
    F -->|"Yes"| G["Grow + Update highscore.txt + Safe Respawn"]
    F -->|"No"| H["ANSI Cursor Reset & Draw Frame"]
    G --> H
    H -->|"Sleep(120)"| A
```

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

| Key | Action | Description |
| :---: | :--- | :--- |
| `W` | Move Up | Moves head up (`y - 1`) unless moving Down |
| `A` | Move Left | Moves head left (`x - 1`) unless moving Right |
| `S` | Move Down | Moves head down (`y + 1`) unless moving Up |
| `D` | Move Right | Moves head right (`x + 1`) unless moving Left |
| `X` | Quit | Exits game loop cleanly and restores cursor |

> [!TIP]
> Ensure your terminal supports ANSI escape sequences (Windows Terminal, PowerShell, or VS Code integrated terminal) for smooth `\033[H` frame updates.
