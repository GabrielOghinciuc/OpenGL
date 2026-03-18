#include <windows.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>
#include <iostream>

using namespace std;

int exercitiu = 1;

float x_anim = 0.0f, y_anim = 175.0f;
float vx = 2.0f, vy = 2.0f;
float lx = 50.0f, ly = 50.0f;

float x_mouse = 200.0f, y_mouse = 200.0f;
int winHeight = 400;

void CALLBACK mouse_clic(AUX_EVENTREC* event) {
    if (exercitiu == 3) {
        x_mouse = event->data[AUX_MOUSEX];
        y_mouse = winHeight - event->data[AUX_MOUSEY];
    }
}

void CALLBACK scena() {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glClear(GL_COLOR_BUFFER_BIT);

    if (exercitiu == 1) {
        x_anim += vx;
        if (x_anim <= 0 || x_anim >= 400 - lx) vx *= -1;

        glColor3d(1.0, 0.0, 0.0);
        glRectd(x_anim, 175.0f, x_anim + lx, 175.0f + ly);

        Sleep(15);
    }
    else if (exercitiu == 2) {
        x_anim += vx;
        y_anim += vy;
        if (x_anim <= 0 || x_anim >= 400 - lx) vx *= -1;
        if (y_anim <= 0 || y_anim >= 400 - ly) vy *= -1;

        glColor3d(0.0, 1.0, 0.0);
        glRectd(x_anim, y_anim, x_anim + lx, y_anim + ly);

        Sleep(15);
    }
    else if (exercitiu == 3) {
        glColor3d(0.0, 0.0, 1.0);
        glRectd(x_mouse - lx / 2, y_mouse - ly / 2, x_mouse + lx / 2, y_mouse + ly / 2);
    }

    auxSwapBuffers();
}

void main() {
    cout << "Alege exercitiul (1 = Orizontala, 2 = Diagonala, 3 = Mouse): ";
    cin >> exercitiu;

    auxInitDisplayMode(AUX_DOUBLE | AUX_RGBA);
    auxInitPosition(100, 100, 400, winHeight);

    if (exercitiu == 1) auxInitWindow("Ex 1 - Orizontala");
    else if (exercitiu == 2) auxInitWindow("Ex 2 - Diagonala");
    else auxInitWindow("Ex 3 - Mouse");

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 400.0, 0.0, (GLdouble)winHeight);
    glMatrixMode(GL_MODELVIEW);

    auxMouseFunc(AUX_LEFTBUTTON, AUX_MOUSEDOWN, mouse_clic);
    auxIdleFunc(scena);
    auxMainLoop(scena);
}