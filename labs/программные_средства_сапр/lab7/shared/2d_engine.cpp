#include "2d_engine.hpp"

#include <algorithm>

namespace ui {

namespace {

auto bitmapFontHeight(void* font) -> int {
    if (font == GLUT_BITMAP_8_BY_13) return 13;
    if (font == GLUT_BITMAP_9_BY_15) return 15;
    if (font == GLUT_BITMAP_TIMES_ROMAN_10 || font == GLUT_BITMAP_HELVETICA_10) return 10;
    if (font == GLUT_BITMAP_TIMES_ROMAN_24) return 24;
    if (font == GLUT_BITMAP_HELVETICA_18) return 18;
    return 12;
}

}

// Rectangle ————————————————————————————————————————
// Rectangle draw calls —————————————————————————————

void Rectangle::draw() const {
    this->draw(this->getColor(), this->type);
}

void Rectangle::draw(const Color& color) const {
    this->draw(color, this->type);
}

void Rectangle::draw(const Color& color, const Rectangle::Type type) const {
    const Position pos = this->getPosition();
    const Size sz = this->getSize();

    wColor4f(color);

    auto drawFilled = [pos, sz](const Color& color) -> void {
        glBegin(GL_QUADS);
        wVertex2i(pos);
        wVertex2i(pos + Vertex { 
            .x = sz.width, 
            .y = 0 
        }); wVertex2i(pos + sz); 
        wVertex2i(pos + Vertex { 
            .x = 0, 
            .y = sz.height 
        });
        glEnd();
    };
    auto drawOutline = [pos, sz](const Color& color) -> void {
        glBegin(GL_LINE_LOOP);
        wVertex2i(pos);
        wVertex2i(pos + Vertex { 
            .x = sz.width, 
            .y = 0 
        }); wVertex2i(pos + sz); 
        wVertex2i(pos + Vertex { 
            .x = 0, 
            .y = sz.height 
        });
        glEnd();
    };
    switch (type) {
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

// Ellipse ———————————————————————————————————————————
// Ellipse draw calls ————————————————————————————————

void Ellipse::draw() const {
    this->draw(this->getColor(), this->type);
}

void Ellipse::draw(const Color& color) const {
    this->draw(color, this->type);
}

void Ellipse::draw(const Color& color, const Ellipse::Type type) const {
    const Position pos = this->getPosition();
    const Size sz = this->getSize();
    
    wColor4f(color);

    auto drawFilled = [pos, sz](const Color& color) -> void {
        glBegin(GL_TRIANGLE_FAN);
        wVertex2i(pos + sz / 2);
        for (uint16_t i = 0; i <= 360; i += 16) {
            float angle = i * M_PI / 180.0;
            Vertexf circle = Vertexf {
                .x = cos(angle), 
                .y = sin(angle) 
            };
            wVertex2f(pos + sz / 2 + circle * sz / 2);
        }
        wVertex2f(pos + sz / 2 + Vertexf { 
            .x = 1, 
            .y = 0 
        } * sz / 2);
        glEnd();
    };    
    auto drawOutline = [pos, sz](const Color& color) -> void {
        glBegin(GL_LINE_LOOP);
        for (uint16_t i = 0; i <= 360; i += 16) {
            float angle = i * M_PI / 180.0;
            Vertexf circle = Vertexf {
                .x = cos(angle), 
                .y = sin(angle) 
            };
            wVertex2f(pos + sz / 2 + circle * sz / 2);
        }
        wVertex2f(pos + sz / 2 + Vertexf { 
            .x = 1, 
            .y = 0 
        } * sz / 2);
        glEnd();
    };
    switch (type) {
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

// Text —————————————————————————————————————————————
// Text draw calls ——————————————————————————————————

void Text::draw() const {
    this->draw(this->getColor(), this->type);
}

void Text::draw(const Color& color) const {
    this->draw(color, this->type);
}

void Text::draw(const Color& color, const Text::Type type) const {
    const Position pos = this->getPosition();
    const Size sz = this->getSize();

    int textWidth = 0;
    for (const unsigned char character : this->text) {
        textWidth += glutBitmapWidth(this->font, character);
    }

    const int fontHeight = bitmapFontHeight(this->font);
    const float rasterX = static_cast<float>(pos.x) +
        (sz.width == 0 ? 0.0f : (static_cast<float>(sz.width) - textWidth) / 2.0f);
    const float rasterY = static_cast<float>(pos.y) +
        (sz.height == 0 ? 0.0f :
            (static_cast<float>(sz.height) - fontHeight) / 2.0f + fontHeight / 4.0f);

    wColor4f(color);
    glRasterPos2f(rasterX, rasterY);

    switch (type) {
    case Type::Normal:
        for (const char& c : this->text) {
            glutBitmapCharacter(this->font, c);
        }
        return;
    }
}

// Button ———————————————————————————————————————————
// Button private handles ———————————————————————————

auto Button::pickColor() const -> ButtonColorPack {
    ButtonColorPack pack;
    const Theme& theme = *this->getTheme();
    
    pack.fl = wThemeColorHandler4f(theme, ThemeColor::ButtonFill);
    pack.bd = wThemeColorHandler4f(theme, ThemeColor::ButtonOutline);
    pack.txt = wThemeColorHandler4f(theme, ThemeColor::ButtonText);

    if (this->isPressed) {
        pack.fl = wThemeColorHandler4f(theme, ThemeColor::ButtonPressed);
    } else if (this->isHovered) {
        pack.fl = wThemeColorHandler4f(theme, ThemeColor::ButtonHovered);
    } else if (this->isDisabled) {
        pack.fl = wThemeColorHandler4f(theme, ThemeColor::ButtonDisabled);
    }
    return pack;
}

// Button constructors and destructor ———————————————

Button::Button(IShape* shp, std::string txt, 
               const Theme* thm, std::function<void()> onClick, Type tp)
    : IWidget(shp, new Rectangle(shp->getPosition(), shp->getSize(), Color::Transparent, Rectangle::Outline), thm), onClick(onClick), type(tp) {
    if (!shp) throw std::invalid_argument("Button shape cannot be null");

    ButtonColorPack pack = this->pickColor();
    ShapePack shapes = this->getShapePack();

    shapes.fill->setColor(pack.fl);
    shapes.outline->setColor(pack.bd);
    this->txt = new Text(shp->getPosition(), shp->getSize(), txt, pack.txt);
}

// Button draw call —————————————————————————————————

void Button::draw() const {
    const ShapePack shape = this->getShapePack();

    if (this->getIsUpdated()) {
        const ButtonColorPack pack = this->pickColor();
        shape.fill->setColor(pack.fl);
        if (shape.outline) shape.outline->setColor(pack.bd);
        this->txt->setColor(pack.txt);
        this->setIsUpdated(false);
    }
    
    shape.fill->draw();
    if (shape.outline) shape.outline->draw();
    this->txt->draw();
}

// Button glut handles ——————————————————————————————

auto Button::handleMouse(int32_t button, int32_t state, float mx, float my) -> void {
    if (button != GLUT_LEFT_BUTTON) return;
    this->setIsUpdated(true);
    if (state == GLUT_UP) {
        this->isPressed = false;
        this->isClicked = false;
        return;
    }
    if (state != GLUT_DOWN) return;

    switch (this->type) {
    case Type::Clickable: {
        if (this->isDisabled) return;
        if (!this->isPressed) this->isClicked = false; 
        if (!this->isHovered) return;
        const ShapePack shape = this->getShapePack();

        if (shape.fill == nullptr) {
            this->isPressed = false;
            this->isHovered = false;
            this->isDisabled = true;
            return;
        }

        const Position pos = shape.fill->getPosition();
        const Size sz = shape.fill->getSize();
        
        this->isPressed = mx >= pos.x && mx <= pos.x + sz.width &&
                          my >= pos.y && my <= pos.y + sz.height;

        if (this->isHovered && this->isPressed && !this->isClicked) {
            this->onClick();
            this->isClicked = true;
        }
        return;
    } case Type::Pressable: {
        if (this->isDisabled) return;
        if (!this->isPressed) this->isClicked = false; 
        const ShapePack shape = this->getShapePack();

        if (shape.fill == nullptr) {
            this->isPressed = false;
            this->isHovered = false;
            this->isDisabled = true;
            return;
        }

        const Position pos = shape.fill->getPosition();
        const Size sz = shape.fill->getSize();

        this->isPressed = mx >= pos.x && mx <= pos.x + sz.width &&
                          my >= pos.y && my <= pos.y + sz.height;
        
        if (this->isHovered && this->isPressed && !this->isClicked) {
            this->onClick();
            this->isClicked = true;
        }
        return;
    } }
}

auto Button::handleMotion(float mx, float my) -> void {
    this->setIsUpdated(true);
    if (this->isDisabled) {
        this->isHovered = false;
        return;
    }
    
    const ShapePack shape = this->getShapePack();
    
    if (shape.fill == nullptr) {
        this->isPressed = false;
        this->isHovered = false;
        this->isDisabled = true;
        return;
    }

    const Position pos = shape.fill->getPosition();
    const Size sz = shape.fill->getSize();
    
    this->isHovered = mx >= pos.x && mx <= pos.x + sz.width &&
                      my >= pos.y && my <= pos.y + sz.height;
}

// Checkbox —————————————————————————————————————————
// Checkbox private handles —————————————————————————

auto Checkbox::pickColor() const -> CheckboxColorPack {
    CheckboxColorPack pack;
    const Theme& theme = *this->getTheme();
    
    pack.fl = wThemeColorHandler4f(theme, ThemeColor::CheckboxFill);
    pack.bd = wThemeColorHandler4f(theme, ThemeColor::CheckboxOutline);
    pack.txt = wThemeColorHandler4f(theme, ThemeColor::CheckboxText);

    if (this->isChecked) {
        pack.fl = wThemeColorHandler4f(theme, ThemeColor::CheckboxPressed);
    } else if (this->isHovered) {
        pack.fl = wThemeColorHandler4f(theme, ThemeColor::CheckboxHovered);
    } else if (this->isDisabled) {
        pack.fl = wThemeColorHandler4f(theme, ThemeColor::CheckboxDisabled);
    }
    return pack;
}

// Checkbox constructors and destructor —————————————

Checkbox::Checkbox(IShape* shp, std::string txt, const Theme* thm, std::function<void(bool)> onToggle)
    : IWidget(shp, new Rectangle(shp->getPosition(), shp->getSize(), Color::Transparent, Rectangle::Outline), thm), onToggle(onToggle) {
    if (!shp) throw std::invalid_argument("Checkbox shape cannot be null");
    
    CheckboxColorPack pack = this->pickColor();
    ShapePack shapes = this->getShapePack();

    const Position pos = shp->getPosition();
    const Size sz = shp->getSize();
    
    shapes.fill->setColor(pack.fl);
    shapes.outline->setColor(pack.bd);
    this->txt = new Text(Position {
        .x = static_cast<uint16_t>(pos.x + sz.width + 8),
        .y = pos.y
    }, Size {
        .width = 0,
        .height = sz.height
    }, txt, pack.txt);
}

// Checkbox draw call ———————————————————————————————

void Checkbox::draw() const {
    const ShapePack shape = this->getShapePack();

    if (this->getIsUpdated()) {
        const CheckboxColorPack pack = this->pickColor();
        shape.fill->setColor(pack.fl);
        if (shape.outline) shape.outline->setColor(pack.bd);
        this->txt->setColor(pack.txt);
        this->setIsUpdated(false);
    }
    
    shape.fill->draw();
    if (shape.outline) shape.outline->draw();
    this->txt->draw();
}

// Checkbox glut handles ————————————————————————————

auto Checkbox::handleMouse(int32_t button, int32_t state, float mx, float my) -> void {
    if (this->isDisabled) return;
    if (button != GLUT_LEFT_BUTTON) return;
    this->setIsUpdated(true);

    if (state == GLUT_UP) {
        this->isClicked = false;
        return;
    }
    if (state != GLUT_DOWN) return;

    const ShapePack shape = this->getShapePack();

    if (shape.fill == nullptr) {
        this->isChecked = false;
        this->isHovered = false;
        this->isClicked = false;
        this->isDisabled = true;
        return;
    }

    const Position pos = shape.fill->getPosition();
    const Size sz = shape.fill->getSize();

    this->isHovered = mx >= pos.x && mx <= pos.x + sz.width &&
                      my >= pos.y && my <= pos.y + sz.height;

    if (this->isHovered && !this->isClicked) {
        this->isChecked = !this->isChecked;
        this->isClicked = true;
        this->onToggle(this->isChecked);
    }
}

auto Checkbox::handleMotion(float mx, float my) -> void {
    this->setIsUpdated(true);
    if (this->isDisabled) {
        this->isHovered = false;
        return;
    }

    const ShapePack shape = this->getShapePack();
    
    if (shape.fill == nullptr) {
        this->isChecked = false;
        this->isHovered = false;
        this->isDisabled = true;
        return;
    }

    const Position pos = shape.fill->getPosition();
    const Size sz = shape.fill->getSize();
    
    this->isHovered = mx >= pos.x && mx <= pos.x + sz.width &&
                      my >= pos.y && my <= pos.y + sz.height;

}

// Slider ———————————————————————————————————————————
// Slider private handles ———————————————————————————

auto Slider::pickColor() const -> SliderColorPack {
    SliderColorPack pack;
    const Theme& theme = *this->getTheme();
    
    pack.fl = wThemeColorHandler4f(theme, ThemeColor::SliderFill);
    pack.bd = wThemeColorHandler4f(theme, ThemeColor::SliderOutline);
    pack.txt = wThemeColorHandler4f(theme, ThemeColor::SliderText);

    if (this->isDragging) {
        pack.fl = wThemeColorHandler4f(theme, ThemeColor::SliderPressed);
    } else if (this->isHovered) {
        pack.fl = wThemeColorHandler4f(theme, ThemeColor::SliderHovered);
    } else if (this->isDisabled) {
        pack.fl = wThemeColorHandler4f(theme, ThemeColor::SliderDisabled);
    }
    return pack;
}

// Slider constructors and destructor ———————————————

Slider::Slider(Rectangle* shp, std::string txt, const Theme* thm, std::function<void(float)> onSlide) 
    : IWidget(shp, new Rectangle(shp->getPosition(), shp->getSize(), Color::Transparent, Rectangle::Outline), thm), onSlide(onSlide) {
    if (!shp) throw std::invalid_argument("Slider shape cannot be null");

    SliderColorPack pack = this->pickColor();
    ShapePack shapes = this->getShapePack();

    shapes.fill->setColor(pack.fl);
    shapes.outline->setColor(pack.bd);
    this->txt = new Text(shp->getPosition(), shp->getSize(), txt, pack.txt);
}

// Slider draw call —————————————————————————————————

void Slider::draw() const {
    const ShapePack shape = this->getShapePack();
    
    if (this->getIsUpdated()) {
        const SliderColorPack pack = this->pickColor();
        shape.fill->setColor(pack.fl);
        if (shape.outline) shape.outline->setColor(pack.bd);
        this->txt->setColor(pack.txt);
        this->setIsUpdated(false);
    }

    shape.fill->draw();
    if (shape.outline) shape.outline->draw();
    this->txt->draw();
}

// Slider glut handles ——————————————————————————————

auto Slider::handleMouse(int32_t button, int32_t state, float mx, float my) -> void {
    if (this->isDisabled || button != GLUT_LEFT_BUTTON) return;

    if (state == GLUT_UP) {
        this->isDragging = false;
        this->setIsUpdated(true);
        return;
    }
    if (state != GLUT_DOWN) return;

    const ShapePack shape = this->getShapePack();
    if (shape.fill == nullptr) {
        this->isClicked = false;
        this->isHovered = false;
        this->isDragging = false;
        this->isDisabled = true;
        this->setIsUpdated(true);
        return;
    }

    const Position pos = shape.fill->getPosition();
    const Size sz = shape.fill->getSize();

    this->isHovered = mx >= pos.x && mx <= pos.x + sz.width &&
                      my >= pos.y && my <= pos.y + sz.height;
    this->setIsUpdated(true);
                      
    if (!this->isHovered || sz.width <= 0) return;

    this->isDragging = true;

    const float newValue = std::clamp((mx - pos.x) / sz.width, 0.0f, 1.0f);
    
    if (newValue != this->value) {
        this->value = newValue;
        this->onSlide(this->value);
    }
}

auto Slider::handleMotion(float mx, float my) -> void {
    if (this->isDisabled) {
        this->isHovered = false;
        this->setIsUpdated(true);
        return;
    }

    const ShapePack shape = this->getShapePack();
    if (shape.fill == nullptr) {
        this->isClicked = false;
        this->isHovered = false;
        this->isDragging = false;
        this->isDisabled = true;
        this->setIsUpdated(true);
        return;
    }

    const Position pos = shape.fill->getPosition();
    const Size sz = shape.fill->getSize();
    
    this->isHovered = mx >= pos.x && mx <= pos.x + sz.width &&
                      my >= pos.y && my <= pos.y + sz.height;
    this->setIsUpdated(true);
    
    if (!this->isDragging || sz.width <= 0) return;

    const float newValue = std::clamp((mx - pos.x) / sz.width, 0.0f, 1.0f);
    if (newValue != this->value) {
        this->value = newValue;
        this->onSlide(this->value);
    }
}

// ——————————————————————————————————————————————————

}  // namespace ui