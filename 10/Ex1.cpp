#include <gl/glos.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>
#include <math.h>

// --- Variabile Globale ---
int obiect_selectat = 0; // 0 = Con, 1 = Tor (Gogoasa)
float rotConX = 0.0f, rotConY = 0.0f;
float rotTorX = 0.0f, rotTorY = 0.0f;

GLfloat plan[4][3] = { {-500,-50,500}, {500,-50,500}, {500,-50,-500}, {-500,-50,-500} };
GLfloat plan_[4][3] = { {-500,-49.9f,500}, {500,-49.9f,500}, {500,-49.9f,-500}, {-500,-49.9f,-500} };

// --- Functii Matematice ---
void calcNormal(GLfloat p[3][3], GLfloat out[4]) {
    float v1[3] = { p[0][0] - p[1][0], p[0][1] - p[1][1], p[0][2] - p[1][2] };
    float v2[3] = { p[1][0] - p[2][0], p[1][1] - p[2][1], p[1][2] - p[2][2] };
    out[0] = v1[1] * v2[2] - v1[2] * v2[1]; out[1] = v1[2] * v2[0] - v1[0] * v2[2]; out[2] = v1[0] * v2[1] - v1[1] * v2[0];
    float len = sqrt(out[0] * out[0] + out[1] * out[1] + out[2] * out[2]);
    if (len == 0.0f) len = 1.0f;
    out[0] /= len; out[1] /= len; out[2] /= len;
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

// --- Controale ---
void CALLBACK rot_stanga() { if (obiect_selectat == 0) rotConY -= 5.0f; else rotTorY -= 5.0f; }
void CALLBACK rot_dreapta() { if (obiect_selectat == 0) rotConY += 5.0f; else rotTorY += 5.0f; }
void CALLBACK rot_sus() { if (obiect_selectat == 0) rotConX -= 5.0f; else rotTorX -= 5.0f; }
void CALLBACK rot_jos() { if (obiect_selectat == 0) rotConX += 5.0f; else rotTorX += 5.0f; }
void CALLBACK schimba_obiect() { obiect_selectat = 1 - obiect_selectat; } // Comuta 0 <-> 1

void CALLBACK display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glEnable(GL_DEPTH_TEST); glEnable(GL_LIGHTING); glEnable(GL_LIGHT0); glEnable(GL_COLOR_MATERIAL);

    GLfloat lightPos[] = { 0.0f, 80.0f, -100.0f, 1.0f }; // Lumina centrala sus
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

    GLfloat shadowMat[4][4];
    MakeShadowMatrix(plan_, lightPos, shadowMat);

    // 1. UMBRE
    glPushMatrix();
    glMultMatrixf((GLfloat*)shadowMat);
    glColor3f(0.1f, 0.1f, 0.1f); // Umbra Con
    glPushMatrix(); glTranslatef(-40.0f, 0.0f, -150.0f); glRotatef(rotConY, 0, 1, 0); glRotatef(rotConX, 1, 0, 0); auxSolidCone(15.0f, 30.0f); glPopMatrix();

    glColor3f(0.1f, 0.1f, 0.1f); // Umbra Tor
    glPushMatrix(); glTranslatef(40.0f, 0.0f, -150.0f); glRotatef(rotTorY, 0, 1, 0); glRotatef(rotTorX, 1, 0, 0); auxSolidTorus(5.0f, 15.0f); glPopMatrix();
    glPopMatrix();

    // 2. OBIECTELE REALE
    glPushMatrix();
    if (obiect_selectat == 0) glColor3f(1.0f, 0.2f, 0.2f); else glColor3f(0.5f, 0.1f, 0.1f); // Conul se aprinde cand e selectat
    glTranslatef(-40.0f, 0.0f, -150.0f); glRotatef(rotConY, 0, 1, 0); glRotatef(rotConX, 1, 0, 0); auxSolidCone(15.0f, 30.0f);
    glPopMatrix();

    glPushMatrix();
    if (obiect_selectat == 1) glColor3f(1.0f, 0.8f, 0.2f); else glColor3f(0.5f, 0.4f, 0.1f); // Torul se aprinde cand e selectat
    glTranslatef(40.0f, 0.0f, -150.0f); glRotatef(rotTorY, 0, 1, 0); glRotatef(rotTorX, 1, 0, 0); auxSolidTorus(5.0f, 15.0f);
    glPopMatrix();

    // 3. PODEAUA
    glPushMatrix(); glColor3f(0.3f, 0.5f, 0.3f); glBegin(GL_QUADS); glVertex3fv(plan[0]); glVertex3fv(plan[1]); glVertex3fv(plan[2]); glVertex3fv(plan[3]); glEnd(); glPopMatrix();
    auxSwapBuffers();
}

void CALLBACK myReshape(GLsizei w, GLsizei h) {
    if (h == 0) h = 1; glViewport(0, 0, w, h); glMatrixMode(GL_PROJECTION); glLoadIdentity(); gluPerspective(60.0, (GLfloat)w / (GLfloat)h, 1.0, 1000.0); glMatrixMode(GL_MODELVIEW);
}

int main() {
    auxInitDisplayMode(AUX_DOUBLE | AUX_RGBA | AUX_DEPTH); auxInitPosition(100, 100, 800, 600); auxInitWindow("Ex 3 - Con si Tor (Tasta ENTER)");
    auxKeyFunc(AUX_LEFT, rot_stanga); auxKeyFunc(AUX_RIGHT, rot_dreapta); auxKeyFunc(AUX_UP, rot_sus); auxKeyFunc(AUX_DOWN, rot_jos);
    auxKeyFunc(AUX_RETURN, schimba_obiect); // Tasta ENTER
    auxReshapeFunc(myReshape); auxIdleFunc(display); auxMainLoop(display); return 0;
}
