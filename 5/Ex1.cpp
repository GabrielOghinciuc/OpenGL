#include <windows.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <gl/glaux.h>

// --- Variabile Globale ---
HGLRC hRC = NULL; // Contextul de randare OpenGL
HDC hDC = NULL;   // Contextul ferestrei Windows
const char windowtitle[] = "Aplicatie Win32 - Dreptunghi cu Mouse";
int windowWidth = 800;
int windowHeight = 600;

// Variabile pentru pozitia dreptunghiului
float rect_x = 0.0f;
float rect_y = 0.0f;
bool isDragging = false; // Memoreaza daca butonul stang este apasat

// --- Functia de desenare ---
void deseneaza(void) {
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // Un fundal gri inchis
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0f, 0.5f, 0.0f); // Dreptunghi Portocaliu
    // Desenam dreptunghiul centrat pe coordonatele rect_x si rect_y
    glRectf(rect_x - 0.15f, rect_y - 0.15f, rect_x + 0.15f, rect_y + 0.15f);
}

// --- Functia de setare a modului grafic Win32 ---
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

// --- Functia apelata cand redimensionam fereastra ---
void resizefunc(int w, int h) {
    if (h == 0) h = 1;
    windowWidth = w;
    windowHeight = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Ramanem la coordonatele standard OpenGL [-1.0, 1.0]
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// --- NUCLEUL APLICATIEI: Procesarea mesajelor Windows ---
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

    case WM_PAINT: {
        deseneaza();
        SwapBuffers(hDC);
        ValidateRect(hWnd, NULL);
    } break;

                 // --- EXERCITIUL NOSTRU INCEPE AICI ---
    case WM_LBUTTONDOWN: {
        isDragging = true; // Am apasat click

        // Luam coordonatele in pixeli
        int mouse_x = LOWORD(lParam);
        int mouse_y = HIWORD(lParam);

        // Le transformam in coordonate matematice OpenGL [-1, 1]
        rect_x = ((float)mouse_x / windowWidth) * 2.0f - 1.0f;
        rect_y = 1.0f - ((float)mouse_y / windowHeight) * 2.0f;

        InvalidateRect(hWnd, NULL, FALSE); // Fortam redesenarea ecranului
    } break;

    case WM_LBUTTONUP: {
        isDragging = false; // Am eliberat click-ul
    } break;

    case WM_MOUSEMOVE: {
        // Se misca doar daca click-ul este apasat
        if (isDragging) {
            int mouse_x = LOWORD(lParam);
            int mouse_y = HIWORD(lParam);

            rect_x = ((float)mouse_x / windowWidth) * 2.0f - 1.0f;
            rect_y = 1.0f - ((float)mouse_y / windowHeight) * 2.0f;

            InvalidateRect(hWnd, NULL, FALSE); // Fortam redesenarea ecranului
        }
    } break;
                     // --- EXERCITIUL NOSTRU SE TERMINA AICI ---

    default:
        return (DefWindowProc(hWnd, message, wParam, lParam));
    }
    return (0L);
}

// --- Punctul de intrare in program (Inlocuieste int main) ---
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

    // Bucla infinita care tine fereastra deschisa si "asculta" mouse-ul
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return msg.wParam;
}
