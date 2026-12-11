#include "3d_engine.hpp"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>

namespace mesh {

namespace {

auto getEdgeIndex(int reference) -> size_t {
    return reference < 0
        ? static_cast<size_t>(-static_cast<long long>(reference) - 1)
        : static_cast<size_t>(reference);
}

}

auto Grid::parse(const std::string& filename) -> bool {
    std::ifstream file(filename);
    
    if (!file.is_open()) return false;

    std::string token1;
    token1.reserve(32);

    while (file >> token1) {
        if (token1 == "Vertices") {
            std::string token2;
            int vertexCount = 0;
            token2.reserve(32);

            if (file >> token2 && token2 != ":") return false;

            file >> vertexCount;

            for (int i = 0; i < vertexCount; ++i) {
                float x, y, z;

                if (!(file >> x >> y >> z)) return false;

                this->meshData.vertices.push_back(Vertex { 
                    .x = x, 
                    .y = y, 
                    .z = z 
                });
            }    
        } else if (token1 == "Edges") {
            std::string token2;
            int edgeCount = 0;
            token2.reserve(32);

            if (file >> token2 && token2 != ":") return false;

            file >> edgeCount;

            for (int i = 0; i < edgeCount; ++i) {
                int v1, v2;

                if (!(file >> v1 >> v2)) return false;

                this->meshData.edges.push_back(Edge { 
                    .v1 = v1, 
                    .v2 = v2 
                });
            }
        } else if (token1 == "Faces") {
            std::string token2;
            int faceCount = 0;
            token2.reserve(32);

            if (file >> token2 && token2 != ":") return false;

            file >> faceCount;

            for (int i = 0; i < faceCount; ++i) {
                int e1, e2, e3;

                if (!(file >> e1 >> e2 >> e3)) return false;

                this->meshData.faces.push_back(Face { 
                    .e1 = e1, 
                    .e2 = e2, 
                    .e3 = e3 
                });
            }
        } else if (token1 == "Locations") {
            std::string token2;
            int locationCount = 0;
            token2.reserve(32);

            if (file >> token2 && token2 != ":") return false;

            file >> locationCount;

            for (int i = 0; i < locationCount; ++i) {
                char fInternal;

                if (!(file >> fInternal)) return false;
                
                this->meshData.locations.push_back(fInternal);
            }
        } else {
            std::cerr << "Unknown token: " << token1 << std::endl;
            return false;
        }
    }

    if (!this->meshData.vertices.empty()) {
        Vertex minimum = this->meshData.vertices.front();
        Vertex maximum = this->meshData.vertices.front();
        for (const Vertex& vertex : this->meshData.vertices) {
            minimum.x = std::min(minimum.x, vertex.x);
            minimum.y = std::min(minimum.y, vertex.y);
            minimum.z = std::min(minimum.z, vertex.z);
            maximum.x = std::max(maximum.x, vertex.x);
            maximum.y = std::max(maximum.y, vertex.y);
            maximum.z = std::max(maximum.z, vertex.z);
        }
        this->meshCenter = {
            (minimum.x + maximum.x) * 0.5f,
            (minimum.y + maximum.y) * 0.5f,
            (minimum.z + maximum.z) * 0.5f
        };
        this->meshMinimum = minimum;
        this->meshMaximum = maximum;
    }

    std::cout << "Parsed mesh: "
              << this->meshData.vertices.size() << " vertices, "
              << this->meshData.edges.size() << " edges, "
              << this->meshData.faces.size() << " faces, "
              << this->meshData.locations.size() << " locations" << std::endl;
    if (!this->meshData.vertices.empty()) {
        std::cout << "Bounds: min (" << this->meshMinimum.x << ", "
                  << this->meshMinimum.y << ", " << this->meshMinimum.z
                  << "), max (" << this->meshMaximum.x << ", "
                  << this->meshMaximum.y << ", " << this->meshMaximum.z
                  << "); center (" << this->meshCenter.x << ", "
                  << this->meshCenter.y << ", " << this->meshCenter.z
                  << ")" << std::endl;
    }
    return true;
}

auto Grid::draw() const -> void {
    if (this->meshData.vertices.empty()) return;

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(this->cameraPosition.x, this->cameraPosition.y, this->cameraPosition.z);
    glRotatef(this->cameraRotation.yaw, 0.0f, 1.0f, 0.0f);
    glRotatef(this->cameraRotation.pitch, 1.0f, 0.0f, 0.0f);
    glRotatef(this->cameraRotation.roll, 0.0f, 0.0f, 1.0f);
    glTranslatef(-this->meshCenter.x, -this->meshCenter.y, -this->meshCenter.z);

    const auto drawEdge = [this](size_t index) {
        const Edge& edge = this->meshData.edges[index];
        const Vertex& first = this->meshData.vertices[static_cast<size_t>(edge.v1)];
        const Vertex& second = this->meshData.vertices[static_cast<size_t>(edge.v2)];
        glVertex3f(first.x, first.y, first.z);
        glVertex3f(second.x, second.y, second.z);
    };

    const float extent = std::max({
        this->meshMaximum.x - this->meshMinimum.x,
        this->meshMaximum.y - this->meshMinimum.y,
        this->meshMaximum.z - this->meshMinimum.z,
        0.001f
    });

    if (this->drawGuides) {
        const float spacing = extent / 8.0f;
        const float halfGridSize = extent * 1.5f;
        const float groundY = this->meshMinimum.y - extent * 0.05f;
        const float centerX = this->meshCenter.x;
        const float centerZ = this->meshCenter.z;

        glColor3f(0.42f, 0.42f, 0.42f);
        glLineWidth(1.0f);
        glBegin(GL_LINES);
        for (int i = -12; i <= 12; ++i) {
            const float offset = static_cast<float>(i) * spacing;
            glVertex3f(centerX + offset, groundY, centerZ - halfGridSize);
            glVertex3f(centerX + offset, groundY, centerZ + halfGridSize);
            glVertex3f(centerX - halfGridSize, groundY, centerZ + offset);
            glVertex3f(centerX + halfGridSize, groundY, centerZ + offset);
        }
        glEnd();

        const Vertex corners[] = {
            { this->meshMinimum.x, this->meshMinimum.y, this->meshMinimum.z },
            { this->meshMaximum.x, this->meshMinimum.y, this->meshMinimum.z },
            { this->meshMaximum.x, this->meshMinimum.y, this->meshMaximum.z },
            { this->meshMinimum.x, this->meshMinimum.y, this->meshMaximum.z },
            { this->meshMinimum.x, this->meshMaximum.y, this->meshMinimum.z },
            { this->meshMaximum.x, this->meshMaximum.y, this->meshMinimum.z },
            { this->meshMaximum.x, this->meshMaximum.y, this->meshMaximum.z },
            { this->meshMinimum.x, this->meshMaximum.y, this->meshMaximum.z }
        };

        const float guideLength = extent * 0.2f;
        glColor3f(1.0f, 0.75f, 0.05f);
        glLineWidth(3.0f);
        glBegin(GL_LINES);
        for (const Vertex& corner : corners) {
            const float directionX = corner.x == this->meshMinimum.x ? 1.0f : -1.0f;
            const float directionY = corner.y == this->meshMinimum.y ? 1.0f : -1.0f;
            const float directionZ = corner.z == this->meshMinimum.z ? 1.0f : -1.0f;

            glVertex3f(corner.x, corner.y, corner.z);
            glVertex3f(corner.x + directionX * guideLength, corner.y, corner.z);
            glVertex3f(corner.x, corner.y, corner.z);
            glVertex3f(corner.x, corner.y + directionY * guideLength, corner.z);
            glVertex3f(corner.x, corner.y, corner.z);
            glVertex3f(corner.x, corner.y, corner.z + directionZ * guideLength);
        }
        glEnd();
        glLineWidth(1.0f);
    }

    std::vector<bool> exteriorEdges(this->meshData.edges.size(), false);
    std::vector<bool> interiorEdges(this->meshData.edges.size(), false);
    const size_t faceCount = std::min(
        this->meshData.faces.size(), this->meshData.locations.size());
    for (size_t i = 0; i < faceCount; ++i) {
        const Face& face = this->meshData.faces[i];
        const int references[] = { face.e1, face.e2, face.e3 };
        std::vector<bool>& edgeFlags =
            this->meshData.locations[i] == 'e' ? exteriorEdges : interiorEdges;
        for (const int reference : references) {
            const size_t index = getEdgeIndex(reference);
            if (index < edgeFlags.size()) edgeFlags[index] = true;
        }
    }

    if (this->drawSurface) {
        glColor3f(1.0f, 0.0f, 0.0f);
        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(1.0f, 1.0f);
        glBegin(GL_TRIANGLES);
        for (size_t i = 0; i < faceCount; ++i) {
            if (this->meshData.locations[i] != 'e') continue;

            const Face& face = this->meshData.faces[i];
            const int references[] = { face.e1, face.e2, face.e3 };
            for (const int reference : references) {
                const Edge& edge = this->meshData.edges[getEdgeIndex(reference)];
                const int vertexIndex = reference < 0 ? edge.v2 : edge.v1;
                const Vertex& vertex = this->meshData.vertices[static_cast<size_t>(vertexIndex)];
                glVertex3f(vertex.x, vertex.y, vertex.z);
            }
        }
        glEnd();
        glDisable(GL_POLYGON_OFFSET_FILL);
    }

    if (this->drawMeshGrid) {
        glColor3f(1.0f, 1.0f, 1.0f);
        glLineWidth(1.0f);
        glBegin(GL_LINES);
        for (size_t i = 0; i < this->meshData.edges.size(); ++i) {
            drawEdge(i);
        }
        glEnd();
    }

    if (!this->drawSurface) {
        glLineWidth(1.5f);
        glBegin(GL_LINES);
        glColor3f(1.0f, 1.0f, 1.0f);
        for (size_t i = 0; i < exteriorEdges.size(); ++i) {
            if (exteriorEdges[i]) drawEdge(i);
        }
        glColor3f(1.0f, 0.25f, 0.1f);
        for (size_t i = 0; i < interiorEdges.size(); ++i) {
            if (interiorEdges[i] && !exteriorEdges[i]) drawEdge(i);
        }
        glEnd();
    }

    glPopMatrix();
}

auto Grid::handleMouse(int buttonCode, int state, float mx, float my) -> void {
    if (buttonCode != GLUT_MIDDLE_BUTTON) return;

    if (state == GLUT_UP) {
        this->isRotating = false;
        this->isPanning = false;
        return;
    }
    if (state != GLUT_DOWN) return;

    const int modifiers = glutGetModifiers();
    this->isPanning = (modifiers & GLUT_ACTIVE_SHIFT) != 0;
    this->isRotating = !this->isPanning;
    this->lastMouseX = mx;
    this->lastMouseY = my;
}

auto Grid::handleMotion(float mx, float my) -> void {
    const float deltaX = mx - this->lastMouseX;
    const float deltaY = my - this->lastMouseY;

    if (this->isRotating) {
        this->cameraRotation.yaw += deltaX * 0.5f;
        this->cameraRotation.pitch = std::clamp(
            this->cameraRotation.pitch + deltaY * 0.5f, -89.0f, 89.0f);
    } else if (this->isPanning) {
        const float scale = std::max(-this->cameraPosition.z, 1.0f) * 0.002f;
        this->cameraPosition.x += deltaX * scale;
        this->cameraPosition.y -= deltaY * scale;
    } else {
        return;
    }

    this->lastMouseX = mx;
    this->lastMouseY = my;
    glutPostRedisplay();
}

auto Grid::handleWheel(int, int direction, float, float) -> void {
    this->cameraPosition.z = std::clamp(
        this->cameraPosition.z + direction * 0.25f, -30.0f, -1.2f);
    glutPostRedisplay();
}

auto Grid::handleKeyboard(unsigned char key, int, int) -> void {
    switch (key) {
    case 27:
        std::exit(EXIT_SUCCESS);
    case '+':
    case '=':
        this->cameraPosition.z = std::min(this->cameraPosition.z + 0.2f, -1.2f);
        break;
    case '-':
    case '_':
        this->cameraPosition.z = std::max(this->cameraPosition.z - 0.2f, -30.0f);
        break;
    case 'm':
    case 'M':
    case 'f':
    case 'F':
        this->drawSurface = !this->drawSurface;
        break;
    case '\r':
    case '\n':
        this->drawMeshGrid = !this->drawMeshGrid;
        break;
    case 'g':
    case 'G':
        this->drawGuides = !this->drawGuides;
        break;
    default:
        return;
    }
    glutPostRedisplay();
}

}

namespace ui {

auto Axiom::draw() const -> void {
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);

    const GLboolean depthTestEnabled = glIsEnabled(GL_DEPTH_TEST);
    glDisable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0.0, viewport[2], 0.0, viewport[3], -100.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glTranslatef(58.0f, 58.0f, 0.0f);
    glRotatef(this->rotation.yaw, 0.0f, 1.0f, 0.0f);
    glRotatef(this->rotation.pitch, 1.0f, 0.0f, 0.0f);
    glRotatef(this->rotation.roll, 0.0f, 0.0f, 1.0f);

    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(42.0f, 0.0f, 0.0f);
    glColor3f(0.0f, 0.8f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 42.0f, 0.0f);
    glColor3f(0.0f, 0.25f, 1.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 42.0f);
    glEnd();

    glLineWidth(1.0f);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    if (depthTestEnabled) glEnable(GL_DEPTH_TEST);
}

}
