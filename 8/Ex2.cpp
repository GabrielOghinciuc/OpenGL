#include <gl/glos.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>
#include <iostream>
using namespace std;

float rotX = 0.0f;
float rotY = 0.0f;

void CALLBACK rot_stanga() { rotY -= 5.0f; }
void CALLBACK rot_dreapta() { rotY += 5.0f; }
void CALLBACK rot_sus() { rotX -= 5.0f; }
void CALLBACK rot_jos() { rotX += 5.0f; }

// --- SOLUȚIA PENTRU ECRANUL NEGRU ---
// Această funcție lărgește spațiul de vizualizare ca să nu stăm "în" atom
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

    // Lumina (venind din dreapta-sus-față)
    GLfloat light_position[] = { 2.0f, 2.0f, 2.0f, 0.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    // Rotim toată molecula pe baza tastelor
    glRotatef(rotX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);

    // =====================================
    // ATOMUL DE CARBON
    // =====================================
    GLfloat mat_carbon[] = { 0.4f, 0.4f, 0.4f, 1.0f }; // Cenușiu
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_carbon);
    GLfloat mat_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialf(GL_FRONT, GL_SHININESS, 50.0f);

    auxSolidSphere(0.6f);

    // =====================================
    // ATOMII DE HIDROGEN
    // =====================================
    GLfloat mat_hydrogen[] = { 0.2f, 0.8f, 1.0f, 1.0f }; // Albastru deschis
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_hydrogen);

    glPushMatrix(); glTranslatef(0.42f, 0.42f, 0.42f);   auxSolidSphere(0.2f); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.42f, -0.42f, 0.42f); auxSolidSphere(0.2f); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.42f, 0.42f, -0.42f); auxSolidSphere(0.2f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.42f, -0.42f, -0.42f); auxSolidSphere(0.2f); glPopMatrix();

    auxSwapBuffers();
}

int main() {
    auxInitDisplayMode(AUX_DOUBLE | AUX_RGBA | AUX_DEPTH);
    auxInitPosition(100, 100, 600, 600);
    auxInitWindow("Ex 2 - Molecula Metan (CH4)");

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // Fundal gri închis

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_AUTO_NORMAL);
    glEnable(GL_NORMALIZE);

    auxKeyFunc(AUX_LEFT, rot_stanga);
    auxKeyFunc(AUX_RIGHT, rot_dreapta);
    auxKeyFunc(AUX_UP, rot_sus);
    auxKeyFunc(AUX_DOWN, rot_jos);

    // Activăm funcția de redimensionare a camerei (ca să nu mai fie beznă)
    auxReshapeFunc(myReshape);

    auxIdleFunc(display);
    auxMainLoop(display);
    return 0;
}
