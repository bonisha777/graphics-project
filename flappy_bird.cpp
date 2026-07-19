#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const int WIDTH = 800;
const int HEIGHT = 600;

int birdX = 140;
int birdY = 300;
int birdRadius = 18;
int birdVelocity = 0;
const int gravity = 1;
const int jumpForce = -12;

int pipeX = WIDTH + 120;
int pipeWidth = 70;
int gap = 180;
int pipeHeight = 180;
int pipeSpeed = 5;

int score = 0;
bool gameOver = false;
int gameState = 0;
int activePage = 0;

int cloud1X = 100;
int cloud2X = 350;
int cloud3X = 650;
int cloud1Y = 90;
int cloud2Y = 140;
int cloud3Y = 80;

void resetGame()
{
    birdX = 140;
    birdY = 300;
    birdVelocity = 0;
    pipeX = WIDTH + 120;
    pipeHeight = 120 + rand() % 220;
    score = 0;
    gameOver = false;
}

void moveClouds()
{
    cloud1X -= 1;
    cloud2X -= 1;
    cloud3X -= 1;

    if (cloud1X < -80) cloud1X = WIDTH + 40;
    if (cloud2X < -80) cloud2X = WIDTH + 40;
    if (cloud3X < -80) cloud3X = WIDTH + 40;
}

void drawBackground()
{
    setfillstyle(SOLID_FILL, LIGHTBLUE);
    bar(0, 0, WIDTH, HEIGHT);

    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(680, 90, 42, 42);

    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    fillellipse(cloud1X, cloud1Y, 25, 20);
    fillellipse(cloud1X + 25, cloud1Y, 30, 22);
    fillellipse(cloud1X + 50, cloud1Y, 25, 20);

    fillellipse(cloud2X, cloud2Y, 25, 20);
    fillellipse(cloud2X + 25, cloud2Y, 30, 22);
    fillellipse(cloud2X + 50, cloud2Y, 25, 20);

    fillellipse(cloud3X, cloud3Y, 25, 20);
    fillellipse(cloud3X + 25, cloud3Y, 30, 22);
    fillellipse(cloud3X + 50, cloud3Y, 25, 20);

    setfillstyle(SOLID_FILL, DARKGRAY);
    int mountain1[] = {0, 360, 140, 220, 280, 360};
    int mountain2[] = {240, 360, 480, 180, 660, 360};
    int mountain3[] = {520, 360, 720, 240, 800, 360};
    fillpoly(3, mountain1);
    fillpoly(3, mountain2);
    fillpoly(3, mountain3);

    setfillstyle(SOLID_FILL, GREEN);
    bar(0, HEIGHT - 90, WIDTH, HEIGHT - 20);

    setfillstyle(SOLID_FILL, LIGHTGREEN);
    bar(0, HEIGHT - 70, WIDTH, HEIGHT - 20);
}

void drawBird()
{
    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(birdX, birdY, birdRadius, birdRadius);

    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    int beak[] = {birdX + 15, birdY, birdX + 35, birdY - 6, birdX + 35, birdY + 6};
    fillpoly(3, beak);

    setcolor(BROWN);
    setfillstyle(SOLID_FILL, BROWN);
    fillellipse(birdX - 4, birdY + 2, 10, 8);

    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    fillellipse(birdX + 6, birdY - 4, 3, 3);
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    fillellipse(birdX + 7, birdY - 5, 1, 1);

    setcolor(BLACK);
    line(birdX - 8, birdY + 5, birdX - 20, birdY + 13);
}

void drawPipes()
{
    setcolor(GREEN);
    setfillstyle(SOLID_FILL, GREEN);
    bar(pipeX, 0, pipeX + pipeWidth, pipeHeight);
    bar(pipeX, pipeHeight + gap, pipeX + pipeWidth, HEIGHT - 90);

    setfillstyle(SOLID_FILL, LIGHTGREEN);
    bar(pipeX - 4, pipeHeight - 12, pipeX + pipeWidth + 4, pipeHeight + 4);
    bar(pipeX - 4, pipeHeight + gap - 4, pipeX + pipeWidth + 4, pipeHeight + gap + 12);
}

void drawScore()
{
    char scoreText[20];
    sprintf(scoreText, "Score: %d", score);
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(20, 20, scoreText);
}

void moveBird()
{
    birdVelocity += gravity;
    birdY += birdVelocity;
}

void movePipes()
{
    pipeX -= pipeSpeed;

    if (pipeX + pipeWidth < 0)
    {
        pipeX = WIDTH + 120;
        pipeHeight = 120 + rand() % 220;
        score++;
    }
}

bool checkCollision()
{
    if (birdY - birdRadius <= 0) return true;
    if (birdY + birdRadius >= HEIGHT - 90) return true;

    if (birdX + birdRadius > pipeX && birdX - birdRadius < pipeX + pipeWidth)
    {
        if (birdY - birdRadius < pipeHeight || birdY + birdRadius > pipeHeight + gap)
            return true;
    }

    return false;
}

void showStartScreen()
{
    drawBackground();

    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 4);
    outtextxy(220, 180, "FLAPPY BIRD");

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(240, 260, "Press SPACE to Start");
    outtextxy(240, 300, "Use SPACE to jump");
}

void showGameOver()
{
    drawBackground();
    drawPipes();
    drawBird();

    setcolor(RED);
    rectangle(180, 140, 620, 420);
    setfillstyle(SOLID_FILL, BLACK);
    bar(181, 141, 619, 419);

    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    outtextxy(270, 180, "GAME OVER");

    char scoreText[20];
    sprintf(scoreText, "Score: %d", score);
    outtextxy(300, 240, scoreText);

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(240, 300, "Press R to Restart");
    outtextxy(255, 340, "Press ESC to Exit");
}

void drawFrame()
{
    drawBackground();
    drawPipes();
    drawBird();
    drawScore();
}

int main()
{
    initwindow(WIDTH, HEIGHT, "Flappy Bird");
    srand(time(NULL));

    while (true)
    {
        if (gameState == 0)
        {
            moveClouds();
            setactivepage(activePage);
            cleardevice();
            showStartScreen();
            setvisualpage(activePage);
            activePage = 1 - activePage;

            if (kbhit())
            {
                char ch = getch();
                if (ch == ' ')
                {
                    resetGame();
                    gameState = 1;
                }
            }

            delay(20);
        }
        else if (gameState == 1)
        {
            if (kbhit())
            {
                char ch = getch();
                if (ch == ' ')
                    birdVelocity = jumpForce;
            }

            moveClouds();
            moveBird();
            movePipes();

            if (checkCollision())
            {
                gameOver = true;
                gameState = 2;
            }

            setactivepage(activePage);
            cleardevice();
            drawFrame();
            setvisualpage(activePage);
            activePage = 1 - activePage;

            delay(20);
        }
        else
        {
            moveClouds();
            setactivepage(activePage);
            cleardevice();
            showGameOver();
            setvisualpage(activePage);
            activePage = 1 - activePage;

            if (kbhit())
            {
                char ch = getch();
                if (ch == 'r' || ch == 'R')
                {
                    resetGame();
                    gameState = 1;
                }
                else if (ch == 27)
                    break;
            }

            delay(20);
        }
    }

    closegraph();
    return 0;
}
