#include "2d_engine.hpp"

#include <cstdio>
#include <cstdlib>
#include <memory>

namespace {

constexpr int InitialWidth = 900;
constexpr int InitialHeight = 560;

int windowWidth = InitialWidth;
int windowHeight = InitialHeight;
int buttonClicks = 0;
bool checkboxChecked = false;
float sliderValue = 0.0f;

ui::Rectangle* rectangle;
ui::Ellipse* ellipse;
ui::Text* title;
ui::Text* status;
ui::Button* button;
ui::Checkbox* checkbox;
ui::Slider* slider;

auto updateStatus() -> void {
    char text[128];
    std::snprintf(text, sizeof(text), "Button clicks: %d | Checkbox: %s | Slider: %3.0f%%",
                  buttonClicks, checkboxChecked ? "checked" : "unchecked", sliderValue * 100.0f);
    status->setText(text);
}

auto initializeScene() -> void {
    rectangle = new ui::Rectangle(
        ui::Position { 
            .x = 35, 
            .y = 385
        }, ui::Size {
            .width = 145, 
            .height = 75
        }, Color { 
            .r = 0.25f, 
            .g = 0.65f, 
            .b = 0.95f, 
            .a = 1.0f
        } );

    ellipse = new ui::Ellipse(
        ui::Position { 
            .x = 220, 
            .y = 385
        }, ui::Size {
            .width = 110, 
            .height = 75
        }, Color { 
            .r = 0.95f, 
            .g = 0.55f, 
            .b = 0.25f, 
            .a = 1.0f
        });

    title = new ui::Text(
        ui::Position { 
            .x = 35, 
            .y = 495
        }, ui::Size {
            .width = 800, 
            .height = 36
        },"2D Engine UI test", 
        Color::Black);
    status = new ui::Text(
        ui::Position { 
            .x = 35, 
            .y = 35
        }, ui::Size {
            .width = 800, 
            .height = 28
        }, "", Color::Black);

    button = new ui::Button(
        new ui::Rectangle(ui::Position { 
            .x = 35, 
            .y = 270
        }, ui::Size {
            .width = 190, 
            .height = 55
        }, Color::White),
        "Click me", &Theme::MonokaiLight,
        [] {
            ++buttonClicks;
            updateStatus();
        });

    checkbox = new ui::Checkbox(
        new ui::Rectangle(ui::Position { 
            .x = 275, 
            .y = 280
        }, ui::Size {
            .width = 28, 
            .height = 28
        }, Color::White),
        "Toggle this checkbox", &Theme::MonokaiLight,
        [](bool checked) {
            checkboxChecked = checked;
            updateStatus();
        });

    slider = new ui::Slider(
        new ui::Rectangle(ui::Position { 
            .x = 35, 
            .y = 175
        }, ui::Size {
            .width = 200, 
            .height = 36
        }, Color::White),
        "Drag to change value", &Theme::MonokaiLight,
        [](float value) {
            sliderValue = value;
            updateStatus();
        });

    updateStatus();
}

auto cleanupScene() -> void {
    delete rectangle;
    delete ellipse;
    delete title;
    delete status;
    delete button;
    delete checkbox;
    delete slider;
}

auto display() -> void {
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    rectangle->draw();
    ellipse->draw();
    title->draw();
    status->draw();
    button->draw();
    checkbox->draw();
    slider->draw();

    glutSwapBuffers();
}

auto reshapeHandler(int width, int height) -> void {
    windowWidth = width > 0 ? width : 1;
    windowHeight = height > 0 ? height : 1;
    glViewport(0, 0, windowWidth, windowHeight);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, windowWidth, 0.0, windowHeight, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
}

auto mouse(int buttonCode, int state, int x, int y) -> void {
    const float mouseX = static_cast<float>(x);
    const float mouseY = static_cast<float>(windowHeight - y);

    button->handleMouse(buttonCode, state, mouseX, mouseY);
    checkbox->handleMouse(buttonCode, state, mouseX, mouseY);
    slider->handleMouse(buttonCode, state, mouseX, mouseY);
    glutPostRedisplay();
}

auto motion(int x, int y) -> void {
    const float mouseX = static_cast<float>(x);
    const float mouseY = static_cast<float>(windowHeight - y);

    button->handleMotion(mouseX, mouseY);
    checkbox->handleMotion(mouseX, mouseY);
    slider->handleMotion(mouseX, mouseY);
    glutPostRedisplay();
}

auto keyboardHandler(unsigned char key, int, int) -> void {
    if (key == 27) {
        std::exit(EXIT_SUCCESS);
    }
}

}

auto main(int argc, char** argv) -> int {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(InitialWidth, InitialHeight);
    glutCreateWindow("2D Engine UI test");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    initializeScene();

    glutDisplayFunc(display);
    glutReshapeFunc(reshapeHandler);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutPassiveMotionFunc(motion);
    glutKeyboardFunc(keyboardHandler);

    glutMainLoop();
    
    cleanupScene();
    return 0;
}
