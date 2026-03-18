#include <gl/glos.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>
#include <iostream>

using namespace std;

float rot = 0.0f;
GLUquadricObj* cuadrica;

void CALLBACK display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Mutam camera un pic mai in spate ca sa vedem monstrul
    glTranslatef(0.0f, 0.0f, -50.0f);
    glRotatef(rot, 1.0f, 1.0f, 1.0f);

    // ============================================================
    // AICI E DUREREA: 3 bucle imbricate (11 x 11 x 11 = 1.331 iteratii)
    // ============================================================
    for (float x = -10.0f; x <= 10.0f; x += 2.0f) {
        for (float y = -10.0f; y <= 10.0f; y += 2.0f) {
            for (float z = -10.0f; z <= 10.0f; z += 2.0f) {
                glPushMatrix();
                glTranslatef(x, y, z);

                // Generam o culoare haotica pentru fiecare sferă
                glColor3f((x + 10) / 20.0f, (y + 10) / 20.0f, (z + 10) / 20.0f);

                // LOVITURA DE GRAȚIE:
                // Sfera standard din laborator are (30, 30).
                // Noi ii punem (500, 500) = ~250.000 poligoane PER SFERA.
                // 1.331 sfere * 250.000 poligoane = ~332 MILIOANE de poligoane!
                gluSphere(cuadrica, 0.8, 500, 500);

                glPopMatrix();
            }
        }
    }

    rot += 0.5f; // In mod normal se invarte cursiv. Aici va fi un cosmar sacadat.
    auxSwapBuffers();
}

void CALLBACK myReshape(GLsizei w, GLsizei h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (GLfloat)w / (GLfloat)h, 1.0, 200.0);
    glMatrixMode(GL_MODELVIEW);
}

int main() {
    auxInitDisplayMode(AUX_DOUBLE | AUX_RGBA | AUX_DEPTH);
    auxInitPosition(100, 100, 800, 600);
    auxInitWindow("Test de Stres OpenGL ");

    glEnable(GL_DEPTH_TEST);

    // Activam sistemul de lumini ca sa obligam procesorul sa faca matematica
    // in plus pentru absolut fiecare poligon in parte.
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);

    GLfloat light_pos[] = { 50.0f, 50.0f, 50.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);

    cuadrica = gluNewQuadric();
    // GLU_SMOOTH obliga OpenGL sa calculeze modul in care lumina
    // cade pe fiecare varf in parte. Pe 332 de milioane de varfuri.
    gluQuadricNormals(cuadrica, GLU_SMOOTH);

    auxReshapeFunc(myReshape);

    // Motorul de animatie. El va incerca disperat sa cheme display() continuu.
    auxIdleFunc(display);
    auxMainLoop(display);

    return 0;
}
