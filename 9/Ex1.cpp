#include <gl/glos.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>
#include <math.h>
#include <iostream>
using namespace std;

// --- Variabile Globale ---
float a = 0.0f, b = 0.0f;    // Unghiuri pentru rotirea ceainicului
float lightAngle = 0.0f;     // Unghi pentru rotirea luminii

// Coordonatele podelei (unde cade umbra)
GLfloat plan[4][3] = {
    {-500.0f, -50.0f,  500.0f},
    { 500.0f, -50.0f,  500.0f},
    { 500.0f, -50.0f, -500.0f},
    {-500.0f, -50.0f, -500.0f}
};

// Podeaua ridicata putin (ca sa nu se suprapuna umbra perfect cu planul - Z-fighting)
GLfloat plan_[4][3] = {
    {-500.0f, -49.9f,  500.0f},
    { 500.0f, -49.9f,  500.0f},
    { 500.0f, -49.9f, -500.0f},
    {-500.0f, -49.9f, -500.0f}
};

// --- Functii Matematice pentru Umbra ---
void calcNormal(GLfloat p[3][3], GLfloat out[4]) {
    float v1[3], v2[3];
    v1[0] = p[0][0] - p[1][0]; v1[1] = p[0][1] - p[1][1]; v1[2] = p[0][2] - p[1][2];
    v2[0] = p[1][0] - p[2][0]; v2[1] = p[1][1] - p[2][1]; v2[2] = p[1][2] - p[2][2];

    out[0] = v1[1] * v2[2] - v1[2] * v2[1];
    out[1] = v1[2] * v2[0] - v1[0] * v2[2];
    out[2] = v1[0] * v2[1] - v1[1] * v2[0];

    float len = sqrt(out[0] * out[0] + out[1] * out[1] + out[2] * out[2]);
    if (len == 0.0f) len = 1.0f;
    out[0] /= len; out[1] /= len; out[2] /= len;
}

void MakeShadowMatrix(GLfloat points[4][3], GLfloat lightPos[4], GLfloat destMat[4][4]) {
    GLfloat planeCoeff[4];
    GLfloat dot;

    GLfloat p3[3][3] = { {points[0][0], points[0][1], points[0][2]},
                        {points[1][0], points[1][1], points[1][2]},
                        {points[2][0], points[2][1], points[2][2]} };

    calcNormal(p3, planeCoeff);
    planeCoeff[3] = -((planeCoeff[0] * points[2][0]) + (planeCoeff[1] * points[2][1]) + (planeCoeff[2] * points[2][2]));

    dot = planeCoeff[0] * lightPos[0] + planeCoeff[1] * lightPos[1] + planeCoeff[2] * lightPos[2] + planeCoeff[3] * lightPos[3];

    destMat[0][0] = dot - lightPos[0] * planeCoeff[0]; destMat[1][0] = 0.0f - lightPos[0] * planeCoeff[1];
    destMat[2][0] = 0.0f - lightPos[0] * planeCoeff[2]; destMat[3][0] = 0.0f - lightPos[0] * planeCoeff[3];

    destMat[0][1] = 0.0f - lightPos[1] * planeCoeff[0]; destMat[1][1] = dot - lightPos[1] * planeCoeff[1];
    destMat[2][1] = 0.0f - lightPos[1] * planeCoeff[2]; destMat[3][1] = 0.0f - lightPos[1] * planeCoeff[3];

    destMat[0][2] = 0.0f - lightPos[2] * planeCoeff[0]; destMat[1][2] = 0.0f - lightPos[2] * planeCoeff[1];
    destMat[2][2] = dot - lightPos[2] * planeCoeff[2]; destMat[3][2] = 0.0f - lightPos[2] * planeCoeff[3];

    destMat[0][3] = 0.0f - lightPos[3] * planeCoeff[0]; destMat[1][3] = 0.0f - lightPos[3] * planeCoeff[1];
    destMat[2][3] = 0.0f - lightPos[3] * planeCoeff[2]; destMat[3][3] = dot - lightPos[3] * planeCoeff[3];
}

// --- Taste ---
void CALLBACK rot_stanga() { a -= 5.0f; }
void CALLBACK rot_dreapta() { a += 5.0f; }
void CALLBACK rot_sus() { b -= 5.0f; }
void CALLBACK rot_jos() { b += 5.0f; }
void CALLBACK misca_lumina() { lightAngle += 0.1f; } // Bara de spatiu

// --- Functia de desenare ---
void CALLBACK display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Setari generale
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    // 1. Calculam pozitia rotativa a luminii
    GLfloat lightPos[] = { sin(lightAngle) * 80.0f, 60.0f, cos(lightAngle) * 80.0f - 150.0f, 1.0f };

    GLfloat ambientLight[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    GLfloat diffuseLight[] = { 0.8f, 0.8f, 0.8f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLight);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseLight);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glEnable(GL_LIGHT0);

    // 2. Desenam Sursa de Lumina (Sfera Galbena)
    glPushAttrib(GL_LIGHTING_BIT);
    glDisable(GL_LIGHTING); // Oprim lumina ca sfera sa fie galben pur
    glPushMatrix();
    glColor3f(1.0f, 1.0f, 0.0f);
    glTranslatef(lightPos[0], lightPos[1], lightPos[2]);
    auxSolidSphere(5.0f);
    glPopMatrix();
    glPopAttrib();

    // 3. Generam Matricea de Umbrire si Desenam UMBRA
    GLfloat shadowMat[4][4];
    MakeShadowMatrix(plan_, lightPos, shadowMat);

    glPushMatrix();
    glMultMatrixf((GLfloat*)shadowMat); // Aplicam strivirea
    glColor3f(0.1f, 0.1f, 0.1f);         // Culoarea umbrei (gri inchis)

    // Transformarile obiectului trebuiesc copiate exact si la umbra!
    glTranslatef(0.0f, 0.0f, -150.0f);
    glRotatef(a, 0.0f, 1.0f, 0.0f);
    glRotatef(b, 1.0f, 0.0f, 0.0f);
    auxSolidTeapot(20.0f);               // Desenam ceainicul umbrit
    glPopMatrix();

    // 4. Desenam OBIECTUL REAL (Ceainicul Rosu)
    glPushMatrix();
    glColor3f(1.0f, 0.2f, 0.2f); // Rosu
    glTranslatef(0.0f, 0.0f, -150.0f);
    glRotatef(a, 0.0f, 1.0f, 0.0f);
    glRotatef(b, 1.0f, 0.0f, 0.0f);
    auxSolidTeapot(20.0f);
    glPopMatrix();

    // 5. Desenam PODEAUA
    glPushMatrix();
    glColor3f(0.3f, 0.6f, 0.3f); // Verde podea
    glBegin(GL_QUADS);
    glVertex3fv(plan[0]); glVertex3fv(plan[1]);
    glVertex3fv(plan[2]); glVertex3fv(plan[3]);
    glEnd();
    glPopMatrix();

    auxSwapBuffers();
}

// --- Micsoram ecranul ca sa vedem scena corect ---
void CALLBACK myReshape(GLsizei w, GLsizei h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (GLfloat)w / (GLfloat)h, 1.0, 1000.0);
    glMatrixMode(GL_MODELVIEW);
}

int main() {
    auxInitDisplayMode(AUX_DOUBLE | AUX_RGBA | AUX_DEPTH);
    auxInitPosition(100, 100, 800, 600);
    auxInitWindow("Ex 2 - Ceainic cu Umbra Matematica");

    auxKeyFunc(AUX_LEFT, rot_stanga);
    auxKeyFunc(AUX_RIGHT, rot_dreapta);
    auxKeyFunc(AUX_UP, rot_sus);
    auxKeyFunc(AUX_DOWN, rot_jos);
    auxKeyFunc(AUX_SPACE, misca_lumina); // Rotim lumina din spatiu

    auxReshapeFunc(myReshape);
    auxIdleFunc(display);
    auxMainLoop(display);
    return 0;
}
