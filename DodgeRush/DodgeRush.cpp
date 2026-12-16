#include <stdlib.h>
#include "glut.h"
#include <time.h>
#include <stdio.h>
#pragma comment(lib, "glut32.lib")

float playerX = 180;
float playerY = 100;
float playerSpeed = 10;

const int maxObstacles = 6;
int activeObstacleCount = 2;
float obstacleX[maxObstacles] = { 50, 180, 300, 100, 250, 150 };
float obstacleY[maxObstacles] = { 750, 950, 1150, 1350, 1550, 1750 };
float obstacleDirection[maxObstacles] = { 1, -1, 1, -1, 1, -1 };
float obstacleAngle[maxObstacles] = { 0 };
bool obstacleDrifting[maxObstacles] = { false };
float obstacleHorizontalSpeed = 3;
float obstacleSpeed = 5;

float bulletX = 0;
float bulletY = 0;
float bulletSpeed = 12;
bool bulletActive = false;          // REQ 6: ACTION FLAG

int lives = 3;
int score = 0;
int levelTime = 5;
int gameTime = levelTime;
int currentLevel = 1;
bool storyScreen = true;            // REQ 12: STORY STATE
bool levelComplete = false;
bool gameWon = false;
bool playerHit = false;
int hitTimer = 0;
int counter = 0;
int timeCounter = 0;

// STORY: Sam is a courier who must deliver vaccines to the hospital during a blackout.
// Level 1 City Highway (heavy traffic), Level 2 Roadworks (faster cars),
// Level 3 Storm Bridge (cars spin out of control).
const char* nextHint[3] = {
    "Roadworks ahead: faster cars!",
    "Storm bridge: cars spin out!",
    "You reached the hospital!"
};

void drawCentered(float y, const char* s) {
    int w = glutBitmapLength(GLUT_BITMAP_HELVETICA_18, (const unsigned char*)s);
    glRasterPos2f(200 - w / 2, y);
    for (int i = 0; s[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, s[i]);
    }
}

// STORY SCREEN (REQ 12: story state)
void drawStory() {
    glColor3f(1, 1, 0);
    drawCentered(650, "DODGE RUSH");
    glColor3f(1, 1, 1);
    drawCentered(600, "A blackout has hit the city.");
    drawCentered(575, "You are Sam, a courier carrying");
    drawCentered(550, "vaccines to the hospital.");
    drawCentered(525, "Get through every stretch of road");
    drawCentered(500, "before the clock runs out!");
    glColor3f(0.6, 0.9, 1);
    drawCentered(450, "L1 City Highway: heavy traffic");
    drawCentered(425, "L2 Roadworks: faster cars");
    drawCentered(400, "L3 Storm Bridge: cars spin out");
    glColor3f(1, 1, 1);
    drawCentered(350, "WASD / Arrows: drive    SPACE: fire");
    glColor3f(1, 1, 0);
    drawCentered(280, "Press ENTER to start");
}

// REQ 1: SHAPES AND COLORS (full background scene)
void drawBackground() {
    // Background outside the road
    glColor3f(0.1, 0.1, 0.1);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(400, 0);
    glVertex2f(400, 800);
    glVertex2f(0, 800);
    glEnd();

    // Road
    glColor3f(0.25, 0.25, 0.25);
    glBegin(GL_QUADS);
    glVertex2f(40, 0);
    glVertex2f(360, 0);
    glVertex2f(360, 800);
    glVertex2f(40, 800);
    glEnd();

    // Road borders
    glColor3f(1, 1, 1);
    glLineWidth(4);
    glBegin(GL_LINES);
    glVertex2f(40, 0);
    glVertex2f(40, 800);
    glVertex2f(360, 0);
    glVertex2f(360, 800);
    glEnd();

    // Dashed middle line
    glColor3f(1, 1, 1);

    for (int y = 0; y < 800; y += 100) {
        glBegin(GL_QUADS);
        glVertex2f(198, y);
        glVertex2f(202, y);
        glVertex2f(202, y + 50);
        glVertex2f(198, y + 50);
        glEnd();
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawBackground();

    // REQ 12: story screen is shown first
    if (storyScreen) {
        drawStory();
        glutSwapBuffers();
        return;
    }

    // REQ 1: player shape and colors (red when hit)
    if (playerHit) {
        glColor3f(1, 0, 0);
    }
    else {
        glColor3f(1, 1, 0);
    }
    glBegin(GL_QUADS);
    glVertex2f(playerX, playerY);
    glVertex2f(playerX + 40, playerY);
    glVertex2f(playerX + 40, playerY + 70);
    glVertex2f(playerX, playerY + 70);
    glEnd();

    glColor3f(1, 0, 0);

    // REQ 2: TRANSFORMATIONS (translate + rotate with push/pop, spins around its own center)
    for (int i = 0; i < activeObstacleCount; i++) {
        glPushMatrix();
        glTranslatef(obstacleX[i] + 20, obstacleY[i] + 35, 0);
        glRotatef(obstacleAngle[i], 0, 0, 1);
        glBegin(GL_QUADS);
        glVertex2f(-20, -35);
        glVertex2f(20, -35);
        glVertex2f(20, 35);
        glVertex2f(-20, 35);
        glEnd();
        glPopMatrix();
    }

    glColor3f(1, 1, 1);

    // REQ 11: LIVES on screen
    char text[30];
    sprintf_s(text, "Lives: %d", lives);
    glRasterPos2f(10, 770);
    for (int i = 0; text[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }

    // REQ 9: LEVEL on screen
    char levelText[30];
    sprintf_s(levelText, "Level: %d", currentLevel);
    glRasterPos2f(10, 740);
    for (int i = 0; levelText[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, levelText[i]);
    }

    // REQ 8: SCORE on screen
    char scoreText[30];
    sprintf_s(scoreText, "Score: %d", score);
    glRasterPos2f(300, 770);
    for (int i = 0; scoreText[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, scoreText[i]);
    }

    // REQ 10: GAME TIMER on screen
    char timeText[30];
    sprintf_s(timeText, "Time: %d", gameTime);
    glRasterPos2f(150, 770);
    for (int i = 0; timeText[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, timeText[i]);
    }

    // REQ 12: GAME STATES (game over / win / level complete)
    if (lives == 0) {
        glColor3f(1, 0, 0);
        drawCentered(430, "The vaccines never arrived.");     // STORY: losing ending
        glRasterPos2f(130, 400);
        char message[] = "GAME OVER";
        for (int i = 0; message[i] != '\0'; i++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, message[i]);
        }
        glRasterPos2f(130, 370);
        char continueMessage[] = "Press R to play again";
        for (int i = 0; continueMessage[i] != '\0'; i++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, continueMessage[i]);
        }
    }

    else if (gameWon) {
        glColor3f(0, 1, 0);
        drawCentered(430, "The hospital got its vaccines!");  // STORY: winning ending
        glRasterPos2f(150, 400);
        char winText[] = "YOU WIN!";
        for (int i = 0; winText[i] != '\0'; i++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, winText[i]);
        }
        glRasterPos2f(130, 370);
        char continueMessage[] = "Press R to play again";
        for (int i = 0; continueMessage[i] != '\0'; i++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, continueMessage[i]);
        }
    }

    else if (levelComplete) {
        glColor3f(0, 1, 0);
        drawCentered(430, nextHint[currentLevel - 1]);        // STORY: what comes next
        glRasterPos2f(130, 400);
        char message[] = "LEVEL COMPLETE";
        for (int i = 0; message[i] != '\0'; i++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, message[i]);
        }

        glRasterPos2f(150, 370);
        char continueMessage[] = "Press ENTER";
        for (int i = 0; continueMessage[i] != '\0'; i++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, continueMessage[i]);
        }
    }

    // REQ 6: bullet is drawn only while its flag is active
    if (bulletActive) {
        glColor3f(0, 1, 0);

        glBegin(GL_QUADS);
        glVertex2f(bulletX, bulletY);
        glVertex2f(bulletX + 8, bulletY);
        glVertex2f(bulletX + 8, bulletY + 20);
        glVertex2f(bulletX, bulletY + 20);
        glEnd();
    }

    glutSwapBuffers();
}

// REQ 9: LEVELS (each level adds something new)
void startNextLevel() {
    currentLevel++;

    if (currentLevel == 2) {
        activeObstacleCount = 4;
        obstacleSpeed = 7;
        obstacleHorizontalSpeed = 4;
    }
    else if (currentLevel == 3) {
        activeObstacleCount = 6;
        obstacleSpeed = 9;
        obstacleHorizontalSpeed = 5;
    }

    gameTime = levelTime;
    levelComplete = false;
    bulletActive = false;
    playerHit = false;
    hitTimer = 0;

    for (int i = 0; i < activeObstacleCount; i++) {
        obstacleX[i] = rand() % 360;
        obstacleY[i] = 800 + (i * 200);
        obstacleDirection[i] = (rand() % 2 == 0) ? 1 : -1;
    }
}

// REQ 12: RESTART
void resetGame() {
    playerX = 180;
    playerY = 100;

    lives = 3;
    score = 0;
    counter = 0;
    timeCounter = 0;
    gameTime = levelTime;

    currentLevel = 1;
    activeObstacleCount = 2;

    levelComplete = false;
    gameWon = false;
    bulletActive = false;
    playerHit = false;
    hitTimer = 0;

    obstacleSpeed = 5;
    obstacleHorizontalSpeed = 3;

    for (int i = 0; i < activeObstacleCount; i++) {
        obstacleX[i] = 50 + (i * 130);
        obstacleY[i] = 750 + (i * 200);

        obstacleDirection[i] = (rand() % 2 == 0) ? 1 : -1;
    }
}

// REQ 7: COLLISION (player vs obstacle)
int checkCollision() {
    for (int i = 0; i < activeObstacleCount; i++) {
        if (playerX < obstacleX[i] + 40 &&
            playerX + 40 > obstacleX[i] &&
            playerY < obstacleY[i] + 70 &&
            playerY + 70 > obstacleY[i])
        {
            return i;
        }
    }
    return -1;
}

// REQ 3: ANIMATION (everything moves on its own) / REQ 10: TIMER LOOP
void Timer(int value) {
    if (lives > 0 && gameTime > 0 && !levelComplete && !gameWon && !storyScreen) {
        timeCounter++;
        if (timeCounter >= 60) {
            gameTime--;
            timeCounter = 0;
        }
        counter++;
        if (counter >= 60) {
            score++;
            counter = 0;
        }
        for (int i = 0; i < activeObstacleCount; i++) {
            obstacleY[i] -= obstacleSpeed;
            obstacleX[i] += obstacleHorizontalSpeed * obstacleDirection[i];

            // REQ 4: BOUNCE (obstacles bounce off the borders in every level)
            if (obstacleX[i] <= 0) {
                obstacleDirection[i] = 1;
                if (currentLevel == 3) {
                    obstacleDrifting[i] = true;
                }
            }
            if (obstacleX[i] >= 360) {
                obstacleDirection[i] = -1;
                if (currentLevel == 3) {
                    obstacleDrifting[i] = true;
                }
            }
            if (currentLevel == 3 && obstacleDrifting[i]) {
                obstacleAngle[i] += 3;
            }

            if (obstacleY[i] < -70) {
                obstacleY[i] = 800;
                obstacleX[i] = rand() % 360;
                obstacleDirection[i] = (rand() % 2 == 0) ? 1 : -1;
            }
        }

        // REQ 7: COLLISION (bullet vs obstacle)
        if (bulletActive) {
            for (int i = 0; i < activeObstacleCount; i++) {
                if (bulletX < obstacleX[i] + 40 &&
                    bulletX + 8 > obstacleX[i] &&
                    bulletY < obstacleY[i] + 70 &&
                    bulletY + 20 > obstacleY[i])
                {
                    score += 10;

                    obstacleY[i] = 800;
                    obstacleX[i] = rand() % 360;
                    obstacleDirection[i] = (rand() % 2 == 0) ? 1 : -1;

                    bulletActive = false;

                    break;
                }
            }
        }
        // REQ 6: bullet moves while its flag is active
        if (bulletActive) {
            bulletY += bulletSpeed;
            if (bulletY > 800) {
                bulletActive = false;
            }
        }

        // REQ 7: COLLISION (player vs obstacle: lose a life, player flashes red)
        int hitObstacle = checkCollision();
        if (hitObstacle != -1) {
            lives--;
            playerHit = true;
            hitTimer = 0;
            obstacleY[hitObstacle] = 800;
            obstacleX[hitObstacle] = rand() % 360;
            obstacleDirection[hitObstacle] = (rand() % 2 == 0) ? 1 : -1;
        }
        if (playerHit) {
            hitTimer++;

            if (hitTimer >= 30) {
                playerHit = false;
                hitTimer = 0;
            }
        }
    }
    // REQ 10: time out ends the level
    if (gameTime == 0 && lives > 0) {
        levelComplete = true;
    }
    glutPostRedisplay();
    glutTimerFunc(16, Timer, 0);
}

// REQ 5: KEYBOARD CONTROL (letters) / REQ 6: SPACE fires / REQ 12: ENTER and R
void keyboard(unsigned char key, int x, int y) {
    if (lives > 0 && gameTime > 0 && !levelComplete && !gameWon && !storyScreen) {
        switch (key) {
        case 'w':
        case 'W':
            playerY += playerSpeed;
            break;

        case 's':
        case 'S':
            playerY -= playerSpeed;
            break;

        case 'a':
        case 'A':
            playerX -= playerSpeed;
            break;

        case 'd':
        case 'D':
            playerX += playerSpeed;
            break;
        }
    }
    if (playerX < 0) playerX = 0;

    if (playerX > 360) playerX = 360;

    if (playerY < 0) playerY = 0;

    if (playerY > 730) playerY = 730;

    // REQ 12: ENTER starts the game from the story screen
    if (key == 13 && storyScreen) {
        storyScreen = false;
        glutPostRedisplay();
        return;
    }

    if (key == 13 && levelComplete) {
        if (currentLevel < 3) {
            startNextLevel();
        }
        else {
            gameWon = true;
        }

        glutPostRedisplay();
        return;
    }

    if (key == 'r' || key == 'R') {
        resetGame();
        glutPostRedisplay();
        return;
    }

    // REQ 6: ACTION WITH FLAG (shoot only if no bullet is active)
    if (key == ' ' && !bulletActive &&
        lives > 0 && gameTime > 0 &&
        !levelComplete && !gameWon && !storyScreen)
    {
        bulletX = playerX + 16;
        bulletY = playerY + 70;

        bulletActive = true;
    }

    glutPostRedisplay();
}

// REQ 5: KEYBOARD CONTROL (arrow keys), player stays on screen
void specialKeyboard(int key, int x, int y) {
    if (lives > 0 && gameTime > 0 && !levelComplete && !gameWon && !storyScreen) {
        switch (key) {
        case GLUT_KEY_UP:
            playerY += playerSpeed;
            break;

        case GLUT_KEY_DOWN:
            playerY -= playerSpeed;
            break;

        case GLUT_KEY_LEFT:
            playerX -= playerSpeed;
            break;

        case GLUT_KEY_RIGHT:
            playerX += playerSpeed;
            break;
        }
    }
    if (playerX < 0) playerX = 0;

    if (playerX > 360) playerX = 360;

    if (playerY < 0) playerY = 0;

    if (playerY > 730) playerY = 730;


    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(400, 800);
    glutInitWindowPosition(200, 50);
    glutCreateWindow("Dodge Rush");

    srand(time(0));

    glClearColor(0, 0, 0, 0);
    gluOrtho2D(0, 400, 0, 800);
    glutDisplayFunc(display);
    glutTimerFunc(16, Timer, 0);
    glutSpecialFunc(specialKeyboard);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
