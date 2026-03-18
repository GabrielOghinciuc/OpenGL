#include <gl/glos.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>
#include <math.h>

float a = 0.0f, b = 0.0f; // Rotatiile tetraedrului

GLfloat plan[4][3] = { {-500,-50,500}, {500,-50,500}, {500,-50,-500}, {-500,-50,-500} };
GLfloat plan_[4][3] = { {-500,-49.9f,500}, {500,-49.9f,500}, {500,-49.9f,-500}, {-500,-49.9f,-500} };

// (Pune aceleasi functii calcNormal si MakeShadowMatrix din codurile de mai sus aici)
// --- Functii Matematice ---
void calcNormal(GLfloat p[3][3], GLfloat out[4]) {
    float v1[3] = { p[0][0] - p[1][0], p[0][1] - p[1][1], p[0][2] - p[1][2] };
    float v2[3] = { p[1][0] - p[2][0], p[1][1] - p[2][1], p[1][2] - p[2][2] };
    out[0] = v1[1] * v2[2] - v1[2] * v2[1]; out[1] = v1[2] * v2[0] - v1[0] * v2[2]; out[2] = v1[0] * v2[1] - v1[1] * v2[0];
    float len = sqrt(out[0] * out[0] + out[1] * out[1] + out[2] * out[2]);
    if (len == 0.0f) len = 1.0f; out[0] /= len; out[1] /= len; out[2] /= len;
}
void MakeShadowMatrix(GLfloat points[4][3], GLfloat lightPos[4], GLfloat destMat[4][4]) {
    GLfloat planeCoeff[4], dot;
    GLfloat p3[3][3] = { {points[0][0], points[0][1], points[0][2]}, {points[1][0], points[1][1], points[1][2]}, {points[2][0], points[2][1], points[2][2]} };
    calcNormal(p3, planeCoeff);
    planeCoeff[3] = -((planeCoeff[0] * points[2][0]) + (planeCoeff[1] * points[2][1]) + (planeCoeff[2] * points[2][2]));
    dot = planeCoeff[0] * lightPos[0] + planeCoeff[1] * lightPos[1] + planeCoeff[2] * lightPos[2] + planeCoeff[3] * lightPos[3];
    destMat[0][0] = dot - lightPos[0] * planeCoeff[0]; destMat[1][0] = 0.0f - lightPos[0] * planeCoeff[1]; destMat[2][0] = 0.0f - lightPos[0] * planeCoeff[2]; destMat[3][0] = 0.0f - lightPos[0] * planeCoeff[3];
    destMat[0][1] = 0.0f - lightPos[1] * planeCoeff[0]; destMat[1][1] = dot - lightPos[1] * planeCoeff[1]; destMat[2][1] = 0.0f - lightPos[1] * planeCoeff[2]; destMat[3][1] = 0.0f - lightPos[1] * planeCoeff[3];
    destMat[0][2] = 0.0f - lightPos[2] * planeCoeff[0]; destMat[1][2] = 0.0f - lightPos[2] * planeCoeff[1]; destMat[2][2] = dot - lightPos[2] * planeCoeff[2]; destMat[3][2] = 0.0f - lightPos[2] * planeCoeff[3];
    destMat[0][3] = 0.0f - lightPos[3] * planeCoeff[0]; destMat[1][3] = 0.0f - lightPos[3] * planeCoeff[1]; destMat[2][3] = 0.0f - lightPos[3] * planeCoeff[2]; destMat[3][3] = dot - lightPos[3] * planeCoeff[3];
}

void CALLBACK rot_stanga() { a -= 5.0f; } void CALLBACK rot_dreapta() { a += 5.0f; }
void CALLBACK rot_sus() { b -= 5.0f; } void CALLBACK rot_jos() { b += 5.0f; }

void CALLBACK display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();

    glEnable(GL_DEPTH_TEST); glEnable(GL_LIGHTING); glEnable(GL_COLOR_MATERIAL);

    // LUMINA 1 (Stanga)
    GLfloat lightPos1[] = { -70.0f, 60.0f, -100.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos1);
    glEnable(GL_LIGHT0);

    // LUMINA 2 (Dreapta)
    GLfloat lightPos2[] = { 70.0f, 60.0f, -100.0f, 1.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, lightPos2);
    glEnable(GL_LIGHT1);

    // Calculam 2 Matrici de Umbra
    GLfloat shadowMat1[4][4], shadowMat2[4][4];
    MakeShadowMatrix(plan_, lightPos1, shadowMat1);
    MakeShadowMatrix(plan_, lightPos2, shadowMat2);

    // 1. DESENAM UMBRELE
    glDisable(GL_LIGHTING); // Oprim lumina pt a desena umbrele "flat"
    glColor3f(0.1f, 0.1f, 0.1f); // Culoarea umbrei

    // Umbra de la Lumina 1
    glPushMatrix();
    glMultMatrixf((GLfloat*)shadowMat1);
    glTranslatef(0.0f, 0.0f, -150.0f); glRotatef(a, 0, 1, 0); glRotatef(b, 1, 0, 0);
    auxSolidTetrahedron(20.0f);
    glPopMatrix();

    // Umbra de la Lumina 2
    glPushMatrix();
    glMultMatrixf((GLfloat*)shadowMat2);
    glTranslatef(0.0f, 0.0f, -150.0f); glRotatef(a, 0, 1, 0); glRotatef(b, 1, 0, 0);
    auxSolidTetrahedron(20.0f);
    glPopMatrix();

    glEnable(GL_LIGHTING); // Repornim lumina pentru obiect si podea

    // 2. DESENAM TETRAEDRUL
    glPushMatrix();
    glColor3f(0.2f, 0.6f, 1.0f); // Culoare albastra
    glTranslatef(0.0f, 0.0f, -150.0f);
    glRotatef(a, 0.0f, 1.0f, 0.0f); glRotatef(b, 1.0f, 0.0f, 0.0f);
    auxSolidTetrahedron(20.0f);
    glPopMatrix();

    // 3. DESENAM PODEAUA
    glPushMatrix();
    glColor3f(0.6f, 0.6f, 0.6f); // Podea de beton (gri deschis)
    glBegin(GL_QUADS); glVertex3fv(plan[0]); glVertex3fv(plan[1]); glVertex3fv(plan[2]); glVertex3fv(plan[3]); glEnd();
    glPopMatrix();

    auxSwapBuffers();
}

void CALLBACK myReshape(GLsizei w, GLsizei h) {
    if (h == 0) h = 1; glViewport(0, 0, w, h); glMatrixMode(GL_PROJECTION); glLoadIdentity(); gluPerspective(60.0, (GLfloat)w / (GLfloat)h, 1.0, 1000.0); glMatrixMode(GL_MODELVIEW);
}

int main() {
    auxInitDisplayMode(AUX_DOUBLE | AUX_RGBA | AUX_DEPTH); auxInitPosition(100, 100, 800, 600); auxInitWindow("Ex 4 - Tetraedru cu 2 Lumini si 2 Umbre");
    auxKeyFunc(AUX_LEFT, rot_stanga); auxKeyFunc(AUX_RIGHT, rot_dreapta); auxKeyFunc(AUX_UP, rot_sus); auxKeyFunc(AUX_DOWN, rot_jos);
    auxReshapeFunc(myReshape); auxIdleFunc(display); auxMainLoop(display); return 0;
}
