#include <GL/glut.h>
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include<windows.h>
#include<cstdio>
#include <GL/gl.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
using namespace std;

// Game state variables
int screenState = 0; // 0=Menu, 1=Level1, 2=Level2, 3=Level3, 4=High Score, 5=Credits, 6=Instructions
int selectedOption = 0; // Menu selection tracker
int timeLeft = 0;         // countdown in seconds
bool timerRunning = false;
int lastTime = 0;         // for tracking elapsed time
int lvl1 = 10;
int lvl2 = 15;
int lvl3 = 20;
bool levelCompleted = false;  // global

// Car variables
float carX = 0.0f;
float carY = 0.0f;
float carAngle = 0.0f;
bool upPressed = false, downPressed = false, leftPressed = false, rightPressed = false;
const float speed = 0.4f;
const float diagMul = 0.7;
const float centerX = 14.5f;
const float centerY = 15.5f;
const float carWidth = 5.0f;
const float carHeight = 9.0f;

// Obstacle rectangle structure and list
struct Rect {
    float minX, minY, maxX, maxY;
};
vector<Rect> staticObstacles; //minX, minY, maxX, maxY
vector<Rect> endPoints; //minX, minY, maxX, maxY
vector<string> highScores;

void resetGame() {
    // Reset car position, angle, speed etc.
    carX = 0.0f;
    carY = 0.0f;
    carAngle = 0.0f;

    upPressed = false;
    downPressed = false;
    leftPressed = false;
    rightPressed = false;
    const float speed = 0.4f;
    const float diagMul = 0.7;
    const float centerX = 14.5f;
    const float centerY = 15.5f;
    const float carWidth = 5.0f;
    const float carHeight = 9.0f;
    endPoints.clear();
}

void initObstaclesLevel1() {
    staticObstacles.clear(); //Do not remove, level switch korle collision problem solve kore

    // === Football field (center green block) ===
    staticObstacles.push_back({18, 15, 62, 55}); // big green rectangle
    staticObstacles.push_back({0, 70, 58, 80});
    staticObstacles.push_back({0, 0, 0, 80});
    staticObstacles.push_back({80, 0, 80, 80});
    staticObstacles.push_back({0, 0, 80, 0});
    // === Optional: Parking lot box (pink) ===
    // staticObstacles.push_back({64, 71, 75, 79})
    //frame
    staticObstacles.push_back({0, 0, 0, 81});
    staticObstacles.push_back({0, 0, 80, 0});
    staticObstacles.push_back({0, 81, 80, 81});
    staticObstacles.push_back({80, 0, 79,81});

}

void initObstaclesLevel2() {
    staticObstacles.clear();
    staticObstacles.push_back({13, 31, 17, 40}); //car2
    staticObstacles.push_back({12, 31, 17, 40}); // Car 2
    staticObstacles.push_back({21, 31, 26, 40}); // Car 3
    staticObstacles.push_back({51, 31, 56, 40}); // Car 4
    staticObstacles.push_back({51, 56, 56, 65}); // Car 5
    staticObstacles.push_back({61, 56, 66, 65}); // Car 6
    staticObstacles.push_back({21, 56, 26, 65}); // Car 7
    staticObstacles.push_back({51, 17, 56, 26}); // Car 8
    staticObstacles.push_back({60, 17, 65, 26}); // Car 9

    // Outer walls in Level 2
    staticObstacles.push_back({5, 5, 10, 10});    // Left wall (bottom part)
    staticObstacles.push_back({5, 20, 10, 75});   // Left wall (top part)
    staticObstacles.push_back({70, 5, 75, 75});  // Right wall
    staticObstacles.push_back({5, 5, 75, 10});   // Bottom wall
    staticObstacles.push_back({5, 70, 75, 75});  // Top wall

    // World boundary (80x80), 1-unit thick walls
    staticObstacles.push_back({0, 0, 80, 1});    // Bottom wall
    staticObstacles.push_back({0, 79, 80, 80});  // Top wall
    staticObstacles.push_back({0, 0, 1, 80});    // Left wall
    staticObstacles.push_back({79, 0, 80, 80});  // Right wall
   //frame
     staticObstacles.push_back({0, 0, 0, 81});
     staticObstacles.push_back({0, 0, 80, 0});
     staticObstacles.push_back({0, 81, 80, 81});
    staticObstacles.push_back({80, 0, 79,81});
}

void initObstaclesLevel3() {
     staticObstacles.clear();

    // Outer walls
    staticObstacles.push_back({9, 12, 10, 70});  // left wall widened from x=9 to x=10
    staticObstacles.push_back({20, 10, 70, 10}); // bottom wall
    staticObstacles.push_back({70, 10, 71, 70}); // right wall widened from x=70 to x=71
    staticObstacles.push_back({10, 70, 70, 70}); // top wall
    // Inner walls
    staticObstacles.push_back({10, 25, 25, 30});
    staticObstacles.push_back({24, 25, 31, 54});
    staticObstacles.push_back({30, 66, 35, 70});
    staticObstacles.push_back({49, 25, 70, 30});
    // Parked cars
    staticObstacles.push_back({31, 33, 40, 38}); // green car
    staticObstacles.push_back({51, 33, 60, 38}); // yellow car
    staticObstacles.push_back({41, 53, 50, 57}); // cyan car
    staticObstacles.push_back({61, 53, 70, 58}); // blue car
    // barriers
     staticObstacles.push_back({70, 61, 80, 66}); // top
     staticObstacles.push_back({19, 0, 25, 10}); // bottom

     //frame
     staticObstacles.push_back({0, 0, 0, 81});
     staticObstacles.push_back({0, 0, 80, 0});
     staticObstacles.push_back({0, 81, 80, 81});
     staticObstacles.push_back({80, 0, 79,81});

}

void initEndPointsLevel1() {
    endPoints.clear();
    endPoints.push_back({73, 75, 73, 80}); // Level 1 parking spot
}

void initEndPointsLevel2() {
    endPoints.clear();
    endPoints.push_back({60, 30, 70, 31}); // Level 2 parking spot (niche)
    endPoints.push_back({10, 64, 20, 65}); //(upore)
}

void initEndPointsLevel3() {
    endPoints.clear();
    endPoints.push_back({10, 30, 20, 31}); // Level 3 parking spot
}


// Rectangle collision check (AABB technique)
bool isColliding(Rect a, Rect b) {
    return !(a.maxX < b.minX || a.minX > b.maxX || a.maxY < b.minY || a.minY > b.maxY); // True if a is NOT completely to the left, right, below or above b
}

void saveScore(int level, int timeTaken) {
    ofstream out("D:/AIUB/7. Summer 2025/Final/CG/Project/highscores.txt", ios::app); // Adds to existing text file
    if (out.is_open()) {
        out << "Level " << level << " - " << timeTaken << " seconds" << endl;
        out.close();
        cout << "Score saved!" << endl;   // For checking, shows on terminal not frame
    } else {
        cout << "Could not open highscores.txt" << endl;
    }
}

void loadScores() {
    highScores.clear(); // Overlap kore
    ifstream in("D:/AIUB/7. Summer 2025/Final/CG/Project/highscores.txt");
    string line;
    while (getline(in, line)) {
        highScores.push_back(line); //Adds at the end
    }
    in.close();
}

// Check collision for car at proposed position
bool checkCollision(float proposedCarX, float proposedCarY) {
    Rect carBox = {
        12.0f + proposedCarX, //left
        11.0f + proposedCarY, //bottom
        12.0f + proposedCarX + carWidth, //right
        11.0f + proposedCarY + carHeight}; //top

    for (size_t i = 0; i < staticObstacles.size(); ++i) {
        const Rect& obs = staticObstacles[i];
        if (isColliding(carBox, obs))
            return true;
    }

    return false;
}

bool checkEndPoint(float carXpos, float carYpos) {
    Rect carBox = {
        12.0f + carXpos,
        11.0f + carYpos,
        12.0f + carXpos + carWidth,
        11.0f + carYpos + carHeight
    };

    for (size_t i = 0; i < endPoints.size(); ++i) {
        const Rect& end = endPoints[i];
        if (isColliding(carBox, end)) {
            int timeTaken = 0;
            if (screenState == 1) timeTaken = lvl1 - timeLeft;
            else if (screenState == 2) timeTaken = lvl2 - timeLeft;
            else if (screenState == 3) timeTaken = lvl3 - timeLeft;
            saveScore(screenState, timeTaken);
            levelCompleted = true;   // prevent duplicate saves, problem solved
            return true;
        }
    }

    return false;
}


void init() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 80.0, 0.0, 80.0);
    initObstaclesLevel1();
    initObstaclesLevel2();
    initObstaclesLevel3();
}

void renderBitmapString(float x, float y, float z, void* font, const char* string) {
    glRasterPos3f(x, y, z);
    while (*string) {
        glutBitmapCharacter(font, *string++);
    }
}

void drawMenuScreen() {
    glClearColor(0.5f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 80.0, 0.0, 80.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glColor3f(1, 1, 1);
    renderBitmapString(35, 65, 0, GLUT_BITMAP_TIMES_ROMAN_24, "2D Parking Game");

    const char* labels[] = {"Level 1", "Level 2", "Level 3", "High Score", "Credits", "Instructions"};
    float yStart = 55.0f;
    for(int i=0; i<6; i++) {
        if(i == selectedOption)
            glColor3f(1.0f,0.8f,0.0f); //yellow
        else
            glColor3f(1.0f,1.0f,1.0f); //white
        renderBitmapString(37, yStart - i*5, 0, GLUT_BITMAP_TIMES_ROMAN_24, labels[i]);
    }
}

void drawMovingCar() {
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glPushMatrix();
    glTranslatef(carX + centerX, carY + centerY, 0.0f);
    glRotatef(carAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-centerX, -centerY, 0.0f); //Center shifting

    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2i(12, 20); //a
        glVertex2i(17, 20); //b
        glVertex2i(17, 17); //f
        glVertex2i(12, 17); //e
    glEnd();

    glColor3f(0.5f, 0.8f, 0.9f);
    glBegin(GL_QUADS);
        glVertex2i(17, 17); //f
        glVertex2i(12, 17); //e
        glVertex2i(12, 11); //c
        glVertex2i(17, 11); //d
    glEnd();

    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
        glVertex2i(12, 17); //e
        glVertex2i(17, 11); //d
        glVertex2i(17, 17); //f
        glVertex2i(12, 11); //c
    glEnd();

    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
        glVertex2i(12, 17); //e
        glVertex2i(17, 11); //d
        glVertex2i(17, 17); //f
        glVertex2i(12, 11); //c
    glEnd();

        glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2i(16, 16); //h
        glVertex2i(13, 16); //g
        glVertex2i(13, 12); //i
        glVertex2i(16, 12); //j
    glEnd();

    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
        glVertex2i(12, 17); //e
        glVertex2i(12, 11); //c
        glVertex2i(12, 17); //e
        glVertex2i(17, 17); //f
        glVertex2i(12, 11); //c
        glVertex2i(17, 11); //d
        glVertex2i(17, 11); //d
        glVertex2i(17, 17); //f
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POINTS);
        glVertex2i(13, 20);
        glVertex2i(16, 20);
    glEnd();

    glPopMatrix();
}

// Level 1
void drawLevel1Screen() {
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // ============================
    // DRAWING THE ROAD SECTIONS
    // ============================
    glColor3f(0.4f, 0.4f, 0.4f); // Gray road
    glBegin(GL_QUADS); // Left vertical road
        glVertex2i(0, 0);
        glVertex2i(20, 0);
        glVertex2i(20, 70);
        glVertex2i(0, 70);
    glEnd();

    glBegin(GL_QUADS); // Top horizontal road
        glVertex2i(0, 55);
        glVertex2i(80, 55);
        glVertex2i(80, 70);
        glVertex2i(0, 70);
    glEnd();

    glBegin(GL_QUADS); // Bottom horizontal road
        glVertex2i(0, 0);
        glVertex2i(80, 0);
        glVertex2i(80, 15);
        glVertex2i(0, 15);
    glEnd();

    glBegin(GL_QUADS); // Right vertical road
        glVertex2i(60, 0);
        glVertex2i(80, 0);
        glVertex2i(80, 55);
        glVertex2i(60, 55);
    glEnd();
/*
    // ============================
    // CAR (Bottom-left corner)
    // ============================
    glColor3f(1.0f, 0.0f, 0.0f); // Car top (red)
    glBegin(GL_QUADS);
        glVertex2i(2, 10);
        glVertex2i(7, 10);
        glVertex2i(7, 7);
        glVertex2i(2, 7);
    glEnd();

    glColor3f(0.5f, 0.8f, 0.9f); // Car body (cyan/blue)
    glBegin(GL_QUADS);
        glVertex2i(2, 7);
        glVertex2i(7, 7);
        glVertex2i(7, 1);
        glVertex2i(2, 1);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f); // Car detailing lines
    glBegin(GL_LINES);
        glVertex2i(2, 7); glVertex2i(7, 1);
        glVertex2i(7, 7); glVertex2i(2, 1);
    glEnd();

        glColor3f(1.0f, 0.0f, 0.0f); // Car bottom rectangle
    glBegin(GL_QUADS);
        glVertex2i(6, 2);
        glVertex2i(6, 6);
        glVertex2i(3, 6);
        glVertex2i(3, 2);
    glEnd();
*/

    // ============================
    // ROAD DIVIDERS (White dashed lines)
    // ============================
    glColor3f(0.95f, 0.95f, 0.95f);
    glBegin(GL_LINES);
        // Vertical divider (left road)
        glVertex2i(8, 15); glVertex2i(8, 20);
        glVertex2i(8, 25); glVertex2i(8, 30);
        glVertex2i(8, 35); glVertex2i(8, 40);
        glVertex2i(8, 45); glVertex2i(8, 50);
        glVertex2i(8, 55); glVertex2i(8, 60);

        // Top road divider
        glVertex2i(10, 63); glVertex2i(15, 63);
        glVertex2i(20, 63); glVertex2i(25, 63);
        glVertex2i(30, 63); glVertex2i(35, 63);
        glVertex2i(40, 63); glVertex2i(45, 63);
        glVertex2i(50, 63); glVertex2i(55, 63);
        glVertex2i(60, 63); glVertex2i(65, 63);

        // Bottom road divider
        glVertex2i(10, 7); glVertex2i(15, 7);
        glVertex2i(20, 7); glVertex2i(25, 7);
        glVertex2i(30, 7); glVertex2i(35, 7);
        glVertex2i(40, 7); glVertex2i(45, 7);
        glVertex2i(50, 7); glVertex2i(55, 7);
        glVertex2i(60, 7); glVertex2i(65, 7);

        // Right road divider
        glVertex2i(70, 8); glVertex2i(70, 13);
        glVertex2i(70, 18); glVertex2i(70, 23);
        glVertex2i(70, 28); glVertex2i(70, 33);
        glVertex2i(70, 38); glVertex2i(70, 43);
        glVertex2i(70, 48); glVertex2i(70, 53);
        glVertex2i(70, 58);
         glVertex2i(70, 63);
    glEnd();


// FOOTBALL FIELD (Inside Middle Block)
// ============================

// Field background (green)
glColor3f(0.0f, 0.6f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(20, 15);
    glVertex2i(60, 15);
    glVertex2i(60, 55);
    glVertex2i(20, 55);
glEnd();

// Outer boundary (white lines)
glColor3f(1.0f, 1.0f, 1.0f);
glBegin(GL_LINE_LOOP);
    glVertex2i(20, 15);
    glVertex2i(60, 15);
    glVertex2i(60, 55);
    glVertex2i(20, 55);
glEnd();

// Halfway line
glBegin(GL_LINES);
    glVertex2i(40, 15);
    glVertex2i(40, 55);
glEnd();

// Center circle
glBegin(GL_LINE_LOOP);
    glVertex2i(37, 33);
    glVertex2i(43, 33);
    glVertex2i(43, 37);
    glVertex2i(37, 37);
glEnd();

// Left penalty box
glBegin(GL_LINE_LOOP);
    glVertex2i(20, 25);
    glVertex2i(28, 25);
    glVertex2i(28, 45);
    glVertex2i(20, 45);
glEnd();

// Right penalty box
glBegin(GL_LINE_LOOP);
    glVertex2i(52, 25);
    glVertex2i(60, 25);
    glVertex2i(60, 45);
    glVertex2i(52, 45);
glEnd();


// ============================
// PARKING LOT STRIP (Top Outside Road)
// ============================
glColor3f(0.2f, 0.2f, 0.2f); // Dark strip base
glBegin(GL_QUADS);
    glVertex2i(0, 70);
    glVertex2i(80, 70);
    glVertex2i(80, 80);
    glVertex2i(0, 80);
glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
        // Vertical divider (left road)
        glVertex2i(0, 70); glVertex2i(80, 70);
           glEnd();

            glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
        // allowed path
        glVertex2i(61, 70); glVertex2i(77, 70);
           glEnd();

            // PARKING LOT (Top-right) ///////////////////////End Point

    glColor3f(0.8f, 0.0f, 0.5f);
    glBegin(GL_QUADS);
        glVertex2i(64, 71);
        glVertex2i(75, 71);
        glVertex2i(75, 79);
        glVertex2i(64, 79);
    glEnd();

// --- Police Barricade (Vertical, beside yellow car, shifted +3 in X) ---
glColor3f(0.1f, 0.1f, 0.1f); // Outline/Border (dark)
glBegin(GL_QUADS);
    glVertex2i(56, 80); glVertex2i(58, 80);
    glVertex2i(58, 70); glVertex2i(56, 70);
glEnd();

glColor3f(1.0f, 1.0f, 1.0f); // Barricade stripes (white)
glBegin(GL_QUADS);
    glVertex2i(56, 79); glVertex2i(57, 79);
    glVertex2i(57, 77); glVertex2i(56, 77);
glEnd();

glColor3f(1.0f, 1.0f, 0.0f); // Barricade stripes (yellow)
glBegin(GL_QUADS);
    glVertex2i(57, 77); glVertex2i(58, 77);
    glVertex2i(58, 74); glVertex2i(57, 74);
glEnd();

glColor3f(1.0f, 1.0f, 1.0f); // Barricade stripes (white)
glBegin(GL_QUADS);
    glVertex2i(56, 74); glVertex2i(57, 74);
    glVertex2i(57, 71); glVertex2i(56, 71);
glEnd();



// ============================
// Cars inside parking lot
// ============================

// --- Car 1 (Red, Vertical) ---
glColor3f(1.0f, 0.0f, 0.0f); // Top
glBegin(GL_QUADS);
    glVertex2i(5, 79); glVertex2i(10, 79);
    glVertex2i(10, 76); glVertex2i(5, 76);
glEnd();

glColor3f(0.5f, 0.8f, 0.9f); // Body
glBegin(GL_QUADS);
    glVertex2i(5, 76); glVertex2i(10, 76);
    glVertex2i(10, 71); glVertex2i(5, 71);
glEnd();

glColor3f(0.0f, 0.0f, 0.0f); // Lines
glBegin(GL_LINES);
    glVertex2i(5, 76); glVertex2i(10, 71);
    glVertex2i(10, 76); glVertex2i(5, 71);
glEnd();

glColor3f(1.0f, 0.0f, 0.0f); // Bottom
glBegin(GL_QUADS);
    glVertex2i(6, 72); glVertex2i(9, 72);
    glVertex2i(9, 75); glVertex2i(6, 75);
glEnd();


// --- Car 2 (Blue, Vertical) ---
glColor3f(0.0f, 0.0f, 1.0f); // Top
glBegin(GL_QUADS);
    glVertex2i(15, 79); glVertex2i(20, 79);
    glVertex2i(20, 76); glVertex2i(15, 76);
glEnd();

glColor3f(0.5f, 0.9f, 0.6f); // Body
glBegin(GL_QUADS);
    glVertex2i(15, 76); glVertex2i(20, 76);
    glVertex2i(20, 71); glVertex2i(15, 71);
glEnd();

glColor3f(0.0f, 0.0f, 0.0f); // Lines
glBegin(GL_LINES);
    glVertex2i(15, 76); glVertex2i(20, 71);
    glVertex2i(20, 76); glVertex2i(15, 71);
glEnd();

glColor3f(0.0f, 0.0f, 1.0f); // Bottom
glBegin(GL_QUADS);
    glVertex2i(16, 72); glVertex2i(16, 75);
    glVertex2i(19, 75); glVertex2i(19, 72);
glEnd();


// --- Car 3 (Green, Horizontal) ---
glColor3f(0.0f, 1.0f, 0.0f); // Top
glBegin(GL_QUADS);
    glVertex2i(30, 78); glVertex2i(33, 78);
    glVertex2i(33, 73); glVertex2i(30, 73);
glEnd();

glColor3f(0.9f, 0.8f, 0.4f); // Body
glBegin(GL_QUADS);
    glVertex2i(33, 78); glVertex2i(38, 78);
    glVertex2i(38, 73); glVertex2i(33, 73);
glEnd();

glColor3f(0.0f, 0.0f, 0.0f); // Lines
glBegin(GL_LINES);
    glVertex2i(33, 78); glVertex2i(38, 73);
    glVertex2i(38, 78); glVertex2i(33, 73);
glEnd();

glColor3f(0.0f, 1.0f, 0.0f); // Bottom
glBegin(GL_QUADS);
    glVertex2i(34, 74); glVertex2i(37, 74);
    glVertex2i(37, 77); glVertex2i(34, 77);
glEnd();


// --- Car 4 (Yellow, Horizontal) ---
glColor3f(1.0f, 1.0f, 0.0f); // Top
glBegin(GL_QUADS);
    glVertex2i(45, 78); glVertex2i(48, 78);
    glVertex2i(48, 73); glVertex2i(45, 73);
glEnd();

glColor3f(0.8f, 0.5f, 0.2f); // Body
glBegin(GL_QUADS);
    glVertex2i(48, 78); glVertex2i(53, 78);
    glVertex2i(53, 73); glVertex2i(48, 73);
glEnd();

glColor3f(0.0f, 0.0f, 0.0f); // Lines
glBegin(GL_LINES);
    glVertex2i(48, 78); glVertex2i(53, 73);
    glVertex2i(53, 78); glVertex2i(48, 73);
glEnd();

glColor3f(1.0f, 1.0f, 0.0f); // Bottom
glBegin(GL_QUADS);
    glVertex2i(49, 74); glVertex2i(52, 74);
    glVertex2i(52, 77); glVertex2i(49, 77);
glEnd();

// ============================
// Police Barricade (between 2nd vertical car & 3rd horizontal car)
// ============================

glColor3f(1.0f, 1.0f, 0.0f); // Yellow barricade base
glBegin(GL_QUADS);
    glVertex2i(22, 70);
    glVertex2i(28, 70);
    glVertex2i(28, 74);
    glVertex2i(22, 74);
glEnd();

glColor3f(0.0f, 0.0f, 0.0f); // Black stripe (left)
glBegin(GL_QUADS);
    glVertex2i(22, 70);
    glVertex2i(24, 70);
    glVertex2i(24, 74);
    glVertex2i(22, 74);
glEnd();

glColor3f(0.0f, 0.0f, 0.0f); // Black stripe (right)
glBegin(GL_QUADS);
    glVertex2i(26, 70);
    glVertex2i(28, 70);
    glVertex2i(28, 74);
    glVertex2i(26, 74);
glEnd();
    renderBitmapString(30.0f, 60.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Press 'M' to go back to Menu");
    renderBitmapString(5, 75, 0, GLUT_BITMAP_HELVETICA_18, ("Time: " + to_string(timeLeft)).c_str());
    drawMovingCar();
}

// Level 2
void drawLevel2Screen() {
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);


    //background
    glColor3f(0.56f, 72.0f, 0.33f);
    glBegin(GL_QUADS);
        glVertex2i(0, 80);
        glVertex2i(80, 80);
        glVertex2i(80, 0);
        glVertex2i(0, 0);
    glEnd();



// Outer Walls
glColor3f(0.6f, 0.1f, 0.1f); // Brick red

glBegin(GL_QUADS);
// LEFT WALL
glVertex2i(5, 5);
glVertex2i(10, 5);
glVertex2i(10, 75);
glVertex2i(5, 75);

// RIGHT WALL
glVertex2i(70, 5);
glVertex2i(75, 5);
glVertex2i(75, 75);
glVertex2i(70, 75);

// BOTTOM WALL
glVertex2i(5, 5);
glVertex2i(75, 5);
glVertex2i(75, 10);
glVertex2i(5, 10);

// TOP WALL
glVertex2i(5, 70);
glVertex2i(75, 70);
glVertex2i(75, 75);
glVertex2i(5, 75);
glEnd();


// Inner Walls
glBegin(GL_QUADS);
// INNER WALL 1
glVertex2i(20, 20);
glVertex2i(25, 20);
glVertex2i(25, 60);
glVertex2i(20, 60);

// INNER WALL 2
glVertex2i(40, 30);
glVertex2i(45, 30);
glVertex2i(45, 55);
glVertex2i(40, 55);
glEnd();


//black borders for outer walls
glColor3f(0.0f, 0.0f, 0.0f);
glLineWidth(2);

glBegin(GL_LINES);
// LEFT WALL
glVertex2i(5, 5);
glVertex2i(5, 75);
glVertex2i(5, 75);
glVertex2i(10, 75);
glVertex2i(10, 75);
glVertex2i(10, 5);
glVertex2i(10, 5);
glVertex2i(5, 5);

// RIGHT WALL
glVertex2i(70, 5);
glVertex2i(70, 75);
glVertex2i(70, 75);
glVertex2i(75, 75);
glVertex2i(75, 75);
glVertex2i(75, 5);
glVertex2i(75, 5);
glVertex2i(70, 5);

// BOTTOM WALL
glVertex2i(5, 5);
glVertex2i(75, 5);
glVertex2i(75, 5);
glVertex2i(75, 10);
glVertex2i(75, 10);
glVertex2i(5, 10);
glVertex2i(5, 10);
glVertex2i(5, 5);

// TOP WALL
glVertex2i(5, 70);
glVertex2i(75, 70);
glVertex2i(75, 70);
glVertex2i(75, 75);
glVertex2i(75, 75);
glVertex2i(5, 75);
glVertex2i(5, 75);
glVertex2i(5, 70);
glEnd();


// black borders for inner walls

glBegin(GL_LINES);
// INNER WALL 1
glVertex2i(20, 20);
glVertex2i(20, 60);
glVertex2i(20, 60);
glVertex2i(25, 60);
glVertex2i(25, 60);
glVertex2i(25, 20);
glVertex2i(25, 20);
glVertex2i(20, 20);

// INNER WALL 2
glVertex2i(40, 30);
glVertex2i(40, 55);
glVertex2i(40, 55);
glVertex2i(45, 55);
glVertex2i(45, 55);
glVertex2i(45, 30);
glVertex2i(45, 30);
glVertex2i(40, 30);


//texture

glVertex2i(10, 7);
glVertex2i(70, 7);

glVertex2i(73, 10);
glVertex2i(73, 70);

glVertex2i(70, 73);
glVertex2i(10, 73);

glVertex2i(7, 20);
glVertex2i(7, 70);


//terxture diagonal

glVertex2i(5, 5);
glVertex2i(10, 10);


glVertex2i(70, 10);
glVertex2i(75, 5);

glVertex2i(5, 75);
glVertex2i(10, 70);

glVertex2i(70, 70);
glVertex2i(75, 75);


//texture loop lines

for (int x = 10; x <= 70; x += 5) {  // lower wall
    glBegin(GL_LINES);
        glVertex2i(x, 5);
        glVertex2i(x, 10);
    glEnd();
}


for (int x = 10; x <= 70; x += 5) {  //upper wall
    glBegin(GL_LINES);
        glVertex2i(x, 70);
        glVertex2i(x, 75);
    glEnd();
}



for (int y = 10; y <= 70; y += 5) {  // right wall
    glBegin(GL_LINES);
        glVertex2i(70, y);
        glVertex2i(75, y);
    glEnd();
}



for (int y = 20; y <= 70; y += 5) {  //left wall
    glBegin(GL_LINES);
        glVertex2i(5, y);
        glVertex2i(10, y);
    glEnd();
}


glEnd();
glLineWidth(1);



//entrance clear

glColor3f(0.0f, 1.0f, 0.0f);  // light beige
    glBegin(GL_QUADS);
        glVertex2i(0, 10);
        glVertex2i(10, 10);
        glVertex2i(10, 20);
        glVertex2i(0, 20);
    glEnd();




    //background parking

    glColor3f(0.4f, 0.45f, 0.5f);  // light beige
    glBegin(GL_QUADS);
        glVertex2i(10, 70);
        glVertex2i(70, 70);
        glVertex2i(70, 10);
        glVertex2i(10, 10);
    glEnd();

    //road

glColor3f(0.2f, 0.2f, 0.2f);  // dark gray road base

// Horizontal bottom road
glBegin(GL_QUADS);
    glVertex2i(0, 20);
    glVertex2i(0, 10);
    glVertex2i(50, 10);
    glVertex2i(50, 20);
glEnd();

// Vertical road
glBegin(GL_QUADS);
    glVertex2i(30, 20);
    glVertex2i(30, 70);
    glVertex2i(50, 70);
    glVertex2i(50, 20);
glEnd();

// Top horizontal road
glBegin(GL_QUADS);
    glVertex2i(10, 52);
    glVertex2i(10, 42);
    glVertex2i(70, 42);
    glVertex2i(70, 52);
glEnd();

//  White line
glColor3f(1.0f, 1.0f, 1.0f);  // white dashed lines

// center line
for (int x = 0; x < 42; x += 6) {
    glBegin(GL_LINES);
        glVertex2i(x, 15);
        glVertex2i(x + 3, 15);
    glEnd();
}

// Center line
for (int y = 16; y < 68; y += 6) {
    glBegin(GL_LINES);
        glVertex2i(40, y);
        glVertex2i(40, y + 3);
    glEnd();
}

// Center line on top
for (int x = 12; x < 68; x += 6) {
    glBegin(GL_LINES);
        glVertex2i(x, 47);
        glVertex2i(x + 3, 47);
    glEnd();
}



glLineWidth(5.0f); //thicccc line

glColor3f(1.0f, 1.0f, 0.0f);  // yellow

// Side lines
glBegin(GL_LINES);
    glVertex2i(10, 11);  // bottom edge thikase
    glVertex2i(49, 11);
    glVertex2i(10, 19);  // top edge
    glVertex2i(31, 19);
glEnd();

// Side lines on vertical road
glBegin(GL_LINES);
    glVertex2i(31, 19);  // left edge
    glVertex2i(31, 43);
    glVertex2i(49, 11);  // right edge
    glVertex2i(49, 43);
glEnd();

// Side lines on top horizontal road
glBegin(GL_LINES);
    glVertex2i(10, 43);  // bottom edge
    glVertex2i(31, 43);
    glVertex2i(10, 51);  // top edge
    glVertex2i(31, 51);
glEnd();

// top road

glBegin(GL_LINES);
    glVertex2i(31, 51);
    glVertex2i(31, 70);
    glVertex2i(49, 43);
    glVertex2i(70, 43);

    glVertex2i(49, 51);
    glVertex2i(49, 70);
    glVertex2i(49, 51);
    glVertex2i(70, 51);

glEnd();

glLineWidth(1.0f); //thin again

//finish of the road part



// endpoint
glColor3f(1.0f, 1.0f, 0.0f);
glLineWidth(3.0f);
glBegin(GL_LINE_LOOP);
    glVertex2i(60, 40);
    glVertex2i(70, 40);
    glVertex2i(70, 30);
    glVertex2i(60, 30);
glEnd();

// Inner fill
glColor3f(0.3f, 0.3f, 0.3f);
glBegin(GL_QUADS);
    glVertex2i(60, 40);
    glVertex2i(70, 40);
    glVertex2i(70, 30);
    glVertex2i(60, 30);
glEnd();

// Parking 1
glColor3f(1.0f, 1.0f, 0.0f);  // Same as border
glLineWidth(2.0f);
glBegin(GL_LINES);
    glVertex2i(63, 32);
    glVertex2i(63, 38);  // vertical stroke
    glVertex2i(63, 38);
    glVertex2i(67, 38);  // top of P
    glVertex2i(67, 38);
    glVertex2i(67, 35);  // side
    glVertex2i(67, 35);
    glVertex2i(63, 35);  // bottom of P loop
glEnd();


// Parking 2

// Outer border
glColor3f(0.0f, 1.0f, 1.0f);
glLineWidth(3.0f);
glBegin(GL_LINE_LOOP);
    glVertex2i(10, 65);
    glVertex2i(20, 65);
    glVertex2i(20, 55);
    glVertex2i(10, 55);
glEnd();

// Inner fill
glColor3f(0.3f, 0.3f, 0.3f);
glBegin(GL_QUADS);
    glVertex2i(10, 65);
    glVertex2i(20, 65);
    glVertex2i(20, 55);
    glVertex2i(10, 55);
glEnd();


glColor3f(0.0f, 1.0f, 1.0f);  // Same as border
glLineWidth(2.0f);
glBegin(GL_LINES);
    glVertex2i(13, 57);
    glVertex2i(13, 63);  // vertical stroke
    glVertex2i(13, 63);
    glVertex2i(17, 63);  // top of P
    glVertex2i(17, 63);
    glVertex2i(17, 60);  // side
    glVertex2i(17, 60);
    glVertex2i(13, 60);  // bottom of P loop



glEnd();

glLineWidth(1.0f);  // Reset line width back to default




// roadblock

// Side poles (black)
glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(30, 70);  // Left pole
    glVertex2i(32, 70);
    glVertex2i(32, 66);
    glVertex2i(30, 66);

    glVertex2i(48, 70);  // Right pole
    glVertex2i(50, 70);
    glVertex2i(50, 66);
    glVertex2i(48, 66);
glEnd();

// Barrier stripes


// Yellow base
glColor3f(1.0f, 1.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(32, 69);
    glVertex2i(48, 69);
    glVertex2i(48, 67);
    glVertex2i(32, 67);
glEnd();

// White stripes (overlay)
glColor3f(1.0f, 1.0f, 1.0f);

// First white stripe (x = 36 to 40)
glBegin(GL_QUADS);
    glVertex2i(36, 69);
    glVertex2i(40, 69);
    glVertex2i(40, 67);
    glVertex2i(36, 67);
glEnd();

// Second white stripe (x = 44 to 48)
glBegin(GL_QUADS);
    glVertex2i(44, 69);
    glVertex2i(48, 69);
    glVertex2i(48, 67);
    glVertex2i(44, 67);
glEnd();


// Black outline around the barrier
glColor3f(0.0f, 0.0f, 0.0f);
glLineWidth(2.0f);
glBegin(GL_LINE_LOOP);
    glVertex2i(32, 69);
    glVertex2i(48, 69);
    glVertex2i(48, 67);
    glVertex2i(32, 67);
glEnd();
glLineWidth(1.0f);  // Reset




//left roadblock
// Side poles (black)
glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(70, 50);  //  pole 1
    glVertex2i(70, 52);
    glVertex2i(67, 52);
    glVertex2i(67, 50);
glEnd();

glBegin(GL_QUADS);
    glVertex2i(70, 44);  // pole 2
    glVertex2i(70, 42);
    glVertex2i(67, 42);
    glVertex2i(67, 44);
glEnd();

// Yellow base bar
glColor3f(1.0f, 1.0f, 0.0f); // Yellow
glBegin(GL_QUADS);
    glVertex2i(68, 44);
    glVertex2i(70, 44);
    glVertex2i(70, 50);
    glVertex2i(68, 50);
glEnd();

glColor3f(1.0f, 1.0f, 1.0f); // white 1
glLineWidth(2.0f);
glBegin(GL_QUADS);
    glVertex2i(68, 45);
    glVertex2i(68, 46);
    glVertex2i(70, 46);
    glVertex2i(70, 45);
glEnd();

glColor3f(1.0f, 1.0f, 1.0f); // white 2
glLineWidth(2.0f);
glBegin(GL_QUADS);
    glVertex2i(68, 48);
    glVertex2i(68, 49);
    glVertex2i(70, 49);
    glVertex2i(70, 48);
glEnd();

// Black border around yellow bar
glColor3f(0.0f, 0.0f, 0.0f);
glLineWidth(2.0f);
glBegin(GL_LINE_LOOP);
    glVertex2i(68, 44);
    glVertex2i(70, 44);
    glVertex2i(70, 50);
    glVertex2i(68, 50);
glEnd();
glLineWidth(1.0f);  // Reset



//right roadblock



// Side poles (black)
glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(13, 50);  //  pole 1
    glVertex2i(13, 52);
    glVertex2i(10, 52);
    glVertex2i(10, 50);
glEnd();

glBegin(GL_QUADS);
    glVertex2i(13, 44);  // pole 2
    glVertex2i(13, 42);
    glVertex2i(10, 42);
    glVertex2i(10, 44);
glEnd();

// Yellow base bar
glColor3f(1.0f, 1.0f, 0.0f); // Yellow
glBegin(GL_QUADS);
    glVertex2i(10, 44);
    glVertex2i(12, 44);
    glVertex2i(12, 50);
    glVertex2i(10, 50);
glEnd();

glColor3f(1.0f, 1.0f, 1.0f); // white
glLineWidth(2.0f);
glBegin(GL_QUADS);
    glVertex2i(10, 45);
    glVertex2i(10, 46);
    glVertex2i(12, 46);
    glVertex2i(12, 45);
glEnd();

glColor3f(1.0f, 1.0f, 1.0f); // white
glLineWidth(2.0f);
glBegin(GL_QUADS);
    glVertex2i(10, 48);
    glVertex2i(10, 49);
    glVertex2i(12, 49);
    glVertex2i(12, 48);
glEnd();

// Black border around yellow bar
glColor3f(0.0f, 0.0f, 0.0f);
glLineWidth(2.0f);
glBegin(GL_LINE_LOOP);
    glVertex2i(10, 44);
    glVertex2i(12, 44);
    glVertex2i(12, 50);
    glVertex2i(10, 50);
glEnd();
glLineWidth(1.0f);  // Reset

    // -------- CAR 1 --------
//    glColor3f(1.0f, 0.0f, 0.0f);  // changed to bright red
//    glBegin(GL_QUADS);
//        glVertex2i(20, 18);
//        glVertex2i(20, 13);
//        glVertex2i(17, 13);
//        glVertex2i(17, 18);
//    glEnd();
//
//    glColor3f(0.0f, 0.5f, 1.0f);  // changed to medium blue windows
//    glBegin(GL_QUADS);
//        glVertex2i(17, 13);
//        glVertex2i(17, 18);
//        glVertex2i(11, 18);
//        glVertex2i(11, 13);
//    glEnd();
//
//    glColor3f(1.0f, 0.0f, 0.0f);  // red
//    glBegin(GL_LINES);
//        glVertex2i(17, 18);
//        glVertex2i(11, 13);
//        glVertex2i(17, 13);
//        glVertex2i(11, 18);
//    glEnd();
//
//    glColor3f(0.0f, 0.0f, 0.0f);  // black border lines
//    glBegin(GL_LINES);
//        glVertex2i(17, 18);
//        glVertex2i(11, 13);
//        glVertex2i(17, 13);
//        glVertex2i(11, 18);
//        glVertex2i(17, 18);
//        glVertex2i(11, 18);
//        glVertex2i(17, 13);
//        glVertex2i(20, 13);
//        glVertex2i(11, 13);
//        glVertex2i(20, 13);
//        glVertex2i(11, 18);
//        glVertex2i(20, 18);
//    glEnd();
//
//    glColor3f(1.0f, 0.0f, 0.0f);  // red
//    glBegin(GL_QUADS);
//        glVertex2i(16, 14);
//        glVertex2i(16, 17);
//        glVertex2i(12, 17);
//        glVertex2i(12, 14);
//    glEnd();
//
//    glColor3f(0.0f, 0.0f, 0.0f);  // black wheels
//    glBegin(GL_POINTS);
//        glVertex2i(19, 19);
//        glVertex2i(14, 19);
//    glEnd();

    // -------- CAR 2 --------
    glColor3f(0.0f, 0.7f, 0.0f);  // changed to dark green body
    glBegin(GL_QUADS);
        glVertex2i(12, 40);
        glVertex2i(17, 40);
        glVertex2i(17, 37);
        glVertex2i(12, 37);
    glEnd();

    glColor3f(0.4f, 1.0f, 0.4f);  // bright light green windows
    glBegin(GL_QUADS);
        glVertex2i(17, 37);
        glVertex2i(12, 37);
        glVertex2i(12, 31);
        glVertex2i(17, 31);
    glEnd();

    glColor3f(0.0f, 0.7f, 0.0f);  // dark green
    glBegin(GL_LINES);
        glVertex2i(12, 37);
        glVertex2i(17, 31);
        glVertex2i(17, 37);
        glVertex2i(12, 31);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);  // black border lines
    glBegin(GL_LINES);
        glVertex2i(12, 37);
        glVertex2i(17, 31);
        glVertex2i(17, 37);
        glVertex2i(12, 31);
        glVertex2i(12, 37);
        glVertex2i(12, 31);
        glVertex2i(12, 37);
        glVertex2i(17, 37);
        glVertex2i(12, 31);
        glVertex2i(17, 31);
        glVertex2i(17, 31);
        glVertex2i(17, 37);
    glEnd();

    glColor3f(0.0f, 0.7f, 0.0f);  // dark green
    glBegin(GL_QUADS);
        glVertex2i(16, 36);
        glVertex2i(13, 36);
        glVertex2i(13, 32);
        glVertex2i(16, 32);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);  // black wheels
    glBegin(GL_POINTS);
        glVertex2i(13, 40);
        glVertex2i(16, 40);
    glEnd();

    // -------- CAR 3 --------
    glColor3f(0.0f, 0.0f, 0.7f);  // dark blue body
    glBegin(GL_QUADS);
        glVertex2i(21, 40);
        glVertex2i(26, 40);
        glVertex2i(26, 37);
        glVertex2i(21, 37);
    glEnd();

    glColor3f(0.0f, 1.0f, 1.0f);  // cyan windows
    glBegin(GL_QUADS);
        glVertex2i(26, 37);
        glVertex2i(21, 37);
        glVertex2i(21, 31);
        glVertex2i(26, 31);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.7f);  // dark blue
    glBegin(GL_LINES);
        glVertex2i(21, 37);
        glVertex2i(26, 31);
        glVertex2i(26, 37);
        glVertex2i(21, 31);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);  // black border lines
    glBegin(GL_LINES);
        glVertex2i(21, 37);
        glVertex2i(26, 31);
        glVertex2i(26, 37);
        glVertex2i(21, 31);
        glVertex2i(21, 37);
        glVertex2i(21, 31);
        glVertex2i(21, 37);
        glVertex2i(26, 37);
        glVertex2i(21, 31);
        glVertex2i(26, 31);
        glVertex2i(26, 31);
        glVertex2i(26, 37);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.7f);  // dark blue
    glBegin(GL_QUADS);
        glVertex2i(25, 36);
        glVertex2i(22, 36);
        glVertex2i(22, 32);
        glVertex2i(25, 32);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);  // black wheels
    glBegin(GL_POINTS);
        glVertex2i(22, 40);
        glVertex2i(25, 40);
    glEnd();

    // -------- CAR 4 --------
    glColor3f(1.0f, 0.5f, 0.0f);  // orange body
    glBegin(GL_QUADS);
        glVertex2i(51, 40);
        glVertex2i(56, 40);
        glVertex2i(56, 37);
        glVertex2i(51, 37);
    glEnd();

    glColor3f(1.0f, 1.0f, 0.0f);  // yellow windows
    glBegin(GL_QUADS);
        glVertex2i(56, 37);
        glVertex2i(51, 37);
        glVertex2i(51, 31);
        glVertex2i(56, 31);
    glEnd();

    glColor3f(1.0f, 0.5f, 0.0f);  // orange
    glBegin(GL_LINES);
        glVertex2i(51, 37);
        glVertex2i(56, 31);
        glVertex2i(56, 37);
        glVertex2i(51, 31);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);  // black border lines
    glBegin(GL_LINES);
        glVertex2i(51, 37);
        glVertex2i(56, 31);
        glVertex2i(56, 37);
        glVertex2i(51, 31);
        glVertex2i(51, 37);
        glVertex2i(51, 31);
        glVertex2i(51, 37);
        glVertex2i(56, 37);
        glVertex2i(51, 31);
        glVertex2i(56, 31);
        glVertex2i(56, 31);
        glVertex2i(56, 37);
    glEnd();

    glColor3f(1.0f, 0.5f, 0.0f);  // orange
    glBegin(GL_QUADS);
        glVertex2i(55, 36);
        glVertex2i(52, 36);
        glVertex2i(52, 32);
        glVertex2i(55, 32);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);  // black wheels
    glBegin(GL_POINTS);
        glVertex2i(52, 40);
        glVertex2i(55, 40);
    glEnd();

    // -------- CAR 5 --------
    glColor3f(0.5f, 0.0f, 0.5f);  // purple body
    glBegin(GL_QUADS);
        glVertex2i(51, 65);
        glVertex2i(56, 65);
        glVertex2i(56, 62);
        glVertex2i(51, 62);
    glEnd();

    glColor3f(1.0f, 0.4f, 0.6f);  // pink windows
    glBegin(GL_QUADS);
        glVertex2i(56, 62);
        glVertex2i(51, 62);
        glVertex2i(51, 56);
        glVertex2i(56, 56);
    glEnd();

    glColor3f(0.5f, 0.0f, 0.5f);  // purple
    glBegin(GL_LINES);
        glVertex2i(51, 62);
        glVertex2i(56, 56);
        glVertex2i(56, 62);
        glVertex2i(51, 56);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);  // black border lines
    glBegin(GL_LINES);
        glVertex2i(51, 62);
        glVertex2i(56, 56);
        glVertex2i(56, 62);
        glVertex2i(51, 56);
        glVertex2i(51, 62);
        glVertex2i(51, 56);
        glVertex2i(51, 62);
        glVertex2i(56, 62);
        glVertex2i(51, 56);
        glVertex2i(56, 56);
        glVertex2i(56, 56);
        glVertex2i(56, 62);
    glEnd();

    glColor3f(0.5f, 0.0f, 0.5f);  // purple
    glBegin(GL_QUADS);
        glVertex2i(55, 61);
        glVertex2i(52, 61);
        glVertex2i(52, 57);
        glVertex2i(55, 57);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);  // black wheels
    glBegin(GL_POINTS);
        glVertex2i(52, 65);
        glVertex2i(55, 65);
    glEnd();

    // -------- CAR 6 --------
    glColor3f(0.0f, 1.0f, 1.0f);  // cyan body
    glBegin(GL_QUADS);
        glVertex2i(61, 65);
        glVertex2i(66, 65);
        glVertex2i(66, 62);
        glVertex2i(61, 62);
    glEnd();

    glColor3f(1.0f, 1.0f, 0.0f);  // yellow windows
    glBegin(GL_QUADS);
        glVertex2i(66, 62);
        glVertex2i(61, 62);
        glVertex2i(61, 56);
        glVertex2i(66, 56);
    glEnd();

    glColor3f(0.0f, 1.0f, 1.0f);  // cyan
    glBegin(GL_LINES);
        glVertex2i(61, 62);
        glVertex2i(66, 56);
        glVertex2i(66, 62);
        glVertex2i(61, 56);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);  // black border lines
    glBegin(GL_LINES);
        glVertex2i(61, 62);
        glVertex2i(66, 56);
        glVertex2i(66, 62);
        glVertex2i(61, 56);
        glVertex2i(61, 62);
        glVertex2i(61, 56);
        glVertex2i(61, 62);
        glVertex2i(66, 62);
        glVertex2i(61, 56);
        glVertex2i(66, 56);
        glVertex2i(66, 56);
        glVertex2i(66, 62);
    glEnd();

    glColor3f(0.0f, 1.0f, 1.0f);  // cyan
    glBegin(GL_QUADS);
        glVertex2i(65, 61);
        glVertex2i(62, 61);
        glVertex2i(62, 57);
        glVertex2i(65, 57);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);  // black wheels
    glBegin(GL_POINTS);
        glVertex2i(62, 65);
        glVertex2i(65, 65);
    glEnd();


    // -------- CAR 7 (25 units up from CAR 3) --------
glColor3f(1.0f, 0.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(21, 65);  // 40 + 25
    glVertex2i(26, 65);
    glVertex2i(26, 62);
    glVertex2i(21, 62);
glEnd();

glColor3f(0.5f, 0.8f, 0.9f);
glBegin(GL_QUADS);
    glVertex2i(26, 62);
    glVertex2i(21, 62);
    glVertex2i(21, 56);
    glVertex2i(26, 56);
glEnd();

glColor3f(1.0f, 0.0f, 0.0f);
glBegin(GL_LINES);
    glVertex2i(21, 62);
    glVertex2i(26, 56);
    glVertex2i(26, 62);
    glVertex2i(21, 56);
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_LINES);
    glVertex2i(21, 62);
    glVertex2i(26, 56);
    glVertex2i(26, 62);
    glVertex2i(21, 56);
glEnd();

glColor3f(1.0f, 0.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(25, 61);
    glVertex2i(22, 61);
    glVertex2i(22, 57);
    glVertex2i(25, 57);
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_LINES);
    glVertex2i(21, 62);
    glVertex2i(21, 56);
    glVertex2i(21, 62);
    glVertex2i(26, 62);
    glVertex2i(21, 56);
    glVertex2i(26, 56);
    glVertex2i(26, 56);
    glVertex2i(26, 62);
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_POINTS);
    glVertex2i(22, 65);
    glVertex2i(25, 65);
glEnd();


///////car 8
glColor3f(0.2f, 0.4f, 0.6f);  // blue-gray body
glBegin(GL_QUADS);
    glVertex2i(51, 26);
    glVertex2i(56, 26);
    glVertex2i(56, 23);
    glVertex2i(51, 23);
glEnd();

glColor3f(0.7f, 1.0f, 1.0f);  // light cyan windows
glBegin(GL_QUADS);
    glVertex2i(56, 23);
    glVertex2i(51, 23);
    glVertex2i(51, 17);
    glVertex2i(56, 17);
glEnd();

glColor3f(0.2f, 0.4f, 0.6f);  // blue-gray (for diagonal lines)
glBegin(GL_LINES);
    glVertex2i(51, 23);
    glVertex2i(56, 17);
    glVertex2i(56, 23);
    glVertex2i(51, 17);
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);  // black border lines
glBegin(GL_LINES);
    glVertex2i(51, 23);
    glVertex2i(56, 17);
    glVertex2i(56, 23);
    glVertex2i(51, 17);
    glVertex2i(51, 23);
    glVertex2i(51, 17);
    glVertex2i(51, 23);
    glVertex2i(56, 23);
    glVertex2i(51, 17);
    glVertex2i(56, 17);
    glVertex2i(56, 17);
    glVertex2i(56, 23);
glEnd();

glColor3f(0.15f, 0.3f, 0.5f);  // darker blue for hood/top detail
glBegin(GL_QUADS);
    glVertex2i(55, 22);
    glVertex2i(52, 22);
    glVertex2i(52, 18);
    glVertex2i(55, 18);
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);  // black wheels
glBegin(GL_POINTS);
    glVertex2i(52, 26);
    glVertex2i(55, 26);
glEnd();

     //car 9


     // -------- CAR 4 --------
glColor3f(1.0f, 0.3f, 0.1f);  // reddish-orange body
glBegin(GL_QUADS);
    glVertex2i(60, 26);
    glVertex2i(65, 26);
    glVertex2i(65, 23);
    glVertex2i(60, 23);
glEnd();

glColor3f(0.6f, 0.9f, 1.0f);  // light blue windows
glBegin(GL_QUADS);
    glVertex2i(65, 23);
    glVertex2i(60, 23);
    glVertex2i(60, 17);
    glVertex2i(65, 17);
glEnd();

glColor3f(1.0f, 0.3f, 0.1f);  // reddish-orange
glBegin(GL_LINES);
    glVertex2i(60, 23);
    glVertex2i(65, 17);
    glVertex2i(65, 23);
    glVertex2i(60, 17);
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);  // black border lines
glBegin(GL_LINES);
    glVertex2i(60, 23);
    glVertex2i(65, 17);
    glVertex2i(65, 23);
    glVertex2i(60, 17);
    glVertex2i(60, 23);
    glVertex2i(60, 17);
    glVertex2i(60, 23);
    glVertex2i(65, 23);
    glVertex2i(60, 17);
    glVertex2i(65, 17);
    glVertex2i(65, 17);
    glVertex2i(65, 23);
glEnd();

glColor3f(1.0f, 0.3f, 0.1f);  // reddish-orange
glBegin(GL_QUADS);
    glVertex2i(64, 22);
    glVertex2i(61, 22);
    glVertex2i(61, 18);
    glVertex2i(64, 18);
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);  // black wheels
glBegin(GL_POINTS);
    glVertex2i(61, 26);
    glVertex2i(64, 26);
glEnd();

    //border


glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_LINES);
    glVertex2i(10, 70);
    glVertex2i(70, 70);
    glVertex2i(70, 70);
    glVertex2i(70, 10);
    glVertex2i(70, 10);
    glVertex2i(10, 10);
    glVertex2i(10, 20);
    glVertex2i(10, 70);
glEnd();

    renderBitmapString(20.0f, 15.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Press 'M' to go back to Menu");
    renderBitmapString(5, 75, 0, GLUT_BITMAP_HELVETICA_18, ("Time: " + to_string(timeLeft)).c_str());

    drawMovingCar();
}

// Level 3
void drawLevel3Screen() {
    glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    //road
glColor3f(0.15f, 0.15f, 0.2f);
glBegin(GL_QUADS);
        //top
        glVertex2i(0, 70);
        glVertex2i(0, 80);
        glVertex2i(80, 80);
        glVertex2i(80, 70);
        //bottom
        glVertex2i(0, 0);
        glVertex2i(0, 10);
        glVertex2i(80, 10);
        glVertex2i(80, 0);
         //left
        glVertex2i(0, 0);
        glVertex2i(10, 0);
        glVertex2i(10, 80);
        glVertex2i(0, 80);
         //right
        glVertex2i(80, 0);
        glVertex2i(70, 0);
        glVertex2i(70, 80);
        glVertex2i(80, 80);

        glEnd();
//road lines
    glColor3f(0.95f, 0.95f, 0.95f);
     glBegin(GL_LINES);
     //top
     glVertex2i(5,75);
    glVertex2i(7,75);
    glVertex2i(13,75);
    glVertex2i(17,75);
    glVertex2i(23,75);
    glVertex2i(27,75);
    glVertex2i(33,75);
    glVertex2i(37,75);
    glVertex2i(43,75);
    glVertex2i(47,75);
    glVertex2i(53,75);
    glVertex2i(57,75);
    glVertex2i(63,75);
    glVertex2i(67,75);
    glVertex2i(73,75);
    glVertex2i(75,75);


    //left
    glVertex2i(5,5);
    glVertex2i(5,7);
    glVertex2i(5,13);
    glVertex2i(5,17);
    glVertex2i(5,23);
    glVertex2i(5,27);
    glVertex2i(5,33);
    glVertex2i(5,37);
    glVertex2i(5,43);
    glVertex2i(5,47);
    glVertex2i(5,53);
    glVertex2i(5,57);
    glVertex2i(5,63);
    glVertex2i(5,67);
    glVertex2i(5,73);
    glVertex2i(5,75);


    //right
    glVertex2i(75, 5);
    glVertex2i(75, 7);
    glVertex2i(75, 13);
    glVertex2i(75, 17);
    glVertex2i(75, 23);
    glVertex2i(75, 27);
    glVertex2i(75, 33);
    glVertex2i(75, 37);
    glVertex2i(75, 43);
    glVertex2i(75, 47);
    glVertex2i(75, 53);
    glVertex2i(75, 57);
    glVertex2i(75, 63);
    glVertex2i(75, 67);
    glVertex2i(75, 73);
    glVertex2i(75, 75);


    //bottom
    glVertex2i(5, 5);
    glVertex2i(7, 5);
    glVertex2i(13, 5);
    glVertex2i(17, 5);
    glVertex2i(23, 5);
    glVertex2i(27, 5);
    glVertex2i(33, 5);
    glVertex2i(37, 5);
    glVertex2i(43, 5);
    glVertex2i(47, 5);
    glVertex2i(53, 5);
    glVertex2i(57, 5);
    glVertex2i(63, 5);
    glVertex2i(67, 5);
    glVertex2i(73, 5);
    glVertex2i(75, 5);



    glEnd();


// Parking lot
    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_QUADS);
    glVertex2i(10, 10);
        glVertex2i(70, 10);
        glVertex2i(70, 70);
        glVertex2i(10, 70);

        glEnd();

        //Parking lot lines (for collision)
          glColor3f(0.6f, 0.2f, 0.2f);
    glBegin(GL_LINES);
    glVertex2i(10, 12);
        glVertex2i(10, 70);

        glVertex2i(70, 70);
        glVertex2i(70, 10);

        glVertex2i(70, 10);
        glVertex2i(70, 70);

        glVertex2i(20, 10);
        glVertex2i(70, 10);
        glEnd();

        //gate
        glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2i(10, 10);
        glVertex2i(10, 12);
        glVertex2i(20, 12);
        glVertex2i(20, 10);

        glEnd();


//walls:

//outer
glColor3f(0.6f, 0.2f, 0.2f);
    glBegin(GL_LINES);
    glVertex2i(10, 10);
        glVertex2i(10, 70);
        glVertex2i(70, 70);
        glVertex2i(10, 70);
        glVertex2i(70, 70);
        glVertex2i(70, 10);
        glVertex2i(20, 10);
        glVertex2i(70, 10);

        glEnd();

        //bottom left
        glColor3f(0.6f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2i(10, 30);
        glVertex2i(30, 30);
        glVertex2i(30, 25);
        glVertex2i(10, 25);

        glEnd();

        //bottom left(black border)(for collision)
        glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2i(10, 30);
        glVertex2i(30, 30);
        glVertex2i(30, 25);
        glVertex2i(10, 25);

        glEnd();


         //middle left
           glColor3f(0.6f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2i(25, 30);
        glVertex2i(25, 55);
        glVertex2i(30, 55);
        glVertex2i(30, 25);

        glEnd();

        //middle left(black border)(for collision)
           glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2i(25, 30);
        glVertex2i(25, 55);
        glVertex2i(30, 55);
        glVertex2i(30, 25);

        glEnd();



        //top left
          glColor3f(0.6f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2i(30, 70);
        glVertex2i(35, 70);
        glVertex2i(35, 65);
        glVertex2i(30, 65);

        glEnd();

        //top left(black border)(for collision)
          glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2i(30, 70);
        glVertex2i(35, 70);
        glVertex2i(35, 65);
        glVertex2i(30, 65);

        glEnd();


        //bottom right
          glColor3f(0.6f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2i(50, 30);
        glVertex2i(70, 30);
        glVertex2i(70, 25);
        glVertex2i(50, 25);

        glEnd();

        //bottom right(black border)(for collision)
          glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2i(50, 30);
        glVertex2i(70, 30);
        glVertex2i(70, 25);
        glVertex2i(50, 25);

        glEnd();

        //bricks
        glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);



    glVertex2f(50, 27.5);
        glVertex2f(70, 27.5);

        glVertex2f(60,25);
        glVertex2f(60, 30);

        glVertex2f(65,25);
        glVertex2f(65, 30);

        glVertex2f(55,25);
        glVertex2f(55, 30);

        glVertex2f(10, 27.5);
        glVertex2f(25, 27.5);

        glVertex2f(27.5, 55);
        glVertex2f(27.5, 30);

        glVertex2f(15, 25);
        glVertex2f(15, 30);

        glVertex2f(20,25);
        glVertex2f(20, 30);

        glVertex2f(25,25);
        glVertex2f(25, 30);

        glVertex2f(25,30);
        glVertex2f(30, 30);

        glVertex2f(25, 35);
        glVertex2f(30, 35);

        glVertex2f(25,35);
        glVertex2f(30, 35);

        glVertex2f(25,40);
        glVertex2f(30, 40);

        glVertex2f(25,45);
        glVertex2f(30, 45);

        glVertex2f(25,50);
        glVertex2f(30, 50);

        glVertex2f(32.5, 65);
        glVertex2f(32.5, 70);

        glVertex2f(30, 67.5);
        glVertex2f(35, 67.5);


        glEnd();


//obstacle cars(for collision)
//1
glColor3f(0.0f, 1.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(40, 38); //a'
    glVertex2i(40, 33); //b'
    glVertex2i(37, 33); //f'
    glVertex2i(37, 38); //e'
glEnd();

glColor3f(0.5f, 0.8f, 0.9f);
glBegin(GL_QUADS);
    glVertex2i(37, 33); //f'
    glVertex2i(37, 38); //e'
    glVertex2i(31, 38); //c'
    glVertex2i(31, 33); //d'
glEnd();

glColor3f(0.0f, 1.0f, 0.0f);
glBegin(GL_LINES);
    glVertex2i(37, 38); //e'
    glVertex2i(31, 33); //d'
    glVertex2i(37, 33); //f'
    glVertex2i(31, 38); //c'
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_LINES);
    glVertex2i(37, 38); //e'
    glVertex2i(31, 33); //d'
    glVertex2i(37, 33); //f'
    glVertex2i(31, 38); //c'
glEnd();

glColor3f(0.0f, 1.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(36, 34); //h'
    glVertex2i(36, 37); //g'
    glVertex2i(32, 37); //i'
    glVertex2i(32, 34); //j'
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_LINES);
    glVertex2i(37, 38); //e'
    glVertex2i(31, 38); //c'
    glVertex2i(37, 38); //e'
    glVertex2i(40, 38); //a'
    glVertex2i(31, 38); //c'
    glVertex2i(31, 33); //d'
    glVertex2i(31, 33); //d'
    glVertex2i(40, 33); //b'
glEnd();



//2
glColor3f(1.0f, 1.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(52, 40); //a
    glVertex2i(57, 40); //b
    glVertex2i(57, 37); //f
    glVertex2i(52, 37); //e
glEnd();

glColor3f(0.5f, 0.8f, 0.9f);
glBegin(GL_QUADS);
    glVertex2i(57, 37); //f
    glVertex2i(52, 37); //e
    glVertex2i(52, 31); //c
    glVertex2i(57, 31); //d
glEnd();

glColor3f(1.0f, 1.0f, 0.0f);
glBegin(GL_LINES);
    glVertex2i(52, 37); //e
    glVertex2i(57, 31); //d
    glVertex2i(57, 37); //f
    glVertex2i(52, 31); //c
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_LINES);
    glVertex2i(52, 37); //e
    glVertex2i(57, 31); //d
    glVertex2i(57, 37); //f
    glVertex2i(52, 31); //c
glEnd();

glColor3f(1.0f, 1.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(56, 36); //h
    glVertex2i(53, 36); //g
    glVertex2i(53, 32); //i
    glVertex2i(56, 32); //j
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_LINES);
    glVertex2i(52, 37); //e
    glVertex2i(52, 31); //c
    glVertex2i(52, 37); //e
    glVertex2i(57, 37); //f
    glVertex2i(52, 31); //c
    glVertex2i(57, 31); //d
    glVertex2i(57, 31); //d
    glVertex2i(57, 37); //f
glEnd();


//3
glColor3f(0.0f, 1.0f, 1.0f);
glBegin(GL_QUADS);
    glVertex2i(50, 58); // a'
    glVertex2i(50, 53); // b'
    glVertex2i(47, 53); // f'
    glVertex2i(47, 58); // e'
glEnd();

glColor3f(0.5f, 0.8f, 0.9f);
glBegin(GL_QUADS);
    glVertex2i(47, 53); // f'
    glVertex2i(47, 58); // e'
    glVertex2i(41, 58); // c'
    glVertex2i(41, 53); // d'
glEnd();

glColor3f(0.0f, 1.0f, 1.0f);
glBegin(GL_LINES);
    glVertex2i(47, 58); // e'
    glVertex2i(41, 53); // d'
    glVertex2i(47, 53); // f'
    glVertex2i(41, 58); // c'
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_LINES);
    glVertex2i(47, 58); // e'
    glVertex2i(41, 53); // d'
    glVertex2i(47, 53); // f'
    glVertex2i(41, 58); // c'
glEnd();

glColor3f(0.0f, 1.0f, 1.0f);
glBegin(GL_QUADS);
    glVertex2i(46, 54); // h'
    glVertex2i(46, 57); // g'
    glVertex2i(42, 57); // i'
    glVertex2i(42, 54); // j'
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_LINES);
    glVertex2i(47, 58); // e'
    glVertex2i(41, 58); // c'
    glVertex2i(47, 58); // e'
    glVertex2i(50, 58); // a'
    glVertex2i(41, 58); // c'
    glVertex2i(41, 53); // d'
    glVertex2i(41, 53); // d'
    glVertex2i(50, 53); // b'
glEnd();


//4
glColor3f(0.0f, 0.0f, 1.0f);
glBegin(GL_QUADS);
    glVertex2i(70, 58); // a'
    glVertex2i(70, 53); // b'
    glVertex2i(67, 53); // f'
    glVertex2i(67, 58); // e'
glEnd();

glColor3f(0.5f, 0.8f, 0.9f);
glBegin(GL_QUADS);
    glVertex2i(67, 53); // f'
    glVertex2i(67, 58); // e'
    glVertex2i(61, 58); // c'
    glVertex2i(61, 53); // d'
glEnd();

glColor3f(0.0f, 0.0f, 1.0f);
glBegin(GL_LINES);
    glVertex2i(67, 58); // e'
    glVertex2i(61, 53); // d'
    glVertex2i(67, 53); // f'
    glVertex2i(61, 58); // c'
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_LINES);
    glVertex2i(67, 58); // e'
    glVertex2i(61, 53); // d'
    glVertex2i(67, 53); // f'
    glVertex2i(61, 58); // c'
glEnd();

glColor3f(0.0f, 0.0f, 1.0f);
glBegin(GL_QUADS);
    glVertex2i(66, 54); // h'
    glVertex2i(66, 57); // g'
    glVertex2i(62, 57); // i'
    glVertex2i(62, 54); // j'
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_LINES);
    glVertex2i(67, 58); // e'
    glVertex2i(61, 58); // c'
    glVertex2i(67, 58); // e'
    glVertex2i(70, 58); // a'
    glVertex2i(61, 58); // c'
    glVertex2i(61, 53); // d'
    glVertex2i(61, 53); // d'
    glVertex2i(70, 53); // b'
glEnd();

//finish block
glColor3f(1.0f, 0.0f, 1.0f);
glBegin(GL_QUADS);
    glVertex2i(10, 40);
    glVertex2i(20, 40);
    glVertex2i(20, 30);
    glVertex2i(10, 30);
glEnd();

//barriers:(for collision)

// Barricade base (yellow rectangle) ------------------------top right
glColor3f(1.0f, 1.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(70, 61);
    glVertex2i(70, 66);
    glVertex2i(80, 66);
    glVertex2i(80, 61);
glEnd();

// Barricade stripes (black stripes on barricade)
glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(70, 61);
    glVertex2i(70, 62);
    glVertex2i(72, 62);
    glVertex2i(72, 61);
glEnd();

glBegin(GL_QUADS);
    glVertex2i(74, 61);
    glVertex2i(74, 62);
    glVertex2i(76, 62);
    glVertex2i(76, 61);
glEnd();

glBegin(GL_QUADS);
    glVertex2i(78, 61);
    glVertex2i(78, 62);
    glVertex2i(80, 62);
    glVertex2i(80, 61);
glEnd();

// Barricade base (yellow rectangle) --------------------bottom middle
glColor3f(1.0f, 1.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(20, 10);
    glVertex2i(20, 0);
    glVertex2i(25, 0);
    glVertex2i(25, 10);
glEnd();

// Barricade stripes (black stripes on barricade)
glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2i(25, 0);
    glVertex2i(24, 0);
    glVertex2i(24, 2);
    glVertex2i(25, 2);
glEnd();

glBegin(GL_QUADS);
    glVertex2i(25, 4);
    glVertex2i(24, 4);
    glVertex2i(24, 6);
    glVertex2i(25, 6);
glEnd();

glBegin(GL_QUADS);
    glVertex2i(25, 8);
    glVertex2i(24, 8);
    glVertex2i(24, 10);
    glVertex2i(25, 10);
glEnd();
    renderBitmapString(20.0f, 15.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Press 'M' to go back to Menu");
    renderBitmapString(5, 75, 0, GLUT_BITMAP_HELVETICA_18, ("Time: " + to_string(timeLeft)).c_str());

    drawMovingCar();
}
// High Score
void drawHighScoreScreen() {
    glClearColor(0.0f, 0.0f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1, 1, 1);

    renderBitmapString(30, 75, 0, GLUT_BITMAP_TIMES_ROMAN_24, "High Scores");

    loadScores();

    float y = 65.0f;
    for (size_t i = 0; i < highScores.size(); i++) {
        renderBitmapString(20, y - i*5, 0, GLUT_BITMAP_HELVETICA_18, highScores[i].c_str());
    }

    renderBitmapString(55, 10, 0, GLUT_BITMAP_HELVETICA_18, "Press 'M' to return to Menu");
}

// Credits
void drawCreditsScreen() {
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    renderBitmapString(36.5f, 65.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Credits");
    glColor3f(1.0f, 1.0f, 1.0f);
    renderBitmapString(20.0f, 50.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Shamvi Md Abdullah");
    renderBitmapString(50.0f, 50.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "23-51901-2");
    renderBitmapString(20.0f, 45.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Saidur Rahman");
    renderBitmapString(50.0f, 45.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "23-51985-2");
    renderBitmapString(20.0f, 40.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Fairooz Alam");
    renderBitmapString(50.0f, 40.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "23-51878-2");
    renderBitmapString(20.0f, 35.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Afnan Ur Rayan");
    renderBitmapString(50.0f, 35.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "23-51992-2");
    renderBitmapString(20.0f, 30.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Emran Ahmed Tanzim");
    renderBitmapString(50.0f, 30.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "23-52867-2");
    renderBitmapString(25.0f, 15.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Press 'M' to go back to Menu");

}

void drawInstructionScreen() {
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0f, 1.0f, 1.0f);
    renderBitmapString(30, 70, 0, GLUT_BITMAP_TIMES_ROMAN_24, "Instructions");

    renderBitmapString(20, 60, 0, GLUT_BITMAP_HELVETICA_18, "Use UP arrow to move forward");
    renderBitmapString(20, 55, 0, GLUT_BITMAP_HELVETICA_18, "Use DOWN arrow to move backward");
    renderBitmapString(20, 50, 0, GLUT_BITMAP_HELVETICA_18, "Use RIGHT arrow to move right");
    renderBitmapString(20, 45, 0, GLUT_BITMAP_HELVETICA_18, "Use LEFT arrow to move left");
    renderBitmapString(20, 40, 0, GLUT_BITMAP_HELVETICA_18, "Objective: Park the car in the spot");
    renderBitmapString(20, 35, 0, GLUT_BITMAP_HELVETICA_18, "All levels are timed");

    renderBitmapString(25, 20, 0, GLUT_BITMAP_HELVETICA_18, "Press 'M' to return to Menu");
}


void updateCar() {
    if(upPressed && downPressed) return;
    if(leftPressed && rightPressed) return;

    float dx=0, dy=0;
    float desiredAngle = carAngle;

    if(upPressed && rightPressed && !downPressed && !leftPressed) {
        desiredAngle = -45;
        dx = speed*diagMul;
        dy = speed*diagMul;
    } else if(upPressed && leftPressed && !downPressed && !rightPressed) {
        desiredAngle = 45;
        dx = -speed*diagMul;
        dy = speed*diagMul;
    } else if(downPressed && rightPressed && !upPressed && !leftPressed) {
        desiredAngle = -135;
        dx = speed*diagMul;
        dy = -speed*diagMul;
    } else if(downPressed && leftPressed && !upPressed && !rightPressed) {
        desiredAngle = 135;
        dx = -speed*diagMul;
        dy = -speed*diagMul;
    } else if(upPressed && !downPressed) {
        desiredAngle = 0;
        dy = speed;
    } else if(downPressed && !upPressed) {
        desiredAngle = 180;
        dy = -speed;
    } else if(rightPressed && !leftPressed) {
        desiredAngle = -90;
        dx = speed;
    } else if(leftPressed && !rightPressed) {
        desiredAngle = 90;
        dx = -speed;
    }

    if(!checkCollision(carX+dx, carY+dy)) {
        carX += dx;
        carY += dy;
        carAngle = desiredAngle;
    }
    if (checkEndPoint(carX, carY)) {
    int timeTaken = 0;
    if (screenState == 1) timeTaken = lvl1 - timeLeft;
    else if (screenState == 2) timeTaken = lvl2 - timeLeft;
    else if (screenState == 3) timeTaken = lvl3 - timeLeft;

    //saveScore(screenState, timeTaken); //double save hoy

    MessageBox(NULL, "Well done!", "Level Complete", MB_OK);
    resetGame();
    screenState = 0; // back to menu
    }
}

void keyDown(int key,int x,int y) {
    if(screenState == 0) {
        if (key == GLUT_KEY_UP) {
        selectedOption--;
        if (selectedOption < 0)
            selectedOption = 5;  // Wrap around to last option if going above first
        }
        else if (key == GLUT_KEY_DOWN) {
        selectedOption++;
        if (selectedOption > 5)
            selectedOption = 0;  // Wrap around to first option if going beyond last
        }

    }
    else if(screenState==1 || screenState==2 || screenState==3) {
        if(key == GLUT_KEY_UP) upPressed=true;
        if(key == GLUT_KEY_DOWN) downPressed=true;
        if(key == GLUT_KEY_LEFT) leftPressed=true;
        if(key == GLUT_KEY_RIGHT) rightPressed=true;
    }
    glutPostRedisplay();
}

void keyUp(int key,int x,int y) {
    if(screenState==1 || screenState==2 || screenState==3) {
        if(key == GLUT_KEY_UP) upPressed=false;
        if(key == GLUT_KEY_DOWN) downPressed=false;
        if(key == GLUT_KEY_LEFT) leftPressed=false;
        if(key == GLUT_KEY_RIGHT) rightPressed=false;
    }
}

void keyboard(unsigned char key,int x,int y) {
    if(screenState == 0 && key == 13) {
        if(selectedOption == 0) {
    screenState = 1;
    initObstaclesLevel1();  // Initialize Level 1 obstacles
    initEndPointsLevel1();
    timeLeft = lvl1;   // Level 1
    timerRunning = true;
    lastTime = glutGet(GLUT_ELAPSED_TIME);
    carX = 0;    // just inside the bottom-left road
    carY = 0;
    carAngle = 0;  // facing upward (toward football field)
        }
        else if(selectedOption == 1) {
            screenState = 2;
            initObstaclesLevel2();  // Initialize Level 2 obstacles
            initEndPointsLevel2();
            timeLeft = lvl2;   // Level 2
            timerRunning = true;
            lastTime = glutGet(GLUT_ELAPSED_TIME);
            carX = 0;
            carY = -0.5;
            carAngle = -90;
        }
        else if(selectedOption == 2) {
            screenState = 3;
            initObstaclesLevel3();  // Initialize Level 3 obstacles
            initEndPointsLevel3();
            timeLeft = lvl3;   // Level 3
            timerRunning = true;
            lastTime = glutGet(GLUT_ELAPSED_TIME);
            carX = 60;
            carY = 60;
            carAngle = 90;
        }
        else if(selectedOption == 3) screenState = 4;
        else if(selectedOption == 4) screenState = 5;
        else if(selectedOption == 5) screenState = 6;

    }
    else if(key == 'm' || key == 'M') {
        screenState = 0;
    }

    glutPostRedisplay();
}

void timer(int value) {
    if(screenState == 1 || screenState == 2 || screenState == 3) {
        if (timerRunning) {
            int currentTime = glutGet(GLUT_ELAPSED_TIME);
            if (currentTime - lastTime >= 1000) { // 1 second = 1000
                timeLeft--;
                lastTime = currentTime;

                if (timeLeft <= 0) {
                    timerRunning = false;

                    int levelNum = 0;
                    if (screenState == 1) levelNum = 1;
                    else if (screenState == 2) levelNum = 2;
                    else if (screenState == 3) levelNum = 3;

                    int totalTime = 0;
                    if (levelNum == 1) totalTime = lvl1;
                    else if (levelNum == 2) totalTime = lvl2;
                    else if (levelNum == 3) totalTime = lvl3;

                    int timeTaken = totalTime; // if time runs out, user used full time
                    saveScore(levelNum, timeTaken);

                    MessageBox(NULL, "Time's up!", "Game Over", MB_OK);
                    resetGame();
                    screenState = 0;
                }
            }
        }
        updateCar();
    }
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

/*
void sound()
{
    PlaySound("a.wav", NULL,SND_ASYNC|SND_FILENAME|SND_LOOP);
}
*/
void display() {
    switch(screenState) {
        case 0: drawMenuScreen(); break;
        case 1: drawLevel1Screen(); break;
        case 2: drawLevel2Screen(); break;
        case 3: drawLevel3Screen(); break;
        case 4: drawHighScoreScreen(); break;
        case 5: drawCreditsScreen(); break;
        case 6: drawInstructionScreen(); break;
    }

    glutSwapBuffers();
}

int main(int argc,char** argv) {
    glutInit(&argc,argv);
    glutInitWindowSize(800,800);
    glutInitWindowPosition(250,0);
    glutCreateWindow("2D Parking Game");
    init();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glutDisplayFunc(display);
    glutSpecialFunc(keyDown);
    glutSpecialUpFunc(keyUp);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16,timer,0);
    //sound();
    glutMainLoop();
    return 0;
}
