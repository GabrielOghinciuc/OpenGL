#include <gl/glos.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>
#include <iostream>
using namespace std;

int main() {
    // Aici nu e animație, deci rămânem la SINGLE buffer
    auxInitDisplayMode(AUX_SINGLE | AUX_RGBA);
    auxInitPosition(100, 100, 600, 600); // Fereastră un pic mai mare să încapă toate
    auxInitWindow("Ex 2 - Toate formele 3D Wire");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.0f, 1.0f, 0.0f); // Le desenăm verde fosforescent (stil Matrix)

    // ============= RÂNDUL 1 (Sus) =============
    glLoadIdentity(); glTranslatef(-0.6f, 0.6f, 0.0f);
    auxWireBox(0.2, 0.2, 0.2); // Paralelipiped

    glLoadIdentity(); glTranslatef(0.0f, 0.6f, 0.0f);
    auxWireCone(0.15, 0.3); // Con

    glLoadIdentity(); glTranslatef(0.6f, 0.6f, 0.0f);
    auxWireCube(0.2); // Cub

    // ============= RÂNDUL 2 (Mijloc-Sus) =============
    glLoadIdentity(); glTranslatef(-0.6f, 0.2f, 0.0f);
    auxWireCylinder(0.15, 0.3); // Cilindru

    glLoadIdentity(); glTranslatef(0.0f, 0.2f, 0.0f);
    auxWireDodecahedron(0.15); // Dodecaedru

    glLoadIdentity(); glTranslatef(0.6f, 0.2f, 0.0f);
    auxWireIcosahedron(0.15); // Icosaedru

    // ============= RÂNDUL 3 (Mijloc-Jos) =============
    glLoadIdentity(); glTranslatef(-0.6f, -0.2f, 0.0f);
    auxWireOctahedron(0.15); // Octaedru

    glLoadIdentity(); glTranslatef(0.0f, -0.2f, 0.0f);
    auxWireSphere(0.15); // Sferă

    glLoadIdentity(); glTranslatef(0.6f, -0.2f, 0.0f);
    auxWireTeapot(0.15); // Ceainicul (clasic în grafica 3D!)

    // ============= RÂNDUL 4 (Jos) =============
    glLoadIdentity(); glTranslatef(-0.3f, -0.6f, 0.0f);
    auxWireTetrahedron(0.15); // Tetraedru

    glLoadIdentity(); glTranslatef(0.3f, -0.6f, 0.0f);
    auxWireTorus(0.05, 0.15); // Tor (Gogoașă)

    // Trimitem totul la placa video
    glFlush();
    system("pause");
    return 0;
}