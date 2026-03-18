#include <windows.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>

// --- Variabile Globale Win32 ---
HGLRC hRC = NULL;
HDC hDC = NULL;
const char windowtitle[] = "Toate Primitivele Grafice - Tema Gata!";
int windowWidth = 800;
int windowHeight = 600;

// Modelul pentru fata zambitoare (Exercițiul 4)
GLubyte smiley_pattern[] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xF8, 0x00,
    0x00, 0x7F, 0xFE, 0x00, 0x00, 0xFF, 0xFF, 0x00,
    0x01, 0xFF, 0xFF, 0x80, 0x03, 0xFF, 0xFF, 0xC0,
    0x07, 0xFF, 0xFF, 0xE0, 0x0F, 0xFF, 0xFF, 0xF0,
    0x1F, 0x8F, 0xF1, 0xF8, 0x3F, 0x07, 0xE0, 0xFC,
    0x3F, 0x07, 0xE0, 0xFC, 0x7F, 0x8F, 0xF1, 0xFE,
    0x7F, 0xFF, 0xFF, 0xFE, 0x7F, 0xFF, 0xFF, 0xFE,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x80, 0x01, 0xFF,
    0x7F, 0x00, 0x00, 0xFE, 0x7E, 0x00, 0x00, 0x7E,
    0x3C, 0x00, 0x00, 0x3C, 0x38, 0x00, 0x00, 0x1C,
    0x1F, 0xC0, 0x03, 0xF8, 0x0F, 0xFF, 0xFF, 0xF0,
    0x07, 0xFF, 0xFF, 0xE0, 0x03, 0xFF, 0xFF, 0xC0,
    0x01, 0xFF, 0xFF, 0x80, 0x00, 0xFF, 0xFF, 0x00,
    0x00, 0x7F, 0xFE, 0x00, 0x00, 0x1F, 0xF8, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

// --- NUCLEUL: Functia unde desenam formele ---
void deseneaza(void) {
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    // Curatam si buffer-ul de adancime (obligatoriu ca sa arate bine piramida 3D)
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);

    // ==========================================
    // EX. 1: Hexagon din linii (Stanga-Sus)
    // ==========================================
    glLoadIdentity(); // Resetam centrul ecranului
    glTranslatef(-0.5f, 0.5f, 0.0f); // Mutam "creionul" in stanga-sus
    glScalef(0.5f, 0.5f, 1.0f);      // Desenam forma la 50% marime

    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(0.0f, 0.5f);
    glVertex2f(0.433f, 0.25f);
    glVertex2f(0.433f, -0.25f);
    glVertex2f(0.0f, -0.5f);
    glVertex2f(-0.433f, -0.25f);
    glVertex2f(-0.433f, 0.25f);
    glEnd();

    // ==========================================
    // EX. 2: Stea cu raze (Dreapta-Sus)
    // ==========================================
    glLoadIdentity();
    glTranslatef(0.5f, 0.5f, 0.0f);
    glScalef(0.5f, 0.5f, 1.0f);

    glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(0.0f, 0.0f);  glVertex2f(0.0f, 0.6f);
    glVertex2f(0.0f, 0.0f);  glVertex2f(0.6f, 0.0f);
    glVertex2f(0.0f, 0.0f);  glVertex2f(0.0f, -0.6f);
    glVertex2f(0.0f, 0.0f);  glVertex2f(-0.6f, 0.0f);
    glEnd();

    // ==========================================
    // EX. 3: Piramida (Stanga-Jos)
    // ==========================================
    glLoadIdentity();
    glTranslatef(-0.5f, -0.5f, 0.0f);
    glScalef(0.5f, 0.5f, 0.5f);
    glRotatef(30.0f, 1.0f, 1.0f, 0.0f); // O rotim putin sa para 3D

    glBegin(GL_TRIANGLE_FAN);
    glColor3f(1.0f, 1.0f, 1.0f); glVertex3f(0.0f, 0.5f, 0.0f); // Varful
    glColor3f(1.0f, 0.0f, 0.0f); glVertex3f(-0.5f, -0.5f, 0.5f);
    glColor3f(0.0f, 1.0f, 0.0f); glVertex3f(0.5f, -0.5f, 0.5f);
    glColor3f(0.0f, 0.0f, 1.0f); glVertex3f(0.5f, -0.5f, -0.5f);
    glColor3f(1.0f, 1.0f, 0.0f); glVertex3f(-0.5f, -0.5f, -0.5f);
    glColor3f(1.0f, 0.0f, 0.0f); glVertex3f(-0.5f, -0.5f, 0.5f); // Inchidem evantaiul
    glEnd();

    // ==========================================
    // EX. 4: Smiley Hexagon (Dreapta-Jos)
    // ==========================================
    glLoadIdentity();
    glTranslatef(0.5f, -0.5f, 0.0f);
    glScalef(0.5f, 0.5f, 1.0f);

    glEnable(GL_POLYGON_STIPPLE);
    glPolygonStipple(smiley_pattern);
    glColor3f(1.0f, 0.5f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 0.8f);
    glVertex2f(0.69f, 0.4f);
    glVertex2f(0.69f, -0.4f);
    glVertex2f(0.0f, -0.8f);
    glVertex2f(-0.69f, -0.4f);
    glVertex2f(-0.69f, 0.4f);
    glEnd();
    glDisable(GL_POLYGON_STIPPLE); // Oprim stipple ca sa nu afecteze alte desene
}

// === RESTUL CODULUI WIN32 STANDARD ===

void SetDCPixelFormat(HDC hDC) {
    int nPixelFormat;
    static PIXELFORMATDESCRIPTOR pfd = {
        sizeof(PIXELFORMATDESCRIPTOR), 1,
        PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER,
        PFD_TYPE_RGBA, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        32, 0, 0, PFD_MAIN_PLANE, 0, 0, 0, 0
    };
    nPixelFormat = ChoosePixelFormat(hDC, &pfd);
    SetPixelFormat(hDC, nPixelFormat, &pfd);
}

void resizefunc(int w, int h) {
    if (h == 0) h = 1;
    windowWidth = w;
    windowHeight = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        hDC = GetDC(hWnd);
        SetDCPixelFormat(hDC);
        hRC = wglCreateContext(hDC);
        wglMakeCurrent(hDC, hRC);
        break;
    case WM_DESTROY:
        wglMakeCurrent(hDC, NULL);
        wglDeleteContext(hRC);
        PostQuitMessage(0);
        break;
    case WM_SIZE:
        resizefunc(LOWORD(lParam), HIWORD(lParam));
        break;
    case WM_PAINT:
        deseneaza();
        SwapBuffers(hDC);
        ValidateRect(hWnd, NULL);
        break;
    default:
        return (DefWindowProc(hWnd, message, wParam, lParam));
    }
    return (0L);
}

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    MSG msg;
    WNDCLASS wc;
    HWND hWnd;

    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = (WNDPROC)WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = NULL;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = NULL;
    wc.lpszMenuName = NULL;
    wc.lpszClassName = windowtitle;

    if (RegisterClass(&wc) == 0) return FALSE;

    hWnd = CreateWindow(windowtitle, windowtitle,
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS,
        100, 100, windowWidth, windowHeight,
        NULL, NULL, hInstance, NULL);

    if (hWnd == NULL) return FALSE;

    ShowWindow(hWnd, SW_SHOW);
    UpdateWindow(hWnd);

    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return msg.wParam;
}