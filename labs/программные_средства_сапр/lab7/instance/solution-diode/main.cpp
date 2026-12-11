#include "3d_engine.hpp"

#include <GL/glu.h>
#include <cstdlib>
#include <filesystem>
#include <iostream>

namespace {

mesh::Grid grid;
ui::Axiom axiom;

auto display() -> void {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    grid.draw();
    axiom.setRotation(grid.getCameraRotation());
    axiom.draw();
    glutSwapBuffers();
}

auto reshapeHandler(int width, int height) -> void {
    const int safeWidth = width > 0 ? width : 1;
    const int safeHeight = height > 0 ? height : 1;

    glViewport(0, 0, safeWidth, safeHeight);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, static_cast<double>(safeWidth) / safeHeight, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

auto keyboardHandler(unsigned char key, int x, int y) -> void {
    grid.handleKeyboard(key, x, y);
}

auto mouseHandler(int button, int state, int x, int y) -> void {
    if ((button == 3 || button == 4) && state == GLUT_DOWN) {
        grid.handleWheel(0, button == 3 ? 1 : -1, x, y);
        return;
    }
    grid.handleMouse(button, state, x, y);
}

auto motionHandler(int x, int y) -> void {
    grid.handleMotion(x, y);
}

}

auto main(int argc, char** argv) -> int {
    const auto meshPath = grid.getResourcePath() / "simple" / "diode.grd";

    if (grid.parse(meshPath.string())) {
        std::cout << "Successfully parsed mesh data from file." << std::endl;
    } else {
        std::cerr << "Failed to parse mesh data from file: " << meshPath.string() << std::endl;
        return EXIT_FAILURE;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 700);
    glutCreateWindow("TCAD");

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.78f, 0.78f, 0.78f, 1.0f);

    glutDisplayFunc(display);
    glutReshapeFunc(reshapeHandler);
    glutKeyboardFunc(keyboardHandler);
    glutMouseFunc(mouseHandler);
    glutMotionFunc(motionHandler);
    glutMainLoop();
    return EXIT_SUCCESS;
}
