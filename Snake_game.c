#include <stdio.h>
#include <stdlib.h>   // rand(), srand(), system("cls")
#include <time.h>     // time(NULL)
#include <conio.h>    // _kbhit(), _getch()
#include <windows.h>  // Sleep()

#define WIDTH 30
#define HEIGHT 15

int loadHighScore() {
    int high = 0;
    FILE *fp = fopen("highscore.txt", "r");
    if (fp != NULL) {
        fscanf(fp, "%d", &high);
        fclose(fp);
    }
    return high;
}

void saveHighScore(int score) {
    FILE *fp = fopen("highscore.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "%d", score);
        fclose(fp);
    }
}

int main() {
    int snakeX[200] = {15, 14, 13};
    int snakeY[200] = {7, 7, 7};
    int length = 3;
    char dir = 'D';

    srand(time(NULL));
    int foodX = (rand() % (WIDTH - 2)) + 1;
    int foodY = (rand() % (HEIGHT - 2)) + 1;

    int score = 0;
    int highScore = loadHighScore();
    int gameOver = 0;

    system("cls");
    printf("\033[?25l");

    while (!gameOver) {
        if (_kbhit()) {
            char key = _getch();
            if ((key == 'w' || key == 'W') && dir != 'S') dir = 'W';
            if ((key == 's' || key == 'S') && dir != 'W') dir = 'S';
            if ((key == 'a' || key == 'A') && dir != 'D') dir = 'A';
            if ((key == 'd' || key == 'D') && dir != 'A') dir = 'D';
            if (key == 'x' || key == 'X') gameOver = 1;
        }


        for (int i = length - 1; i > 0; i--) {
            snakeX[i] = snakeX[i - 1];
            snakeY[i] = snakeY[i - 1];
        }


        if (dir == 'W') snakeY[0]--;
        if (dir == 'S') snakeY[0]++;
        if (dir == 'A') snakeX[0]--;
        if (dir == 'D') snakeX[0]++;


        if (snakeX[0] <= 0 || snakeX[0] >= WIDTH - 1 || snakeY[0] <= 0 || snakeY[0] >= HEIGHT - 1) {
            gameOver = 1;
        }
        for (int i = 1; i < length; i++) {
            if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i]) {
                gameOver = 1;
            }
        }


        if (snakeX[0] == foodX && snakeY[0] == foodY) {
            score += 10;
            if (score > highScore) {
                highScore = score;
                saveHighScore(highScore);
            }
            if (length < 199) length++;

            int onSnake;
            do {
                onSnake = 0;
                foodX = (rand() % (WIDTH - 2)) + 1;
                foodY = (rand() % (HEIGHT - 2)) + 1;
                for (int i = 0; i < length; i++) {
                    if (snakeX[i] == foodX && snakeY[i] == foodY) {
                        onSnake = 1;
                        break;
                    }
                }
            } while (onSnake == 1);
        }


        printf("\033[H");
        printf("SNAKE GAME (W/A/S/D, X:Quit) | Score: %d | High Score: %d   \n", score, highScore);

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                    printf("#");
                } else if (x == foodX && y == foodY) {
                    printf("*");
                } else {
                    int isBody = 0;
                    for (int k = 0; k < length; k++) {
                        if (snakeX[k] == x && snakeY[k] == y) {
                            if (k == 0) printf("O");
                            else printf("o");
                            isBody = 1;
                            break;
                        }
                    }
                    if (!isBody) printf(" ");
                }
            }
            printf("\n");
        }

        Sleep(120);
    }

    printf("\033[?25h"); 
    printf("\nGAME OVER! Final Score: %d | High Score: %d\n", score, highScore);
    return 0;
}