#include <gl/glos.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>
#include <iostream>
using namespace std;

// --- Variabile Globale ---
GLUquadricObj* cuadrica; // "Aparatul" care deseneaza cuadrice
int stil_desenare = 0;   // 0=FILL, 1=LINE, 2=SILHOUETTE, 3=POINT
float rotatie = 0.0f;    // Pentru a le roti usor sa vedem 3D-ul

// --- Tasta Space ---
void CALLBACK schimba_stil() {
    stil_desenare = (stil_desenare + 1) % 4; // Cicleaza intre 0, 1, 2, 3
}

// --- Functia de Afisare ---
void CALLBACK display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Setam o lumina simpla ca sa vedem volumul formelor
    GLfloat light_pos[] = { 2.0f, 2.0f, 2.0f, 0.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);

    // Setam stilul cuadricei in functie de variabila noastra
    if (stil_desenare == 0)      gluQuadricDrawStyle(cuadrica, GLU_FILL);
    else if (stil_desenare == 1) gluQuadricDrawStyle(cuadrica, GLU_LINE);
    else if (stil_desenare == 2) gluQuadricDrawStyle(cuadrica, GLU_SILHOUETTE);
    else if (stil_desenare == 3) gluQuadricDrawStyle(cuadrica, GLU_POINT);

    // ==========================================
    // 1. SFERA (Stanga-Sus)
    // ==========================================
    glPushMatrix();
    glTranslatef(-1.5f, 1.5f, -5.0f); // O mutam in stanga-sus
    glRotatef(rotatie, 1.0f, 1.0f, 0.0f); // O rotim
    glColor3f(1.0f, 0.2f, 0.2f); // Rosu
    // Parametri: obiectul, raza, felii (slices), segmente (stacks)
    gluSphere(cuadrica, 0.8, 30, 30);
    glPopMatrix();

    // ==========================================
    // 2. CILINDRUL (Dreapta-Sus)
    // ==========================================
    glPushMatrix();
    glTranslatef(1.5f, 1.0f, -5.0f);
    glRotatef(rotatie, 1.0f, 1.0f, 0.0f);
    glColor3f(0.2f, 1.0f, 0.2f); // Verde
    // Parametri: obiectul, raza_baza, raza_varf, inaltime, slices, stacks
    gluCylinder(cuadrica, 0.5, 0.5, 1.5, 30, 30);
    glPopMatrix();

    // ==========================================
    // 3. DISCUL (Stanga-Jos)
    // ==========================================
    glPushMatrix();
    glTranslatef(-1.5f, -1.5f, -5.0f);
    glRotatef(rotatie, 1.0f, 0.0f, 0.0f);
    glColor3f(0.2f, 0.2f, 1.0f); // Albastru
    // Parametri: obiectul, raza_interioara, raza_exterioara, slices, loops
    gluDisk(cuadrica, 0.3, 0.8, 30, 10);
    glPopMatrix();

    // ==========================================
    // 4. DISCUL PARTIAL (Dreapta-Jos)
    // ==========================================
    glPushMatrix();
    glTranslatef(1.5f, -1.5f, -5.0f);
    glRotatef(rotatie, 1.0f, 0.0f, 0.0f);
    glColor3f(1.0f, 1.0f, 0.2f); // Galben
    // Parametri: ob, raza_int, raza_ext, slices, loops, unghi_start, unghi_desenat
    gluPartialDisk(cuadrica, 0.3, 0.8, 30, 10, 45.0, 200.0);
    glPopMatrix();

    // Animam rotatia
    rotatie += 0.5f;

    auxSwapBuffers();
}

// Setari de perspectiva (Camera)
void CALLBACK myReshape(GLsizei w, GLsizei h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (GLfloat)w / (GLfloat)h, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

int main() {
    auxInitDisplayMode(AUX_DOUBLE | AUX_RGBA | AUX_DEPTH);
    auxInitPosition(100, 100, 800, 600);
    auxInitWindow("Nivelul Secret: Cuadrice (Apasa SPACE)");

    // Configuram luminile si materialele pentru aspectul 3D
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);

    // INITIALIZAM CUADRICA
    cuadrica = gluNewQuadric();
    gluQuadricNormals(cuadrica, GLU_SMOOTH); // Normale fine pentru iluminare corecta

    auxKeyFunc(AUX_SPACE, schimba_stil);
    auxReshapeFunc(myReshape);
    auxIdleFunc(display);

    auxMainLoop(display);

    // Desi programul se inchide aici, e buna practica sa stergem cuadrica din memorie
    gluDeleteQuadric(cuadrica);
    return 0;
}