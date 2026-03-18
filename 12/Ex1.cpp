#include <gl/glos.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>
#include <iostream>
using namespace std;

float rot = 0.0f; // Variabila pentru rotatia piramidei

// --- 1. Generam Textura in Memorie ---
#define TEX_SIZE 64
GLubyte texturaTrepte[TEX_SIZE][TEX_SIZE][3];

void creareTextura() {
    for (int i = 0; i < TEX_SIZE; i++) {
        for (int j = 0; j < TEX_SIZE; j++) {
            // Cream un model de tabla de sah (alb-negru) care va arata ca niste trepte
            int c = ((((i & 0x8) == 0) ^ ((j & 0x8) == 0))) * 255;

            // Putem da o nuanta de caramiziu/portocaliu treptelor
            texturaTrepte[i][j][0] = (GLubyte)c;       // Rosu
            texturaTrepte[i][j][1] = (GLubyte)(c / 2);   // Verde (mai putin verde = portocaliu)
            texturaTrepte[i][j][2] = (GLubyte)0;       // Albastru
        }
    }
}

// --- 2. Functia de Afisare ---
void CALLBACK display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Mutam camera inapoi ca sa vedem piramida intreaga
    glTranslatef(0.0f, -0.5f, -3.0f);

    // Rotim piramida continuu
    glRotatef(30.0f, 1.0f, 0.0f, 0.0f); // Inclinata putin in fata
    glRotatef(rot, 0.0f, 1.0f, 0.0f);   // Rotatie in jurul propriei axe

    // === DESENAM PIRAMIDA TEXTURATA ===
    glBegin(GL_TRIANGLES);

    // Fata din FATA
    glTexCoord2f(0.5f, 1.0f); glVertex3f(0.0f, 1.0f, 0.0f);   // Varf (mijloc-sus pe textura)
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f); // Stanga-jos
    glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);  // Dreapta-jos

    // Fata din DREAPTA
    glTexCoord2f(0.5f, 1.0f); glVertex3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, -1.0f);

    // Fata din SPATE
    glTexCoord2f(0.5f, 1.0f); glVertex3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, -1.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);

    // Fata din STANGA
    glTexCoord2f(0.5f, 1.0f); glVertex3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);

    glEnd();

    // Desenam si BAZA piramidei (un patrat / quad)
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, -1.0f, -1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, -1.0f, -1.0f);
    glEnd();

    // Actualizam unghiul pentru rotatie
    rot += 1.0f;

    auxSwapBuffers();
}

// Configuram unghiul de vizualizare (Perspectiva)
void CALLBACK myReshape(GLsizei w, GLsizei h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (GLfloat)w / (GLfloat)h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

int main() {
    creareTextura(); // 1. Preparam imaginea in memorie

    auxInitDisplayMode(AUX_DOUBLE | AUX_RGBA | AUX_DEPTH);
    auxInitPosition(100, 100, 600, 600);
    auxInitWindow("Piramida Texturata");

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // Fundal gri inchis
    glEnable(GL_DEPTH_TEST);              // Activam 3D-ul

    // --- 2. INITIALIZAM TEXTURA ---
    glEnable(GL_TEXTURE_2D); // Spunem OpenGL-ului ca vom folosi texturi

    // Setam cum sa intinda poza daca e prea mica sau prea mare (Filtre)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

    // Incarcam efectiv matricea generata de noi in memoria placii video
    glTexImage2D(GL_TEXTURE_2D, 0, 3, TEX_SIZE, TEX_SIZE, 0, GL_RGB, GL_UNSIGNED_BYTE, texturaTrepte);

    // Activam functia de redimensionare si motorul de rotatie continua
    auxReshapeFunc(myReshape);
    auxIdleFunc(display);

    auxMainLoop(display);
    return 0;
}
