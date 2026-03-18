#include <gl/glos.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>
#include <iostream>
using namespace std;

int main()
{
    auxInitDisplayMode(AUX_SINGLE | AUX_RGBA);
    // o fereastra mai mare (400x400) ca patratele sa arate bine
    auxInitPosition(100, 100, 400, 400);
    auxInitWindow("Program dreptunghiuri");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);


    glColor3f(1.0f, 0.0f, 0.0f);
    glRectf(-0.9f, 0.1f, -0.1f, 0.9f);

    // Dreptunghi Verde (dreapta-sus)
    glColor3f(0.0f, 1.0f, 0.0f);
    glRectf(0.1f, 0.1f, 0.9f, 0.9f);

    glColor3f(0.0f, 0.0f, 1.0f);
    glRectf(-0.9f, -0.9f, -0.1f, -0.1f);

    glColor3f(1.0f, 1.0f, 0.0f);
    glRectf(0.1f, -0.9f, 0.9f, -0.1f); //patrat dreapta jos

    glColor3f(0.0f, 1.0f, 1.0f); // patrat mijloc
    glRectf(-0.4f, -0.4f, 0.4f, 0.4f);

    glFlush();

    system("pause");
    return 0;
}
