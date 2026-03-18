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
    glLoadIdentity(); // Ne poziționăm în centrul ecranului (0,0,0)

    // =====================================
    // 1. SOARELE (Centrul sistemului)
    // =====================================
    glColor3f(1.0f, 1.0f, 0.0f); // Galben
    auxSolidSphere(0.2f);        // Desenăm Soarele

    // =====================================
    // 2. PĂMÂNTUL (Se rotește în jurul Soarelui)
    // =====================================
    glPushMatrix(); // SALVĂM poziția curentă (centrul Soarelui)

    // Rotim și împingem Pământul pe orbită
    glRotatef(unghiPamant, 0.0f, 1.0f, 0.0f); // Rotația orbitei Pământului
    glTranslatef(0.6f, 0.0f, 0.0f);           // Distanța Pământ - Soare

    glColor3f(0.0f, 0.0f, 1.0f); // Albastru
    auxSolidSphere(0.1f);        // Desenăm Pământul

    // =====================================
    // 3. LUNA (Se rotește în jurul Pământului)
    // =====================================
    glPushMatrix(); // SALVĂM poziția curentă (centrul Pământului)

    // Rotim și împingem Luna pe orbită
    glRotatef(unghiLuna, 0.0f, 1.0f, 0.0f); // Rotația orbitei Lunii
    glTranslatef(0.2f, 0.0f, 0.0f);         // Distanța Lună - Pământ

    glColor3f(0.5f, 0.5f, 0.5f); // Cenușiu
    auxSolidSphere(0.04f);       // Desenăm Luna

    glPopMatrix(); // NE ÎNTOARCEM la Pământ
    // =====================================

    glPopMatrix(); // NE ÎNTOARCEM la Soare
    // =====================================

    // Actualizăm unghiurile pentru cadrul (frame-ul) următor
    // Luna se mișcă de două ori mai repede
    unghiPamant += 1.0f;
    unghiLuna += 2.0f;

    auxSwapBuffers(); // Afișăm pe ecran
}

int main() {
    // Activari vitale pentru 3D (Z-Buffer)
    auxInitDisplayMode(AUX_DOUBLE | AUX_RGBA | AUX_DEPTH);
    auxInitPosition(100, 100, 600, 600);
    auxInitWindow("Ex 2 - Soare, Pamant, Luna");

    glClearColor(0.05f, 0.05f, 0.05f, 1.0f); // Un fundal de "spațiu cosmic"

    // Activăm testul de adâncime ca planetele să se poată ascunde una în spatele celeilalte
    glEnable(GL_DEPTH_TEST);

    auxReshapeFunc(myReshape);

    // auxIdleFunc este motorul de animație automat (cheamă funcția continuu)
    auxIdleFunc(display);

    auxMainLoop(display);
    return 0;
}
