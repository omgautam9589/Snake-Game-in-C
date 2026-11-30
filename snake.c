
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX 200

int snakeX[MAX], snakeY[MAX];
int length = 3;
int foodX, foodY;
int score = 0;
int gameOver = 0;

void createFood() {
    int valid;

    do {
        valid = 1;
        foodX = rand() % WIDTH;
        foodY = rand() % HEIGHT;

        for (int i = 0; i < length; i++) {
            if (snakeX[i] == foodX &&
                snakeY[i] == foodY) {
                valid = 0;
            }
        }
    } while (!valid);
}

void draw() {
    printf("\n");

    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("#");

        for (int x = 0; x < WIDTH; x++) {
            if (x == snakeX[0] && y == snakeY[0]) {
                printf("O");
            }
            else if (x == foodX && y == foodY) {
                printf("*");
            }
            else {
                int found = 0;

                for (int k = 1; k < length; k++) {
                    if (snakeX[k] == x &&
                        snakeY[k] == y) {
                        printf("o");
                        found = 1;
                        break;
                    }
                }

                if (!found)
                    printf(" ");
            }
        }

        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");

    printf("\nScore: %d\n", score);
}

void moveSnake(char direction) {
    int newX = snakeX[0];
    int newY = snakeY[0];

    if (direction == 'w' || direction == 'W')
        newY--;
    else if (direction == 's' || direction == 'S')
        newY++;
    else if (direction == 'a' || direction == 'A')
        newX--;
    else if (direction == 'd' || direction == 'D')
        newX++;
    else
        return;

    int eating = (newX == foodX && newY == foodY);

    if (newX < 0 || newX >= WIDTH ||
        newY < 0 || newY >= HEIGHT) {
        gameOver = 1;
        return;
    }

    int checkLength = eating ? length : length - 1;

    for (int i = 0; i < checkLength; i++) {
        if (snakeX[i] == newX &&
            snakeY[i] == newY) {
            gameOver = 1;
            return;
        }
    }

    if (eating && length < MAX) {
        length++;
        score += 10;
    }

    for (int i = length - 1; i > 0; i--) {
        snakeX[i] = snakeX[i - 1];
        snakeY[i] = snakeY[i - 1];
    }

    snakeX[0] = newX;
    snakeY[0] = newY;

    if (eating)
        createFood();
}

int main() {
    char direction;

    srand(time(NULL));

    snakeX[0] = 5;
    snakeY[0] = 5;

    snakeX[1] = 4;
    snakeY[1] = 5;

    snakeX[2] = 3;
    snakeY[2] = 5;

    createFood();

    printf("===== SNAKE GAME =====\n");
    printf("Controls: W A S D\n");
    printf("Press Q to quit.\n");

    while (!gameOver) {
        draw();

        printf("Enter direction: ");
        scanf(" %c", &direction);

        if (direction == 'q' || direction == 'Q')
            break;

        moveSnake(direction);
    }

    if (gameOver)
        printf("\nGAME OVER!\n");

    printf("Final Score: %d\n", score);
    printf("Thanks for playing!\n");

    return 0;
}
