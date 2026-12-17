#include "3d_engine.hpp"
#include "lab1/Matrix2.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <windows.h>
#include <glut.h>

namespace mesh {
namespace {

struct Camera {
    float pitch = 55.0f;
    float yaw = -20.0f;
    float zoom = 1.0f;
};

const Matrix2* field = nullptr;
int length = 0;
Camera camera;
bool isRotating = false;
int lastMouseX, lastMouseY;

void square(float x, float z, float side) {
    const float r = side * 0.5f;

    glVertex3f(x - r, 0, z - r);
    glVertex3f(x - r, 0, z + r);
    glVertex3f(x + r, 0, z + r);
    glVertex3f(x + r, 0, z - r);
}

void drawGrid() {
    const Pos2 size = field->get_size();

    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);
    glBegin(GL_QUADS);
    glColor3f(0.47f, 0.61f, 0.72f);
    for (int y = 0; y < size.y; ++y) {
        for (int x = 0; x < size.x; ++x) {
            if (field->get(Pos2 {x, y}).symbol == '%') square(x + 0.5f, y + 0.5f, 1.0f);
        }
    }
    glEnd();
    glDisable(GL_POLYGON_OFFSET_FILL);

    glColor3f(0.25f, 0.39f, 0.50f);
    glBegin(GL_LINES);
    for (int x = 0; x <= size.x; ++x) {
        glVertex3f(x, 0, 0);
        glVertex3f(x, 0, size.y);
    }
    for (int y = 0; y <= size.y; ++y) {
        glVertex3f(0, 0, y);
        glVertex3f(size.x, 0, y);
    }
    glEnd();
}

void drawPath() {
    const Pos2 size = field->get_size();

    for (int y = 0; y < size.y; ++y) {
        for (int x = 0; x < size.x; ++x) {
            const auto& cell = field->get({x, y});
            float side = 0.94f;
            float height = side / 2;

            if (cell.condition & POINT_A_BIT) {
                glColor3f(1.0f, 0.16f, 0.14f);
            } else if (cell.condition & POINT_B_BIT) {
                glColor3f(0.10f, 0.40f, 1.0f);
            } else if (cell.condition & MARK_AS_PATH_BIT) {
                const float progress = static_cast<float>(cell.info) / length;
                side = 0.72f;
                const float lift = 0.05f + 1.25f * progress;
                height = side / 2 + lift;

                glColor3f(0.85f, 0.56f, 0.18f);
                glBegin(GL_LINES);
                glVertex3f(x + 0.5f, 0, y + 0.5f);
                glVertex3f(x + 0.5f, lift, y + 0.5f);
                glEnd();
                glColor3f(1.0f, 0.79f - 0.22f * progress, 0.12f);
            } else {
                continue;
            }

            glPushMatrix();
            glTranslatef(x + 0.5f, height, y + 0.5f);
            glEnable(GL_LIGHTING);
            glutSolidCube(side);
            glDisable(GL_LIGHTING);
            glPopMatrix();
        }
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    const Pos2 size = field->get_size();

    glScalef(camera.zoom, camera.zoom, camera.zoom);
    glRotatef(camera.pitch, 1, 0, 0);
    glRotatef(camera.yaw, 0, 1, 0);
    glTranslatef(-size.x * 0.5f, 0, -size.y * 0.5f);
    drawGrid();
    drawPath();
    glutSwapBuffers();
}

void reshapeHandler(int width, int height) {
    const int safeWidth = std::max(width, 1);
    const int safeHeight = std::max(height, 1);
    const Pos2 size = field->get_size();
    const double scale = 0.54 * std::hypot(size.x, size.y) / std::min(safeWidth, safeHeight);
    const double w = safeWidth * scale;
    const double h = safeHeight * scale;

    glViewport(0, 0, safeWidth, safeHeight);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-w, w, -h, h, -100, 100);
    glMatrixMode(GL_MODELVIEW);
}

void zoom(float factor) {
    camera.zoom = std::clamp(camera.zoom * factor, 0.5f, 4.0f);
    glutPostRedisplay();
}

void mouseHandler(int button, int state, int x, int y) {
    if ((button == 3 || button == 4) && state == GLUT_DOWN) {
        zoom(button == 3 ? 1.1f : 1 / 1.1f);
        return;
    }
    if (button != GLUT_LEFT_BUTTON && button != GLUT_MIDDLE_BUTTON) return;

    isRotating = state == GLUT_DOWN;
    lastMouseX = x;
    lastMouseY = y;
}

void motionHandler(int x, int y) {
    if (!isRotating) return;

    camera.yaw += (x - lastMouseX) * 0.5f;
    camera.pitch = std::clamp(camera.pitch + (y - lastMouseY) * 0.5f, 0.0f, 90.0f);
    lastMouseX = x;
    lastMouseY = y;
    glutPostRedisplay();
}

void keyboardHandler(unsigned char key, int, int) {
    switch (key) {
    case 27: std::exit(EXIT_SUCCESS);
    case '+': case '=': zoom(1.1f); return;
    case '-': case '_': zoom(1 / 1.1f); return;
    case 't': case 'T': camera = {90, 0, 1.4f}; break;
    case 'r': case 'R': camera = {}; break;
    default: return;
    }
    glutPostRedisplay();
}

} // namespace

void showField(const Matrix2& matrix, int pathLength) {
    field = &matrix;
    length = pathLength;

    int argc = 1;
    char program[] = "solution-wave";
    char* argv[] = {program, nullptr};

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(960, 800);
    glutCreateWindow("Lab 8 | Wave algorithm");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
    glClearColor(0.045f, 0.085f, 0.14f, 1);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_LIGHT0);

    const GLfloat ambient[] = {0.45f, 0.45f, 0.48f, 1};
    const GLfloat light[] = {-0.45f, 0.85f, 0.35f, 0};

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_POSITION, light);

    glutDisplayFunc(display);
    glutReshapeFunc(reshapeHandler);
    glutKeyboardFunc(keyboardHandler);
    glutMouseFunc(mouseHandler);
    glutMotionFunc(motionHandler);
    glutMainLoop();
}

} // namespace mesh
