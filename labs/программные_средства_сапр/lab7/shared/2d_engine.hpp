#ifndef _2D_ENGINE_HPP
#define _2D_ENGINE_HPP

#include "shared_engine.hpp"
#include <stdexcept>

namespace ui {

struct Point {
    uint16_t x;
    uint16_t y;

    constexpr Point operator-() const {
        return Point {
            .x = -this->x,
            .y = -this->y
        };
    } constexpr Point operator+(const Point& other) const {
        return Point {
            .x = this->x + other.x,
            .y = this->y + other.y
        };
    } constexpr Point operator-(const Point& other) const {
        return *this + (-other);
    } constexpr Point operator+(uint16_t scalar) const {
        return Point {
            .x = this->x + scalar,
            .y = this->y + scalar
        };
    } constexpr Point operator-(uint16_t scalar) const {
        return *this + (-scalar);
    } 
};
using Position = Point;
using Vertex = Point;

struct Vertexf {
    float x;
    float y;

    constexpr Vertexf operator-() const {
        return Vertexf {
            .x = -this->x,
            .y = -this->y
        };
    } constexpr Vertexf operator+(const Vertexf& other) const {
        return Vertexf {
            .x = this->x + other.x,
            .y = this->y + other.y
        };
    } constexpr Vertexf operator-(const Vertexf& other) const {
        return *this + (-other);
    } constexpr Vertexf operator+(float scalar) const {
        return Vertexf {
            .x = this->x + scalar,
            .y = this->y + scalar
        };
    } constexpr Vertexf operator-(float scalar) const {
        return *this + (-scalar);
    } constexpr Vertexf operator*(float scalar) const {
        return Vertexf {
            .x = this->x * scalar,
            .y = this->y * scalar
        };
    } constexpr Vertexf operator/(float scalar) const {
        return Vertexf {
            .x = this->x / scalar,
            .y = this->y / scalar
        };
    } Vertexf operator*(const Vertexf& vf) const {
        return Vertexf {
            .x = this->x * vf.x,
            .y = this->y * vf.y
        };
    } Vertexf operator/(const Vertexf& vf) const {
        return Vertexf {
            .x = this->x / vf.x,
            .y = this->y / vf.y
        };
    }
};

struct Size {
    uint16_t width;
    uint16_t height;

    constexpr Size operator-() const {
        return Size {
            .width = -this->width,
            .height = -this->height
        };
    } constexpr Size operator+(const Size& other) const {
        return Size {
            .width = this->width + other.width,
            .height = this->height + other.height
        };
    } constexpr Size operator-(const Size& other) const {
        return *this + (-other);
    } constexpr Size operator+(uint16_t scalar) const {
        return Size {
            .width = this->width + scalar,
            .height = this->height + scalar
        };
    } constexpr Size operator-(uint16_t scalar) const {
        return *this + (-scalar);
    } constexpr Vertexf operator*(float scalar) const {
        return Vertexf {
            .x = this->width * scalar,
            .y = this->height * scalar
        };
    } constexpr Vertexf operator/(float scalar) const {
        return Vertexf {
            .x = this->width / scalar,
            .y = this->height / scalar
        };
    }
};
using WindowSize = Size;

// Vertex operations ————————————————————————————————

inline auto operator+(const Vertex& v, const Vertexf& vf) -> Vertexf {
    return Vertexf {
        .x = v.x + vf.x,
        .y = v.y + vf.y
    };
} inline auto operator-(const Vertex& v, const Vertexf& vf) -> Vertexf {
    return Vertexf {
        .x = v.x - vf.x,
        .y = v.y - vf.y
    };
} inline auto operator+(const Vertexf& vf, const Vertex& v) -> Vertexf {
    return Vertexf {
        .x = vf.x + v.x,
        .y = vf.y + v.y
    };
} inline auto operator-(const Vertexf& vf, const Vertex& v) -> Vertexf {
    return Vertexf {
        .x = vf.x - v.x,
        .y = vf.y - v.y
    };
} inline auto operator+(const Vertex& v, const Size& sz) -> Vertex {
    return Vertex {
        .x = v.x + sz.width,
        .y = v.y + sz.height
    };
} inline auto operator-(const Vertex& v, const Size& sz) -> Vertex {
    return Vertex {
        .x = v.x - sz.width,
        .y = v.y - sz.height
    };
} inline auto operator+(const Size& sz, const Vertex& v) -> Vertex {
    return Vertex {
        .x = sz.width + v.x,
        .y = sz.height + v.y
    };
} inline auto operator-(const Size& sz, const Vertex& v) -> Vertex {
    return Vertex {
        .x = sz.width - v.x,
        .y = sz.height - v.y
    };
} inline auto operator+(const Vertexf& vf, const Size& sz) -> Vertexf {
    return Vertexf {
        .x = vf.x + sz.width,
        .y = vf.y + sz.height
    };
} inline auto operator-(const Vertexf& vf, const Size& sz) -> Vertexf {
    return Vertexf {
        .x = vf.x - sz.width,
        .y = vf.y - sz.height
    };
} inline auto operator+(const Size& sz, const Vertexf& vf) -> Vertexf {
    return Vertexf {
        .x = sz.width + vf.x,
        .y = sz.height + vf.y
    };
} inline auto operator-(const Size& sz, const Vertexf& vf) -> Vertexf {
    return Vertexf {
        .x = sz.width - vf.x,
        .y = sz.height - vf.y
    };
}

inline auto operator*(const Vertex& v, float scalar) -> Vertexf {
    return Vertexf {
        .x = v.x * scalar,
        .y = v.y * scalar
    };
} inline auto operator/(const Vertex& v, float scalar) -> Vertexf {
    return Vertexf {
        .x = v.x / scalar,
        .y = v.y / scalar
    };
} 

inline auto operator*(const Vertex& v, const Size& sz) -> Vertexf {
    return Vertexf {
        .x = v.x * sz.width,
        .y = v.y * sz.height
    };
} inline auto operator/(const Vertex& v, const Size& sz) -> Vertexf {
    return Vertexf {
        .x = v.x / sz.width,
        .y = v.y / sz.height
    };
} inline auto operator*(const Vertexf& v, const Size& sz) -> Vertexf {
    return Vertexf {
        .x = v.x * sz.width,
        .y = v.y * sz.height
    };
} inline auto operator/(const Vertexf& v, const Size& sz) -> Vertexf {
    return Vertexf {
        .x = v.x / sz.width,
        .y = v.y / sz.height
    };
} inline auto operator*(const Vertex& v, const Vertexf& vf) -> Vertexf {
    return Vertexf {
        .x = v.x * vf.x,
        .y = v.y * vf.y
    };
} inline auto operator/(const Vertex& v, const Vertexf& vf) -> Vertexf {
    return Vertexf {
        .x = v.x / vf.x,
        .y = v.y / vf.y
    };
} inline auto operator*(const Vertexf& v, const Vertex& vf) -> Vertexf {
    return Vertexf {
        .x = v.x * vf.x,
        .y = v.y * vf.y
    };
} inline auto operator/(const Vertexf& v, const Vertex& vf) -> Vertexf {
    return Vertexf {
        .x = v.x / vf.x,
        .y = v.y / vf.y
    };
}

// ——————————————————————————————————————————————————

// wrapped OpenGL functions —————————————————————————

// Add a vertex to the current OpenGL primitive
// @param v vertex to add
inline auto wVertex2i(Vertex v) -> void {
    glVertex2i(v.x, v.y);
}

// Add a vertex to the current OpenGL primitive
// @param v vertex to add
inline auto wVertex2i(Vertexf v) -> void {
    glVertex2i(v.x, v.y);
}

// Add a vertex to the current OpenGL primitive
// @param v vertex to add
inline auto wVertex2f(Vertex v) -> void {
    glVertex2f(v.x, v.y);
}

// Add a vertex to the current OpenGL primitive
// @param v vertex to add
inline auto wVertex2f(Vertexf v) -> void {
    glVertex2f(v.x, v.y);
}

// Set the raster position for pixel operations
// @param v raster position to set
inline auto wRasterPos2i(Vertex v) -> void {
    glRasterPos2i(v.x, v.y);
}

// Set the raster position for pixel operations
// @param v raster position to set
inline auto wRasterPos2i(Vertexf v) -> void {
    glRasterPos2i(v.x, v.y);
}

// ——————————————————————————————————————————————————

class IShape {
    Position position;
    Size size;
    Color color;
public:
    constexpr IShape(Position pst, Size sz, Color clr)
        : position(pst), size(sz), color(clr) {}
    constexpr virtual ~IShape() = default;

    virtual void draw() const = 0;
    virtual void draw(const Color&) const = 0;

    constexpr const Position getPosition() const noexcept { return this->position; }
    constexpr const Size getSize() const noexcept { return this->size; }
    constexpr const Color& getColor() const noexcept { return this->color; }

    constexpr void setPosition(const Position& pst) noexcept { this->position = pst; }
    constexpr void setSize(const Size& sz) noexcept { this->size = sz; }
    constexpr void setColor(const Color& clr) noexcept { this->color = clr; }
};

template<uint32_t N> requires requires() {
    N >= 3;
} class NPolygon final : public IShape {
    std::array<Vertex, N> vertices;
    enum class Type : uint8_t {
        Fill          = 0x0,
        Outline       = 0x1,
        FilledOutline = 0x2
    } type;
public:
    static const Type Fill;
    static const Type Outline;
    static const Type FilledOutline;

    template<typename... Args>
        requires (sizeof...(Args) == N) &&
                 (requires(Args arg) {
                     { arg.x } -> std::convertible_to<uint16_t>;
                     { arg.y } -> std::convertible_to<uint16_t>;
                 } && ...)
    constexpr NPolygon(Position pst, Size sz, Args&&... args) noexcept
        : IShape(pst, sz),
          vertices{ Vertex { static_cast<uint16_t>(args.x), static_cast<uint16_t>(args.y) } ... } {}

    void draw() const override;
    void draw(const Color&) const override;
    void draw(const Color&, const NPolygon<N>::Type) const;

    constexpr const uint32_t getNumVertices() const noexcept { return N; }
    constexpr const std::span<const Vertex, N> getVertices() const noexcept { return vertices; }
};

// NPolygon static member definitions ———————————————

template<uint32_t N> requires requires() {
    N >= 3;
} const NPolygon<N>::Type NPolygon<N>::Fill = Type::Fill;
template<uint32_t N> requires requires() {
    N >= 3;
} const NPolygon<N>::Type NPolygon<N>::Outline = Type::Outline;
template<uint32_t N> requires requires() {
    N >= 3;
} const NPolygon<N>::Type NPolygon<N>::FilledOutline = Type::FilledOutline;

// NPolygon CTAD ————————————————————————————————————

template<typename... Args>
    requires (sizeof...(Args) >= 3) &&
             (requires(Args arg) {
                 { arg.x } -> std::convertible_to<uint16_t>;
                 { arg.y } -> std::convertible_to<uint16_t>;
             } && ...)
NPolygon(Position, Size, Args&&...) -> NPolygon<sizeof...(Args)>;

// ——————————————————————————————————————————————————

class Rectangle final : public IShape {
    enum class Type : uint8_t {
        Fill          = 0x0,
        Outline       = 0x1,
        FilledOutline = 0x2
    } type;
public:
    static const Type Fill;
    static const Type Outline;
    static const Type FilledOutline;

    constexpr Rectangle(Position pst, Size sz, 
                        Color clr = Color::Transparent, 
                        Type t = Rectangle::Fill) 
        : IShape(pst, sz, clr), type(t) {}

    void draw() const override;
    void draw(const Color&) const override;
    void draw(const Color&, const Rectangle::Type) const;
};

// Rectangle static member definitions ——————————————

inline const Rectangle::Type Rectangle::Fill = Type::Fill;
inline const Rectangle::Type Rectangle::Outline = Type::Outline;
inline const Rectangle::Type Rectangle::FilledOutline = Type::FilledOutline;

// ——————————————————————————————————————————————————

class Ellipse final : public IShape {
    enum class Type : uint8_t {
        Fill          = 0x0,
        Outline       = 0x1,
        FilledOutline = 0x2
    } type;
public:
    static const Type Fill;
    static const Type Outline;
    static const Type FilledOutline;

    constexpr Ellipse(Position pst, Size sz, 
                      Color clr = Color::Transparent, 
                      Type t = Ellipse::Fill) 
        : IShape(pst, sz, clr), type(t) {};

    void draw() const override;
    void draw(const Color&) const override;
    void draw(const Color&, const Ellipse::Type) const;
};

// Ellipse static member definitions ————————————————

inline const Ellipse::Type Ellipse::Fill          = Type::Fill;
inline const Ellipse::Type Ellipse::Outline       = Type::Outline;
inline const Ellipse::Type Ellipse::FilledOutline = Type::FilledOutline;

// ——————————————————————————————————————————————————

class Text final : public IShape {
    std::string text;
    void* font;
    enum class Type : uint8_t {
        Normal    = 0x0
    } type;
public:
    static const Type Normal;

    constexpr Text(Position pst, Size sz, std::string txt, 
                   Color clr = Color::Transparent, 
                   Type t = Text::Normal, 
                   void* fnt = GLUT_BITMAP_HELVETICA_12) 
        : IShape(pst, sz, clr), text(txt), font(fnt), type(t) {}

    void draw() const override;
    void draw(const Color&) const override;
    void draw(const Color&, const Text::Type) const;

    constexpr const std::string& getText() const noexcept { return this->text; }
    constexpr void setText(const std::string& txt) noexcept { this->text = txt; }
    constexpr void setFont(void* fnt) noexcept { this->font = fnt; }
};

// Text static member definitions ———————————————————

inline const Text::Type Text::Normal = Type::Normal;

// ——————————————————————————————————————————————————

class IWidget {
    IShape* shapeFill;
    IShape* shapeOutline;
    const Theme* theme;
    mutable bool isUpdated = false;
public:
    constexpr IWidget(IShape* shp, IShape* otl = nullptr, const Theme* thm = &Theme::MonokaiLight) 
        : shapeFill(shp), shapeOutline(otl), theme(thm) {}
    constexpr virtual ~IWidget() {
        delete this->shapeFill;
        delete this->shapeOutline;
    }

    virtual void draw() const = 0;

    struct ShapePack {
        IShape* fill;
        IShape* outline;
    }; constexpr ShapePack getShapePack() noexcept { 
        return ShapePack { 
            .fill = this->shapeFill, 
            .outline = this->shapeOutline 
        }; 
    } constexpr const ShapePack getShapePack() const noexcept { 
        return ShapePack { 
            .fill = this->shapeFill, 
            .outline = this->shapeOutline 
        }; 
    } constexpr const Theme* getTheme() const noexcept { return this->theme; }
    constexpr bool getIsUpdated() const noexcept { return this->isUpdated; }

    constexpr void setShape(IShape* shp, IShape* otl = nullptr) noexcept { 
        this->shapeFill = shp; 
        this->shapeOutline = otl; 
        this->isUpdated = true;
    } constexpr void setTheme(const Theme* thm) noexcept {
        this->theme = thm;
        this->isUpdated = true;
    }
    constexpr void setIsUpdated(bool updated) const noexcept { this->isUpdated = updated; }
};

class Button final : public IWidget {
    bool isHovered = false;
    bool isPressed = false;
    bool isDisabled = false;
    bool isClicked = false;
    enum class Type : uint8_t {
        Clickable = 0x0,
        Pressable = 0x1
    } type;
    Text* txt;
    std::function<void()> onClick;
    // Color pick by state 
    struct ButtonColorPack {
        Color fl;
        Color bd;
        Color txt;
    }; auto pickColor() const -> ButtonColorPack;
public:
    static const Type Clickable;
    static const Type Pressable;

    Button(IShape* shp, std::string txt, 
           const Theme* thm = &Theme::MonokaiLight, 
           std::function<void()> onClick = []() -> void {},
           Type tp = Button::Clickable);
   ~Button() {
        delete this->txt;
    }

    void draw() const override;

    auto handleMouse(int32_t button, int32_t state, float mx, float my) -> void;
    auto handleMotion(float mx, float my) -> void;
};

// Button static member definitions —————————————————

inline const Button::Type Button::Clickable = Button::Type::Clickable;
inline const Button::Type Button::Pressable = Button::Type::Pressable;

// ——————————————————————————————————————————————————

class Checkbox final : public IWidget {
    bool isHovered = false;
    bool isChecked = false;
    bool isDisabled = false;
    bool isClicked = false;
    Text* txt;
    std::function<void(bool)> onToggle;
    // Color pick by state 
    struct CheckboxColorPack {
        Color fl;
        Color bd;
        Color txt;
    }; auto pickColor() const -> CheckboxColorPack;
public:
    Checkbox(IShape* shp, std::string txt, 
             const Theme* thm = &Theme::MonokaiLight, 
             std::function<void(bool)> onToggle = [](bool) -> void {});
    constexpr ~Checkbox() {
        delete this->txt;
    }

    void draw() const override;

    auto handleMouse(int32_t button, int32_t state, float mx, float my) -> void;
    auto handleMotion(float mx, float my) -> void;
};

class Slider final : public IWidget {
    bool isHovered = false;
    bool isDragging = false;
    bool isDisabled = false;
    bool isClicked = false;
    float value = 0.0f;
    Text* txt;
    std::function<void(float)> onSlide;
    // Color pick by state
    struct SliderColorPack {
        Color fl;
        Color bd;
        Color txt;
    }; auto pickColor() const -> SliderColorPack;
public:
    Slider(Rectangle* shp, std::string txt, 
           const Theme* thm = &Theme::MonokaiLight, 
           std::function<void(float)> onSlide = [](float) -> void {});
   ~Slider() {
        delete this->txt;
    }

    void draw() const override;

    auto handleMouse(int32_t button, int32_t state, float mx, float my) -> void;
    auto handleMotion(float mx, float my) -> void;
};

// For further implementation
/* class Scrollbar final : public IWidget {
public:
    Scrollbar(IShape* shp, const Theme* thm = &Theme::MonokaiLight);
    ~Scrollbar();

    void draw() const override;
}; */

// NPolygon ——————————————————————————————————————————————————
// NPolygon draw calls ———————————————————————————————————————

template<uint32_t N> requires requires() {
    N >= 3;
} inline void NPolygon<N>::draw() const {
    this->draw(this->getColor(), this->type);
}

template<uint32_t N> requires requires() {
    N >= 3;
} inline void NPolygon<N>::draw(const Color& color) const {
    this->draw(color, this->type);
}

template<uint32_t N> requires requires() {
    N >= 3;
} inline void NPolygon<N>::draw(const Color& color, const NPolygon<N>::Type type) const {
    wColor4f(color);

    auto drawFilled = [this](const Color& color) {
        glBegin(GL_POLYGON);
        for (uint32_t i = 0; i < this->vertices.size(); i++) {
            // Draw each vertex
            wVertex2i(this->vertices[i]);
        }
        glEnd();
    };
    auto drawOutline = [this](const Color& color) {
        glBegin(GL_LINE_LOOP);
        for (uint32_t i = 0; i < this->vertices.size(); i++) {
            // Draw each vertex
            wVertex2i(this->vertices[i]);
        }
        glEnd();
    };
    switch (this->type) {
    case Type::Fill:
        drawFilled(color);
        return;
    case Type::Outline:
        drawOutline(color);
        return;
    case Type::FilledOutline:
        drawFilled(color);
        drawOutline(color);
        return;
    }
}

// ———————————————————————————————————————————————————————————

}

#endif // 2D_ENGINE_HPP
