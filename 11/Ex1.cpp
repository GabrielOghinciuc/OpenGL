#include <gl/glos.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>
#include <stdlib.h> // Necesara pentru functia malloc()
#include <iostream>
using namespace std;

// --- Variabile Globale ---
int steag_selectat = 0; // 0=RO, 1=FR, 2=DE
int w = 120, h = 60;    // Dimensiunile imaginii (Lungimea = 2 * Inaltimea)

// Pointeri pentru vectorii de imagine
GLubyte* flagRO, * flagFR, * flagDE;

// --- Functia care deseneaza pixelii in memorie ---
void creazaSteaguri() {
    // Alocam memorie: Latime * Inaltime * 3 culori (R, G, B)
    flagRO = (GLubyte*)malloc(w * h * 3);
    flagFR = (GLubyte*)malloc(w * h * 3);
    flagDE = (GLubyte*)malloc(w * h * 3);

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int i = (y * w + x) * 3; // Indexul curent în vector

            // 1. ROMÂNIA: Albastru, Galben, Rosu (Dungi verticale)
            if (x < w / 3) { flagRO[i] = 0;   flagRO[i + 1] = 0;   flagRO[i + 2] = 255; } // Albastru
            else if (x < 2 * w / 3) { flagRO[i] = 255; flagRO[i + 1] = 255; flagRO[i + 2] = 0; } // Galben
            else { flagRO[i] = 255; flagRO[i + 1] = 0;   flagRO[i + 2] = 0; } // Rosu

            // 2. FRANȚA: Albastru, Alb, Rosu (Dungi verticale)
            if (x < w / 3) { flagFR[i] = 0;   flagFR[i + 1] = 0;   flagFR[i + 2] = 255; } // Albastru
            else if (x < 2 * w / 3) { flagFR[i] = 255; flagFR[i + 1] = 255; flagFR[i + 2] = 255; } // Alb
            else { flagFR[i] = 255; flagFR[i + 1] = 0;   flagFR[i + 2] = 0; } // Rosu

            // 3. GERMANIA: Negru, Rosu, Galben (Dungi orizontale)
            // Atentie: In OpenGL imaginile se deseneaza de jos in sus!
            if (y < h / 3) { flagDE[i] = 255; flagDE[i + 1] = 255; flagDE[i + 2] = 0; } // Galben (Jos)
            else if (y < 2 * h / 3) { flagDE[i] = 255; flagDE[i + 1] = 0;   flagDE[i + 2] = 0; } // Rosu (Mijloc)
            else { flagDE[i] = 0;   flagDE[i + 1] = 0;   flagDE[i + 2] = 0; } // Negru (Sus)
        }
    }
}

// --- Tasta Space ---
void CALLBACK schimba_steag() {
    steag_selectat = (steag_selectat + 1) % 3; // Cicleaza intre 0, 1 si 2
}

// --- Functia de Afisare ---
void CALLBACK display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Foarte important pentru afisarea corecta a vectorilor de pixeli:
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // 1. Desenam ROMANIA
    if (steag_selectat == 0) {
        glRasterPos3f(-2.0f, 0.5f, -4.0f); // Mai sus si mai in fata
        glPixelZoom(2.0f, 2.0f);           // Marim imaginea de 2 ori
    }
    else {
        glRasterPos3f(-2.0f, 0.0f, -5.0f); // La locul normal
        glPixelZoom(1.0f, 1.0f);
    }
    glDrawPixels(w, h, GL_RGB, GL_UNSIGNED_BYTE, flagRO);

    // 2. Desenam FRANTA (in mijloc)
    if (steag_selectat == 1) {
        glRasterPos3f(-0.5f, 0.5f, -4.0f);
        glPixelZoom(2.0f, 2.0f);
    }
    else {
        glRasterPos3f(-0.5f, 0.0f, -5.0f);
        glPixelZoom(1.0f, 1.0f);
    }
    glDrawPixels(w, h, GL_RGB, GL_UNSIGNED_BYTE, flagFR);

    // 3. Desenam GERMANIA (in dreapta)
    if (steag_selectat == 2) {
        glRasterPos3f(1.0f, 0.5f, -4.0f);
        glPixelZoom(2.0f, 2.0f);
    }
    else {
        glRasterPos3f(1.0f, 0.0f, -5.0f);
        glPixelZoom(1.0f, 1.0f);
    }
    glDrawPixels(w, h, GL_RGB, GL_UNSIGNED_BYTE, flagDE);

    auxSwapBuffers();
}

// --- Configuram Camera ---
void CALLBACK myReshape(GLsizei width, GLsizei height) {
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (GLfloat)width / (GLfloat)height, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

int main() {
    creazaSteaguri(); // Cream vectorii de pixeli INAINTE sa afisam

    auxInitDisplayMode(AUX_DOUBLE | AUX_RGBA | AUX_DEPTH);
    auxInitPosition(100, 100, 800, 400); // O fereastra mai lata ca sa incapa toate
    auxInitWindow("Ultimul Laborator - Imagini Raster (Apasa SPACE)");

    glClearColor(0.2f, 0.2f, 0.2f, 1.0f); // Fundal gri sa iasa in evidenta steagurile
    glEnable(GL_DEPTH_TEST);

    // Activam bara de spatiu
    auxKeyFunc(AUX_SPACE, schimba_steag);

    auxReshapeFunc(myReshape);
    auxIdleFunc(display);
    auxMainLoop(display);
    return 0;
}
