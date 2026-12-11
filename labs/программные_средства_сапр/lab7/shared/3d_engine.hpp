#ifndef _3D_ENGINE_HPP
#define _3D_ENGINE_HPP

#include "shared_engine.hpp"
#include <vector>
#include <filesystem>

namespace mesh {

struct Vertex {
    float x;
    float y;
    float z;

    constexpr Vertex operator-() const {
        return Vertex {
            .x = -this->x,
            .y = -this->y,
            .z = -this->z
        };
    } constexpr Vertex operator+(const Vertex& other) const {
        return Vertex {
            .x = this->x + other.x,
            .y = this->y + other.y,
            .z = this->z + other.z
        };
    } constexpr Vertex operator-(const Vertex& other) const {
        return *this + (-other);
    } constexpr Vertex operator+(float scalar) const {
        return Vertex {
            .x = this->x + scalar,
            .y = this->y + scalar,
            .z = this->z + scalar
        };
    } constexpr Vertex operator-(float scalar) const {
        return *this + (-scalar);
    } constexpr Vertex operator*(float scalar) const {
        return Vertex {
            .x = this->x * scalar,
            .y = this->y * scalar,
            .z = this->z * scalar
        };
    } constexpr Vertex operator/(float scalar) const {
        return Vertex {
            .x = this->x / scalar,
            .y = this->y / scalar,
            .z = this->z / scalar
        };
    }
};
using Position = Vertex;

struct EulerAngle {
    float pitch;
    float yaw;
    float roll;

    constexpr EulerAngle operator-() const {
        return EulerAngle {
            .pitch = -this->pitch,
            .yaw = -this->yaw,
            .roll = -this->roll
        };
    } constexpr EulerAngle operator+(const EulerAngle& other) const {
        return EulerAngle {
            .pitch = this->pitch + other.pitch,
            .yaw = this->yaw + other.yaw,
            .roll = this->roll + other.roll
        };
    } constexpr EulerAngle operator-(const EulerAngle& other) const {
        return *this + (-other);
    } constexpr EulerAngle operator+(float scalar) const {
        return EulerAngle {
            .pitch = this->pitch + scalar,
            .yaw = this->yaw + scalar,
            .roll = this->roll + scalar
        };
    } constexpr EulerAngle operator-(float scalar) const {
        return *this + (-scalar);
    } constexpr EulerAngle operator*(float scalar) const {
        return EulerAngle {
            .pitch = this->pitch * scalar,
            .yaw = this->yaw * scalar,
            .roll = this->roll * scalar
        };
    } constexpr EulerAngle operator/(float scalar) const {
        return EulerAngle {
            .pitch = this->pitch / scalar,
            .yaw = this->yaw / scalar,
            .roll = this->roll / scalar
        };
    }
};

struct Size {
    float width;
    float height;
    float depth;
};

struct Edge {
    int v1;
    int v2;
};

struct Face {
    int e1;
    int e2;
    int e3;
};

class Grid {
    struct MeshDataPack {
        std::vector<Vertex> vertices;
        std::vector<Edge> edges;
        std::vector<Face> faces;
        std::vector<char> locations;
    } meshData;

    Position meshCenter = Position { 
        .x = 0.0f, 
        .y = 0.0f, 
        .z = 0.0f 
    };
    Position meshMinimum = Position { 
        .x = 0.0f, 
        .y = 0.0f, 
        .z = 0.0f 
    };
    Position meshMaximum = Position { 
        .x = 0.0f, 
        .y = 0.0f, 
        .z = 0.0f 
    };

    Position cameraPosition = Position { 
        .x = 0.0f, 
        .y = 0.0f, 
        .z = -3.0f 
    };
    EulerAngle cameraRotation = EulerAngle { 
        .pitch = 20.0f, 
        .yaw = 30.0f, 
        .roll = 0.0f 
    };
    bool drawSurface = true;
    bool drawMeshGrid = true;
    bool drawGuides = true;
    bool isRotating = false;
    bool isPanning = false;
    float lastMouseX = 0.0f;
    float lastMouseY = 0.0f;

    std::filesystem::path resourcePath = std::filesystem::path(__FILE__).parent_path().parent_path() / L"res";
public:
    auto parse(const std::string& filename) -> bool;
    auto draw() const -> void;
    
    auto handleMouse(int buttonCode, int state, float mx, float my) -> void;
    auto handleMotion(float mx, float my) -> void;
    auto handleWheel(int wheel, int direction, float mx, float my) -> void;
    auto handleKeyboard(unsigned char key, int x, int y) -> void;

    auto getCameraPosition() const -> Position {
        return this->cameraPosition;
    } auto getCameraRotation() const -> EulerAngle {
        return this->cameraRotation;
    } auto getResourcePath() const -> std::filesystem::path {
        return this->resourcePath;
    } 

    auto setCameraPosition(const Position& pos) -> void {
        this->cameraPosition = pos;
    } auto setCameraRotation(const EulerAngle& rot) -> void {
        this->cameraRotation = rot;
    } auto setResourcePath(const std::filesystem::path& path) -> void {
        this->resourcePath = path;
    }
};

}

namespace ui {

    class Axiom {
        mesh::EulerAngle rotation = mesh::EulerAngle { 
            .pitch = 0.0f, 
            .yaw = 0.0f, 
            .roll = 0.0f 
        };
    public:
        // Draw the axiom
        auto draw() const -> void;
        auto setRotation(const mesh::EulerAngle& rotation) -> void {
            this->rotation = rotation;
        }
    };

}

#endif // 3D_ENGINE_HPP
