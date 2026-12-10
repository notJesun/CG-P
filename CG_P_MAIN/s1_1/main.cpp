#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PI 3.14159265f
#define AR 0.5625f


float t = 0.0f;
float anim = 0.0f;
float hour = 10.5f;
float night = 0.0f;
const char* stateText = "PASSENGER AT COUNTER 1";

float mixf(float a, float b, float k) { return a + (b - a) * k; }
float fr(float x) { return x - floorf(x); }
float clampf(float x, float lo, float hi) { return (x < lo) ? lo : ((x > hi) ? hi : x); }

void c3(float r, float g, float b) { glColor3ub((GLubyte)r, (GLubyte)g, (GLubyte)b); }
void c4(float r, float g, float b, float a) { glColor4ub((GLubyte)r, (GLubyte)g, (GLubyte)b, (GLubyte)a); }

void circle(float r, float cx, float cy)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 24; i++)
        glVertex2f(cx + r * AR * cosf(i * 2 * PI / 24), cy + r * sinf(i * 2 * PI / 24));
    glEnd();
}

void rect(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void line(float x1, float y1, float x2, float y2, float w)
{
    glLineWidth(w);
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

void renderBitmapString(float x, float y, void* font, const char* string)
{
    glRasterPos2f(x, y);
    for (const char* p = string; *p != '\0'; p++) glutBitmapCharacter(font, *p);
}

#define SMALL GLUT_BITMAP_HELVETICA_12
#define BIG   GLUT_BITMAP_HELVETICA_18


void ddaLine(float x1, float y1, float x2, float y2);
void bresenhamLine(int x1, int y1, int x2, int y2);
void title(const char* s);

void drawTopPerson(float x, float y, float scale, int r, int g, int b, int hasBag, float bagOffX, float bagOffY)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);

    c4(20, 24, 32, 60);
    circle(8.0f, 1.5f, -2.0f);

    c3(r, g, b);
    glBegin(GL_POLYGON);
    glVertex2f(-6.5f * AR, -2.2f);
    glVertex2f(6.5f * AR, -2.2f);
    glVertex2f(5.0f * AR, 2.8f);
    glVertex2f(-5.0f * AR, 2.8f);
    glEnd();

    c3(240, 198, 168);
    circle(5.0f, 0.0f, 0.8f);
    c3(40, 32, 28);
    circle(3.6f, -0.8f, 1.8f);

    if (hasBag)
    {
        c3(215, 72, 58);
        rect(bagOffX - 4.0f, bagOffY - 2.5f, bagOffX + 4.0f, bagOffY + 2.5f);
        c3(45, 45, 50);
        bresenhamLine((int)(bagOffX - 4.0f), (int)(bagOffY - 2.5f), (int)(bagOffX + 4.0f), (int)(bagOffY - 2.5f));
    }

    glPopMatrix();
}

void drawSeatRowTop(float x1, float y, float x2, int seats)
{
    c3(110, 118, 132);
    rect(x1, y - 2.0f, x2, y + 2.0f);

    float span = (x2 - x1) / (float)seats;
    for (int i = 0; i < seats; i++)
    {
        float sx = x1 + i * span + 1.5f;
        float ex = x1 + (i + 1) * span - 1.5f;
        c3(58, 108, 178);
        rect(sx, y - 4.5f, ex, y + 4.5f);
        c3(38, 76, 135);
        rect(sx, y + 2.5f, ex, y + 5.5f);
    }
}

void values1()
{
    hour = 10.5f;
    if (t < 4.0f) stateText = "PASSENGER AT COUNTER 1";
    else if (t < 8.0f) stateText = "PASSENGER AT COUNTER 2";
    else stateText = "MOVING TO WAITING AREA";
}

void scene1()
{
    c3(216, 210, 198);
    rect(0, 0, 500, 500);

    c3(196, 189, 176);
    for (int x = 25; x < 500; x += 25) ddaLine((float)x, 0, (float)x, 500);
    for (int y = 25; y < 500; y += 25) ddaLine(0, (float)y, 500, (float)y);

    c3(138, 146, 160);
    rect(0, 415, 500, 500);
    c3(95, 145, 190);
    for (int x = 20; x < 480; x += 60) rect((float)x, 465, (float)x + 42, 492);
    c3(255, 255, 255);
    renderBitmapString(155, 442, BIG, "TERMINAL UPPER VIEW - DEPARTURES HALL");

    c3(55, 70, 95);
    renderBitmapString(170, 368, BIG, "CHECK-IN COUNTERS");
    renderBitmapString(175, 222, BIG, "PASSENGER WAITING AREA");

    float cntX[2] = { 95.0f, 305.0f };
    for (int c = 0; c < 2; c++)
    {
        float x0 = cntX[c];
        float beltX1 = x0 + 36.0f;
        float beltX2 = x0 + 64.0f;
        float beltY1 = 350.0f;
        float beltY2 = 406.0f;


        c3(64, 70, 80);
        rect(beltX1, beltY1, beltX2, beltY2);
        c3(215, 185, 55);
        int beltShift = (int)(anim * 22.0f) % 12;
        for (float by = beltY1 + 2.0f + beltShift; by < beltY2 - 2.0f; by += 12.0f)
            line(beltX1 + 2.0f, by, beltX2 - 2.0f, by, 1.5f);


        drawTopPerson(x0 + 50.0f, 336.0f, 0.95f, 32, 65, 125, 0, 0, 0);


        c3(48, 86, 148);
        rect(x0, 304.0f, x0 + 100.0f, 326.0f);
        c3(228, 232, 238);
        rect(x0 - 2.0f, 302.0f, x0 + 102.0f, 305.0f);


        c3(175, 65, 65);
        ddaLine(x0 + 16.0f, 234.0f, x0 + 16.0f, 298.0f);
        ddaLine(x0 + 84.0f, 234.0f, x0 + 84.0f, 298.0f);
        c3(215, 175, 45);
        for (float qy = 238.0f; qy < 296.0f; qy += 8.0f)
            ddaLine(x0 + 50.0f, qy, x0 + 50.0f, qy + 4.0f);
    }


    drawTopPerson(145.0f, 260.0f, 1.0f, 65, 145, 95, 1, 8.5f, 0.0f);
    drawTopPerson(145.0f, 236.0f, 1.0f, 130, 90, 185, 0, 0.0f, 0.0f);

    drawTopPerson(355.0f, 260.0f, 1.0f, 120, 85, 185, 1, 8.5f, 0.0f);
    drawTopPerson(355.0f, 236.0f, 1.0f, 220, 105, 50, 0, 0.0f, 0.0f);


    drawSeatRowTop(40.0f, 170.0f, 210.0f, 6);
    drawSeatRowTop(290.0f, 170.0f, 460.0f, 6);
    drawSeatRowTop(40.0f, 125.0f, 210.0f, 6);
    drawSeatRowTop(290.0f, 125.0f, 460.0f, 6);
    drawSeatRowTop(40.0f, 80.0f, 210.0f, 6);
    drawSeatRowTop(290.0f, 80.0f, 460.0f, 6);


    drawTopPerson(54.0f, 169.0f, 0.95f, 65, 155, 110, 0, 0, 0);
    drawTopPerson(82.0f, 169.0f, 0.95f, 225, 75, 75, 0, 0, 0);
    drawTopPerson(168.0f, 169.0f, 0.95f, 215, 110, 55, 1, 0.0f, -6.5f);
    drawTopPerson(318.0f, 169.0f, 0.95f, 55, 165, 145, 0, 0, 0);
    drawTopPerson(403.0f, 169.0f, 0.95f, 195, 80, 150, 0, 0, 0);

    drawTopPerson(82.0f, 124.0f, 0.95f, 220, 70, 95, 0, 0, 0);
    drawTopPerson(168.0f, 124.0f, 0.95f, 95, 145, 75, 0, 0, 0);
    drawTopPerson(347.0f, 124.0f, 0.95f, 75, 135, 215, 1, 0.0f, -6.5f);
    drawTopPerson(432.0f, 124.0f, 0.95f, 230, 145, 50, 0, 0, 0);

    drawTopPerson(82.0f, 79.0f, 0.95f, 70, 140, 190, 0, 0, 0);
    drawTopPerson(140.0f, 79.0f, 0.95f, 235, 175, 45, 0, 0, 0);
    drawTopPerson(318.0f, 79.0f, 0.95f, 205, 85, 65, 1, 0.0f, -6.5f);
    drawTopPerson(375.0f, 79.0f, 0.95f, 90, 165, 95, 0, 0, 0);


    float p1x = 145.0f, p1y = 286.0f;
    float b1x = 145.0f, b1y = 352.0f;
    int   hasBag1 = 1, bagOnBelt1 = 0;

    if (t < 4.0f)
    {
        float k = t / 4.0f;
        p1x = 145.0f;
        p1y = mixf(284.0f, 297.0f, k);
        hasBag1 = 1;
    }
    else if (t < 8.0f)
    {
        float k = (t - 4.0f) / 4.0f;
        p1x = 145.0f;
        p1y = 297.0f;
        hasBag1 = 0;
        bagOnBelt1 = 1;
        b1x = 145.0f;
        b1y = mixf(352.0f, 402.0f, k);
    }
    else
    {
        float k = clampf((t - 8.0f) / 4.0f, 0.0f, 1.0f);
        p1x = mixf(145.0f, 111.0f, k);
        p1y = mixf(297.0f, 169.0f, k);
        hasBag1 = 0;
        bagOnBelt1 = 1;
        b1x = 145.0f;
        b1y = 402.0f;
    }

    drawTopPerson(p1x, p1y, 1.0f, 235, 65, 65, hasBag1, -8.5f, 0.0f);
    if (bagOnBelt1)
    {
        c3(225, 72, 58);
        rect(b1x - 4.5f, b1y - 3.0f, b1x + 4.5f, b1y + 3.0f);
    }


    float p2x = 355.0f, p2y = 286.0f;
    float b2x = 355.0f, b2y = 352.0f;
    int   hasBag2 = 1, bagOnBelt2 = 0;

    if (t < 4.0f)
    {
        float k = t / 4.0f;
        p2x = 355.0f;
        p2y = mixf(284.0f, 297.0f, k);
        hasBag2 = 1;
    }
    else if (t < 8.0f)
    {
        float k = (t - 4.0f) / 4.0f;
        p2x = 355.0f;
        p2y = 297.0f;
        hasBag2 = 0;
        bagOnBelt2 = 1;
        b2x = 355.0f;
        b2y = mixf(352.0f, 402.0f, k);
    }
    else
    {
        float k = clampf((t - 8.0f) / 4.0f, 0.0f, 1.0f);
        p2x = mixf(355.0f, 375.0f, k);
        p2y = mixf(297.0f, 124.0f, k);
        hasBag2 = 0;
        bagOnBelt2 = 1;
        b2x = 355.0f;
        b2y = 402.0f;
    }

    drawTopPerson(p2x, p2y, 1.0f, 55, 130, 205, hasBag2, -8.5f, 0.0f);
    if (bagOnBelt2)
    {
        c3(235, 175, 45);
        rect(b2x - 4.5f, b2y - 3.0f, b2x + 4.5f, b2y + 3.0f);
    }

    title("Scene 1: Terminal Upper View (Counters, Belts & Waiting Area)");
}



float ptSize = 3.0f;


void ddaLine(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1, dy = y2 - y1;
    int steps = (int)((fabsf(dx) > fabsf(dy)) ? fabsf(dx) : fabsf(dy)) * 2;
    if (steps < 1) steps = 1;
    float xi = dx / steps, yi = dy / steps, x = x1, y = y1;
    glPointSize(ptSize);
    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++)
    {
        glVertex2f(x, y);
        x += xi;
        y += yi;
    }
    glEnd();
}

void bresenhamLine(int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1, sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;
    glPointSize(ptSize);
    glBegin(GL_POINTS);
    while (1)
    {
        glVertex2i(x1, y1);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx)  { err += dx; y1 += sy; }
    }
    glEnd();
}

void title(const char* s)
{
    c4(12, 18, 34, 240);
    rect(115, 470, 385, 496);
    c3(255, 255, 255);
    renderBitmapString(250 - 1.48f * (float)strlen(s), 479, BIG, s);
}

void displayScene1Only()
{
    glClear(GL_COLOR_BUFFER_BIT);
    scene1();
    glutSwapBuffers();
}

void updateScene1Only(int)
{
    int now = glutGet(GLUT_ELAPSED_TIME);
    static int previous = now;
    float dt = (now - previous) / 1000.0f;
    previous = now;

    if (dt > 0.1f) dt = 0.1f;
    t += dt;
    anim += dt;

    if (t >= 12.0f) t = 0.0f;

    glutPostRedisplay();
    glutTimerFunc(30, updateScene1Only, 0);
}

void initScene1Only()
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 500.0, 0.0, 500.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1280, 720);
    glutInitWindowPosition(50, 30);
    glutCreateWindow("Airport Simulation - Scene 1 Only");

    initScene1Only();
    glutDisplayFunc(displayScene1Only);
    glutTimerFunc(30, updateScene1Only, 0);
    glutMainLoop();
    return 0;
}
