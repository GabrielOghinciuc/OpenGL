#include <gl/glos.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>
#include <iostream>
using namespace std;

float unghiPamant = 0.0f;
float unghiLuna = 0.0f;

void CALLBACK myReshape(GLsizei w, GLsizei h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Lărgim "cutia" în care ne uităm (stânga, dreapta, jos, sus, aproape, departe)
    glOrtho(-1.5, 1.5, -1.5, 1.5, -10.0, 10.0);
    glMatrixMode(GL_MODELVIEW);
}

void CALLBACK display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // 1. Configurarea Luminii (Sursa o punem in centru 0,0,0)
    GLfloat light_position[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    // =====================================
    // SOARELE (Material Emițător - Strălucește)
    // =====================================
    GLfloat mat_sun_emission[] = { 1.0f, 1.0f, 0.0f, 1.0f }; // Galben luminos
    GLfloat mat_null[] = { 0.0f, 0.0f, 0.0f, 1.0f };         // Negru

    glMaterialfv(GL_FRONT, GL_EMISSION, mat_sun_emission);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_null); // Nu reflectă, doar emite
    auxSolidSphere(0.2f);

    // OPRIM emisia pentru restul planetelor (ele doar reflectă)
    glMaterialfv(GL_FRONT, GL_EMISSION, mat_null);

    // =====================================
    // PĂMÂNTUL (Material Difuz)
    // =====================================
    glPushMatrix();
    glRotatef(unghiPamant, 0.0f, 1.0f, 0.0f);
    glTranslatef(0.6f, 0.0f, 0.0f);

    GLfloat mat_earth_diffuse[] = { 0.0f, 0.0f, 1.0f, 1.0f }; // Albastru
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_earth_diffuse);
    auxSolidSphere(0.1f);

    // =====================================
    // LUNA (Material Difuz)
    // =====================================
    glPushMatrix();
    glRotatef(unghiLuna, 0.0f, 1.0f, 0.0f);
    glTranslatef(0.2f, 0.0f, 0.0f);

    GLfloat mat_moon_diffuse[] = { 0.5f, 0.5f, 0.5f, 1.0f }; // Cenușiu
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_moon_diffuse);
    auxSolidSphere(0.04f);

    glPopMatrix();
    glPopMatrix();

    // Actualizăm unghiurile (Luna se mișcă dublu ca viteză)
    unghiPamant += 0.5f;
    unghiLuna += 1.0f;

    auxSwapBuffers();
}

int main() {
    auxInitDisplayMode(AUX_DOUBLE | AUX_RGBA | AUX_DEPTH);
    auxInitPosition(100, 100, 600, 600);
    auxInitWindow("Ex 1 - Sistem Solar Iluminat");

    // Setări vitale pentru Iluminare
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING); // Activăm sistemul de lumini
    glEnable(GL_LIGHT0);   // Aprindem becul 0

    // Setăm culoarea luminii ca fiind albă (lumina pură)
    GLfloat white_light[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_DIFFUSE, white_light);
    glLightfv(GL_LIGHT0, GL_SPECULAR, white_light);

    auxReshapeFunc(myReshape);

    auxIdleFunc(display);
    auxMainLoop(display);
    return 0;
}
