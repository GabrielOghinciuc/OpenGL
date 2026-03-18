#include <gl/glos.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>
#include <iostream>
using namespace std;

// Variabile globale pentru coordonatele centrului dreptunghiului
float x = 0.0f;
float y = 0.0f;

// Funcțiile CALLBACK care se activează la apăsarea tastelor
void CALLBACK misca_stanga()  { x -= 0.1f; }
void CALLBACK misca_dreapta() { x += 0.1f; }
void CALLBACK misca_sus()     { y += 0.1f; }
void CALLBACK misca_jos()     { y -= 0.1f; }

// Funcția care desenează efectiv cadrul (frame-ul)
void CALLBACK display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0f, 0.0f, 0.0f); // Setăm dreptunghiul roșu
    // Desenăm dreptunghiul folosind coordonatele x și y
    glRectf(x - 0.2f, y - 0.2f, x + 0.2f, y + 0.2f);

    // Folosim SwapBuffers în loc de glFlush() pentru că avem animație
    auxSwapBuffers();
}

int main() {
    // Inițializare cu DOUBLE BUFFERING (pentru animații netede)
    auxInitDisplayMode(AUX_DOUBLE | AUX_RGBA);
    auxInitPosition(100, 100, 500, 500);
    auxInitWindow("Ex 1 - Deplasare din Sageti");
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Fundal negru

    // Legăm tastele fizice de funcțiile noastre
    auxKeyFunc(AUX_LEFT, misca_stanga);
    auxKeyFunc(AUX_RIGHT, misca_dreapta);
    auxKeyFunc(AUX_UP, misca_sus);
    auxKeyFunc(AUX_DOWN, misca_jos);

    // Pornim "motorul" care desenează la infinit
    auxMainLoop(display);

    return 0;
}
