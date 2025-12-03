#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

void gotoxy(int x, int y) {
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void drawDino(int x, int y) {
    gotoxy(x, y - 2); printf("  00  ");
    gotoxy(x, y - 1); printf(" (..) ");
    gotoxy(x, y    ); printf(" /||\\ ");
}

int main() {
    int dinoX = 5;
    int dinoY = 15;
    float jumpY = 0;
    int jumping = 0;

    int obs1 = 60;
    int obs2 = 90;
    int groundShift = 0;

    int score = 0;
    int speed = 25;

    srand(time(0));

    while (1) {
        system("cls");

        // ------------------- DINO -------------------
        int dinoPosY = dinoY - (int)jumpY;
        drawDino(dinoX, dinoPosY);

        // ------------------- OBSTACLES -------------------
        gotoxy(obs1, 15); printf("####");
        gotoxy(obs2, 15); printf("####");

        obs1--;
        obs2--;

        if (obs1 < 0) {
            obs1 = 60 + rand() % 20;
            score++;
            if (speed > 20) speed -= 2;
        }

        if (obs2 < 0) {
            obs2 = 80 + rand() % 20;
            score++;
            if (speed > 20) speed -= 2;
        }

        // ------------------- JUMP LOGIC (SMOOTH) -------------------
        if (jumping) {
            jumpY += 1.2;         // Going up
            if (jumpY >= 10) jumping = 0;
        } else if (jumpY > 0) {
            jumpY -= 1.0;         // Falling down
            if (jumpY < 0) jumpY = 0;
        }

        // ------------------- MOVING GROUND -------------------
        for (int i = 0; i < 80; i++) {
            gotoxy(i, 16);
            if ((i + groundShift) % 3 == 0) printf("_");
            else printf(" ");
        }
        groundShift++;

        // ------------------- COLLISION -------------------
        int dinoFootY = dinoPosY;

        if ((obs1 == dinoX || obs1 == dinoX + 1 || obs1 == dinoX + 2) && dinoFootY >= 14) {
            Beep(300, 500); // Game over sound
            system("cls");
            printf("\n\n GAME OVER!\n");
            printf(" Score = %d\n", score);
            break;
        }

        if ((obs2 == dinoX || obs2 == dinoX + 1 || obs2 == dinoX + 2) && dinoFootY >= 14) {
            Beep(300, 500); // Game over sound
            system("cls");
            printf("\n\n GAME OVER!\n");
            printf(" Score = %d\n", score);
            break;
        }

        // ------------------- SCORE -------------------
        gotoxy(0, 0);
        printf("Score: %d", score);

        // ------------------- INPUT -------------------
        if (_kbhit()) {
            char ch = _getch();
            if (ch == ' ' && jumpY == 0) {
                jumping = 1;
                Beep(800, 100); // Jump sound
            }
        }

        Sleep(speed);
    }

    return 0;
}
