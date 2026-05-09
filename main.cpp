/*
 * ============================================================
 *  2D Graphics Drawing & Transformation Simulator
 *  Using C++ + OpenGL (GLUT/freeglut)
 * ------------------------------------------------------------
 *  Algorithms Implemented:
 *    - DDA Line Drawing Algorithm
 *    - Midpoint Circle Drawing Algorithm
 *  Transformations:
 *    - Translation
 *    - Rotation
 *    - Scaling
 * ============================================================
 */

#ifdef _WIN32
#include <windows.h>
#endif

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <cmath>
#include <vector>
#include <string>
#include <cstdio>

// ─── Constants ───────────────────────────────────────────────
const int WINDOW_W = 900;
const int WINDOW_H = 650;
const int CANVAS_X = 200;   // canvas starts after menu panel
const float PI = 3.14159265f;

// ─── Data Structures ─────────────────────────────────────────
enum ShapeType { LINE, CIRCLE };
enum Mode      { DRAW_LINE, DRAW_CIRCLE };
enum TransformType { TRANS_NONE, TRANS_TRANSLATE, TRANS_ROTATE, TRANS_SCALE };

struct Color3 { float r, g, b; };

struct Shape {
    ShapeType type;
    // Line: (x1,y1)-(x2,y2)   Circle: center(cx,cy) radius r
    float x1, y1, x2, y2;
    float cx, cy, r;
    Color3 color;
};

// ─── Globals ─────────────────────────────────────────────────
std::vector<Shape> shapes;
Mode      currentMode     = DRAW_LINE;
bool      waitingForSecond = false;
float     firstX, firstY;

// Transform parameters
float tx = 30.0f, ty = 30.0f;   // translate
float angle = 45.0f;            // rotate degrees
float sx = 1.5f, sy = 1.5f;    // scale

// Draw color (default blue)
Color3 drawColor = {0.1f, 0.4f, 0.85f};

// Status message shown at bottom
char statusMsg[256] = "Select mode and click on canvas.";

// ─── Utility ─────────────────────────────────────────────────
void setStatus(const char* msg) {
    snprintf(statusMsg, sizeof(statusMsg), "%s", msg);
}

// Convert window coords (origin top-left) to OpenGL coords (origin bottom-left)
float winToGLx(int x) { return (float)x; }
float winToGLy(int y) { return (float)(WINDOW_H - y); }

bool inCanvas(int x, int y) {
    return x >= CANVAS_X && x <= WINDOW_W && y >= 0 && y <= WINDOW_H;
}

// ─── DDA Line Algorithm ──────────────────────────────────────
void ddaLine(float x1, float y1, float x2, float y2, Color3 c) {
    glColor3f(c.r, c.g, c.b);
    glPointSize(1.5f);
    glBegin(GL_POINTS);

    float dx = x2 - x1;
    float dy = y2 - y1;
    float steps = (fabsf(dx) > fabsf(dy)) ? fabsf(dx) : fabsf(dy);

    if (steps == 0) { glEnd(); return; }

    float xi = dx / steps;
    float yi = dy / steps;
    float x = x1, y = y1;

    for (int i = 0; i <= (int)steps; i++) {
        glVertex2f(x, y);
        x += xi;
        y += yi;
    }
    glEnd();
}

// ─── Midpoint Circle Algorithm ───────────────────────────────
void plotCirclePoints(float cx, float cy, float x, float y, Color3 c) {
    glColor3f(c.r, c.g, c.b);
    glVertex2f(cx + x, cy + y);
    glVertex2f(cx - x, cy + y);
    glVertex2f(cx + x, cy - y);
    glVertex2f(cx - x, cy - y);
    glVertex2f(cx + y, cy + x);
    glVertex2f(cx - y, cy + x);
    glVertex2f(cx + y, cy - x);
    glVertex2f(cx - y, cy - x);
}

void midpointCircle(float cx, float cy, float radius, Color3 c) {
    glPointSize(1.5f);
    glBegin(GL_POINTS);

    float x = 0;
    float y = radius;
    float p = 1.0f - radius;   // initial decision parameter

    plotCirclePoints(cx, cy, x, y, c);

    while (x < y) {
        x++;
        if (p < 0) {
            p += 2 * x + 1;
        } else {
            y--;
            p += 2 * (x - y) + 1;
        }
        plotCirclePoints(cx, cy, x, y, c);
    }
    glEnd();
}

// ─── Draw a Shape ────────────────────────────────────────────
void drawShape(const Shape& s) {
    if (s.type == LINE) {
        ddaLine(s.x1, s.y1, s.x2, s.y2, s.color);
    } else {
        midpointCircle(s.cx, s.cy, s.r, s.color);
    }
}

// ─── Centroid of all shapes (for rotate/scale pivot) ─────────
void getCentroid(float& cx, float& cy) {
    if (shapes.empty()) { cx = WINDOW_W / 2.0f; cy = WINDOW_H / 2.0f; return; }
    cx = 0; cy = 0;
    for (auto& s : shapes) {
        if (s.type == LINE)   { cx += (s.x1 + s.x2) / 2; cy += (s.y1 + s.y2) / 2; }
        else                  { cx += s.cx;               cy += s.cy; }
    }
    cx /= shapes.size();
    cy /= shapes.size();
}

// ─── Transformations ─────────────────────────────────────────
void applyTranslation() {
    for (auto& s : shapes) {
        if (s.type == LINE) { s.x1 += tx; s.y1 += ty; s.x2 += tx; s.y2 += ty; }
        else                { s.cx += tx; s.cy += ty; }
    }
    setStatus("Translation applied.");
    glutPostRedisplay();
}

void applyRotation() {
    float rad = angle * PI / 180.0f;
    float cosA = cosf(rad), sinA = sinf(rad);
    float px, py;
    getCentroid(px, py);

    auto rotPt = [&](float& x, float& y) {
        float dx = x - px, dy = y - py;
        x = px + dx * cosA - dy * sinA;
        y = py + dx * sinA + dy * cosA;
    };

    for (auto& s : shapes) {
        if (s.type == LINE) { rotPt(s.x1, s.y1); rotPt(s.x2, s.y2); }
        else                { rotPt(s.cx, s.cy); }
    }
    setStatus("Rotation applied.");
    glutPostRedisplay();
}

void applyScaling() {
    float px, py;
    getCentroid(px, py);

    auto scalePt = [&](float& x, float& y) {
        x = px + (x - px) * sx;
        y = py + (y - py) * sy;
    };

    for (auto& s : shapes) {
        if (s.type == LINE) { scalePt(s.x1, s.y1); scalePt(s.x2, s.y2); }
        else                { scalePt(s.cx, s.cy); s.r *= (sx + sy) / 2.0f; }
    }
    setStatus("Scaling applied.");
    glutPostRedisplay();
}

// ─── Text Rendering ──────────────────────────────────────────
void drawText(float x, float y, const char* text, float r, float g, float b) {
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    for (const char* c = text; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
}

void drawTextLarge(float x, float y, const char* text, float r, float g, float b) {
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    for (const char* c = text; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
}

// ─── Draw UI Panel (left sidebar) ────────────────────────────
void drawPanel() {
    // Panel background
    glColor3f(0.95f, 0.95f, 0.97f);
    glBegin(GL_QUADS);
        glVertex2f(0, 0); glVertex2f(CANVAS_X, 0);
        glVertex2f(CANVAS_X, WINDOW_H); glVertex2f(0, WINDOW_H);
    glEnd();

    // Panel border
    glColor3f(0.75f, 0.75f, 0.80f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
        glVertex2f(CANVAS_X, 0); glVertex2f(CANVAS_X, WINDOW_H);
    glEnd();

    float y = WINDOW_H - 20;

    // Title
    drawTextLarge(10, y, "Graphics Sim", 0.1f, 0.3f, 0.7f); y -= 30;

    glColor3f(0.7f, 0.7f, 0.75f);
    glBegin(GL_LINES); glVertex2f(5, y); glVertex2f(CANVAS_X-5, y); glEnd();
    y -= 18;

    // ── DRAW MODE ──
    drawText(10, y, "-- DRAW MODE --", 0.3f, 0.3f, 0.3f); y -= 20;

    // Line button
    float btnY = y - 16;
    if (currentMode == DRAW_LINE)
        { glColor3f(0.1f,0.4f,0.85f); glBegin(GL_QUADS); glVertex2f(5,btnY); glVertex2f(CANVAS_X-5,btnY); glVertex2f(CANVAS_X-5,btnY+18); glVertex2f(5,btnY+18); glEnd(); }
    drawText(12, btnY+4, "[L] Draw Line (DDA)", currentMode==DRAW_LINE?1.0f:0.2f, currentMode==DRAW_LINE?1.0f:0.2f, currentMode==DRAW_LINE?1.0f:0.2f);
    y -= 24;

    // Circle button
    btnY = y - 16;
    if (currentMode == DRAW_CIRCLE)
        { glColor3f(0.1f,0.4f,0.85f); glBegin(GL_QUADS); glVertex2f(5,btnY); glVertex2f(CANVAS_X-5,btnY); glVertex2f(CANVAS_X-5,btnY+18); glVertex2f(5,btnY+18); glEnd(); }
    drawText(12, btnY+4, "[C] Draw Circle", currentMode==DRAW_CIRCLE?1.0f:0.2f, currentMode==DRAW_CIRCLE?1.0f:0.2f, currentMode==DRAW_CIRCLE?1.0f:0.2f);
    y -= 30;

    glColor3f(0.7f, 0.7f, 0.75f);
    glBegin(GL_LINES); glVertex2f(5,y); glVertex2f(CANVAS_X-5,y); glEnd();
    y -= 18;

    // ── TRANSFORMATIONS ──
    drawText(10, y, "-- TRANSFORMATIONS --", 0.3f, 0.3f, 0.3f); y -= 20;

    char buf[80];

    // Translate
    drawText(10, y, "[T] Translate", 0.1f, 0.55f, 0.3f); y -= 16;
    snprintf(buf, sizeof(buf), "  tx=%.0f  ty=%.0f", tx, ty);
    drawText(10, y, buf, 0.4f, 0.4f, 0.4f); y -= 16;
    drawText(10, y, "  +/-: change tx", 0.5f, 0.5f, 0.5f); y -= 14;
    drawText(10, y, "  9/0: change ty", 0.5f, 0.5f, 0.5f); y -= 20;

    // Rotate
    drawText(10, y, "[R] Rotate", 0.75f, 0.35f, 0.1f); y -= 16;
    snprintf(buf, sizeof(buf), "  angle=%.0f deg", angle);
    drawText(10, y, buf, 0.4f, 0.4f, 0.4f); y -= 16;
    drawText(10, y, "  [/]: change angle", 0.5f, 0.5f, 0.5f); y -= 20;

    // Scale
    drawText(10, y, "[S] Scale", 0.6f, 0.1f, 0.6f); y -= 16;
    snprintf(buf, sizeof(buf), "  sx=%.1f  sy=%.1f", sx, sy);
    drawText(10, y, buf, 0.4f, 0.4f, 0.4f); y -= 16;
    drawText(10, y, "  1/2: sx  3/4: sy", 0.5f, 0.5f, 0.5f); y -= 24;

    glColor3f(0.7f, 0.7f, 0.75f);
    glBegin(GL_LINES); glVertex2f(5,y); glVertex2f(CANVAS_X-5,y); glEnd();
    y -= 18;

    // ── OTHER ──
    drawText(10, y, "-- OTHER --", 0.3f, 0.3f, 0.3f); y -= 20;
    drawText(10, y, "[U] Undo last shape", 0.4f, 0.4f, 0.4f); y -= 16;
    drawText(10, y, "[X] Clear all", 0.4f, 0.4f, 0.4f); y -= 30;

    // Shape count
    snprintf(buf, sizeof(buf), "Shapes: %d", (int)shapes.size());
    drawText(10, y, buf, 0.2f, 0.2f, 0.6f);
}

// ─── Draw Canvas Grid ────────────────────────────────────────
void drawGrid() {
    glColor3f(0.91f, 0.91f, 0.95f);
    glLineWidth(0.5f);
    glBegin(GL_LINES);
    for (int x = CANVAS_X; x <= WINDOW_W; x += 40) {
        glVertex2f(x, 0); glVertex2f(x, WINDOW_H);
    }
    for (int y = 0; y <= WINDOW_H; y += 40) {
        glVertex2f(CANVAS_X, y); glVertex2f(WINDOW_W, y);
    }
    glEnd();
}

// ─── Draw Status Bar ─────────────────────────────────────────
void drawStatusBar() {
    glColor3f(0.15f, 0.15f, 0.18f);
    glBegin(GL_QUADS);
        glVertex2f(0,0); glVertex2f(WINDOW_W,0);
        glVertex2f(WINDOW_W,22); glVertex2f(0,22);
    glEnd();
    drawText(8, 6, statusMsg, 0.9f, 0.9f, 0.9f);
}

// ─── Display Callback ─────────────────────────────────────────
void display() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WINDOW_W, 0, WINDOW_H);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawGrid();
    drawPanel();
    drawStatusBar();

    // Draw all shapes
    for (auto& s : shapes) drawShape(s);

    // Draw preview dot if waiting for second click
    if (waitingForSecond) {
        glColor3f(0.9f, 0.2f, 0.2f);
        glPointSize(6.0f);
        glBegin(GL_POINTS);
        glVertex2f(firstX, firstY);
        glEnd();
    }

    glutSwapBuffers();
}

// ─── Reshape Callback ─────────────────────────────────────────
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
}

// ─── Mouse Callback ──────────────────────────────────────────
void mouse(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;
    if (!inCanvas(x, y)) return;

    float gx = winToGLx(x);
    float gy = winToGLy(y);
    char buf[128];

    if (currentMode == DRAW_LINE) {
        if (!waitingForSecond) {
            firstX = gx; firstY = gy;
            waitingForSecond = true;
            snprintf(buf, sizeof(buf), "Line: start=(%.0f,%.0f). Click end point.", gx, gy);
            setStatus(buf);
        } else {
            Shape s;
            s.type = LINE;
            s.x1 = firstX; s.y1 = firstY;
            s.x2 = gx;     s.y2 = gy;
            s.color = drawColor;
            shapes.push_back(s);
            snprintf(buf, sizeof(buf), "Line drawn: (%.0f,%.0f) -> (%.0f,%.0f). Click for new line.", firstX, firstY, gx, gy);
            setStatus(buf);
            waitingForSecond = false;
        }
    } else { // DRAW_CIRCLE
        if (!waitingForSecond) {
            firstX = gx; firstY = gy;
            waitingForSecond = true;
            snprintf(buf, sizeof(buf), "Circle: center=(%.0f,%.0f). Click radius edge.", gx, gy);
            setStatus(buf);
        } else {
            float rad = sqrtf((gx-firstX)*(gx-firstX) + (gy-firstY)*(gy-firstY));
            Shape s;
            s.type = CIRCLE;
            s.cx = firstX; s.cy = firstY; s.r = rad;
            s.color = drawColor;
            shapes.push_back(s);
            snprintf(buf, sizeof(buf), "Circle drawn: center=(%.0f,%.0f) r=%.0f. Click for new circle.", firstX, firstY, rad);
            setStatus(buf);
            waitingForSecond = false;
        }
    }
    glutPostRedisplay();
}

// ─── Keyboard Callback ────────────────────────────────────────
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        // Mode switching
        case 'l': case 'L':
            currentMode = DRAW_LINE;
            waitingForSecond = false;
            setStatus("Mode: Draw Line (DDA). Click start point on canvas.");
            break;
        case 'c': case 'C':
            currentMode = DRAW_CIRCLE;
            waitingForSecond = false;
            setStatus("Mode: Draw Circle (Midpoint). Click center on canvas.");
            break;

        // Transformations
        case 't': case 'T':
            if (shapes.empty()) { setStatus("No shapes to transform!"); break; }
            applyTranslation(); break;
        case 'r': case 'R':
            if (shapes.empty()) { setStatus("No shapes to transform!"); break; }
            applyRotation(); break;
        case 's': case 'S':
            if (shapes.empty()) { setStatus("No shapes to transform!"); break; }
            applyScaling(); break;

        // Adjust tx/ty
        case '+': tx += 10; break;
        case '-': tx -= 10; break;
        case '9': ty += 10; break;
        case '0': ty -= 10; break;

        // Adjust angle
        case '[': angle -= 5; if(angle<0) angle+=360; break;
        case ']': angle += 5; if(angle>360) angle-=360; break;

        // Adjust scale
        case '1': sx = (sx > 0.2f) ? sx - 0.1f : sx; break;
        case '2': sx += 0.1f; break;
        case '3': sy = (sy > 0.2f) ? sy - 0.1f : sy; break;
        case '4': sy += 0.1f; break;

        // Undo / Clear
        case 'u': case 'U':
            if (!shapes.empty()) { shapes.pop_back(); setStatus("Undo: last shape removed."); }
            else setStatus("Nothing to undo.");
            break;
        case 'x': case 'X':
            shapes.clear();
            waitingForSecond = false;
            setStatus("Canvas cleared.");
            break;

        case 27: // ESC
            exit(0);
    }
    glutPostRedisplay();
}

// ─── Main ─────────────────────────────────────────────────────
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_W, WINDOW_H);
    glutInitWindowPosition(100, 80);
    glutCreateWindow("2D Graphics Drawing & Transformation Simulator");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);

    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);

    setStatus("Ready! Press L=Line, C=Circle. Click canvas to draw.");
    glutMainLoop();
    return 0;
}
