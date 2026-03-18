#include <gl/glos.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>
#include <iostream>
using namespace std;

// Unghiurile de rotație pentru cele 3 axe
float unghiX = 0.0f;
float unghiY = 0.0f;
float unghiZ = 0.0f;

void CALLBACK myReshape(GLsizei w, GLsizei h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Lărgim "cutia" în care ne uităm (stânga, dreapta, jos, sus, aproape, departe)
    glOrtho(-1.5, 1.5, -1.5, 1.5, -10.0, 10.0);
    glMatrixMode(GL_MODELVIEW);
}

// Funcțiile care modifică unghiurile la apăsarea tastelor
void CALLBACK rot_stanga() { unghiX -= 5.0f; }
void CALLBACK rot_dreapta() { unghiX += 5.0f; }
void CALLBACK rot_sus() { unghiY -= 5.0f; }
void CALLBACK rot_jos() { unghiY += 5.0f; }
void CALLBACK rot_A() { unghiZ -= 5.0f; }
void CALLBACK rot_Z() { unghiZ += 5.0f; }

// Funcția principală de desenare
void CALLBACK display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // Curățăm ecranul
    glLoadIdentity(); // Resetăm matricea înainte de a aplica noile rotații

    // 1. Aplicăm rotațiile (în ordinea axelor)
    glRotatef(unghiX, 1.0f, 0.0f, 0.0f); // Rotație pe Ox
    glRotatef(unghiY, 0.0f, 1.0f, 0.0f); // Rotație pe Oy
    glRotatef(unghiZ, 0.0f, 0.0f, 1.0f); // Rotație pe Oz

    // 2. Desenăm cubul
    glColor3f(0.0f, 1.0f, 0.0f); // Verde fosforescent
    auxWireCube(1.0f);           // Cub format doar din contururi (Wire)

    auxSwapBuffers(); // Afișăm pe ecran (Double Buffering)
}

int main() {
    auxInitDisplayMode(AUX_DOUBLE | AUX_RGBA | AUX_DEPTH); // Am adăugat DEPTH pt 3D
    auxInitPosition(100, 100, 500, 500);
    auxInitWindow("Ex 1 - Cub 3D Interactiv");
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Fundal negru

    // Legăm tastele de funcțiile de rotație
    auxKeyFunc(AUX_LEFT, rot_stanga);
    auxKeyFunc(AUX_RIGHT, rot_dreapta);
    auxKeyFunc(AUX_UP, rot_sus);
    auxKeyFunc(AUX_DOWN, rot_jos);
    auxKeyFunc(AUX_a, rot_A); // Tasta A pt Oz
    auxKeyFunc(AUX_z, rot_Z); // Tasta Z pt Oz

    auxReshapeFunc(myReshape);

    // Pornim bucla infinită
    auxMainLoop(display);
    return 0;
}
