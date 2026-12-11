#ifndef SHARED_ENGINE_HPP
#define SHARED_ENGINE_HPP

#define _USE_MATH_DEFINES

#include <windows.h>
#include <cstdint>
#include <functional>
#include <array>
#include <span>
#include <string>
#include <cmath>

#include <glut.h>

struct Color {
    float r;
    float g;
    float b;
    float a;

    constexpr Color operator-() const {
        return Color {
            .r = -this->r,
            .g = -this->g,
            .b = -this->b,
            .a = this->a
        };
    } constexpr Color operator+(const Color& other) const {
        return Color {
            .r = this->r + other.r,
            .g = this->g + other.g,
            .b = this->b + other.b,
            .a = this->a 
        };
    } constexpr Color operator-(const Color& other) const {
        return *this + (-other);
    } constexpr Color operator+(float scalar) const {
        return Color {
            .r = this->r + scalar,
            .g = this->g + scalar,
            .b = this->b + scalar,
            .a = this->a 
        };
    } constexpr Color operator-(float scalar) const {
        return *this + (-scalar);
    } constexpr Color operator*(float scalar) const {
        return Color {
            .r = this->r * scalar,
            .g = this->g * scalar,
            .b = this->b * scalar,
            .a = this->a 
        };
    } constexpr Color operator/(float scalar) const {
        return Color {
            .r = this->r / scalar,
            .g = this->g / scalar,
            .b = this->b / scalar,
            .a = this->a 
        };
    } constexpr Color operator*(const Color& other) const {
        return Color {
            .r = this->r * other.r,
            .g = this->g * other.g,
            .b = this->b * other.b,
            .a = this->a * other.a
        };
    } constexpr Color operator/(const Color& other) const {
        return Color {
            .r = this->r / other.r,
            .g = this->g / other.g,
            .b = this->b / other.b,
            .a = this->a / other.a
        };
    }

    static const Color Transparent;
    static const Color White;
    static const Color Grey05;
    static const Color Grey03;
    static const Color Grey01;
    static const Color Black;
    static const Color Red;
    static const Color Green;
    static const Color Blue;
};

// Color constants ——————————————————————————————————

inline const Color Color::Transparent = Color { 
    .r = 0.0f, 
    .g = 0.0f, 
    .b = 0.0f, 
    .a = 0.0f 
}; inline const Color Color::White = Color { 
    .r = 1.0f, 
    .g = 1.0f, 
    .b = 1.0f, 
    .a = 1.0f 
}; inline const Color Color::Grey05 = Color { 
    .r = 0.5f, 
    .g = 0.5f, 
    .b = 0.5f, 
    .a = 1.0f 
}; inline const Color Color::Grey03 = Color { 
    .r = 0.3f, 
    .g = 0.3f, 
    .b = 0.3f, 
    .a = 1.0f 
}; inline const Color Color::Grey01 = Color { 
    .r = 0.1f, 
    .g = 0.1f, 
    .b = 0.1f, 
    .a = 1.0f 
}; inline const Color Color::Black = Color { 
    .r = 0.0f, 
    .g = 0.0f, 
    .b = 0.0f, 
    .a = 1.0f 
}; inline const Color Color::Red = Color { 
    .r = 1.0f, 
    .g = 0.0f, 
    .b = 0.0f, 
    .a = 1.0f 
}; inline const Color Color::Green = Color { 
    .r = 0.0f, 
    .g = 1.0f, 
    .b = 0.0f, 
    .a = 1.0f 
}; inline const Color Color::Blue = Color { 
    .r = 0.0f, 
    .g = 0.0f, 
    .b = 1.0f, 
    .a = 1.0f 
}; 

// Color utility function ———————————————————————————

// Set the vertexes color
// @param c color to set
inline auto wColor4f(const Color& c) -> void {
    glColor4f(c.r, c.g, c.b, c.a);
} 

// ——————————————————————————————————————————————————

struct Theme {
    bool isMonoMode = false;
    bool isAutoAccent = false;
    Color primary;
    Color secondary;
    Color text;
    Color hovered;
    Color pressed;
    Color disabled;
// Button colors ————————————————————————————————————
    Color buttonFill;
    Color buttonOutline;
    Color buttonText;
    Color buttonHovered;
    Color buttonPressed;
    Color buttonDisabled; 
// Checkbox colors ——————————————————————————————————
    Color checkboxFill;
    Color checkboxOutline;
    Color checkboxText;
    Color checkboxHovered;
    Color checkboxPressed;
    Color checkboxDisabled; 
// Slider colors ————————————————————————————————————
    Color sliderFill;
    Color sliderOutline;
    Color sliderText;
    Color sliderHovered;
    Color sliderPressed;
    Color sliderDisabled; 
// Scrollbar colors —————————————————————————————————
    Color scrollbarFill;
    Color scrollbarOutline;
    Color scrollbarHovered;
    Color scrollbarPressed;
    Color scrollbarDisabled; 
// ——————————————————————————————————————————————————
    static const Theme MonokaiLight;
    static const Theme MonokaiDark;
};

// Theme constants ——————————————————————————————————

inline const Theme Theme::MonokaiLight = Theme {
    .isMonoMode = true,
    .primary = Color::White,
    .secondary = Color::Grey05 + Color::Grey03,
    .text = Color::Black,
    .hovered = Color::Grey05 + Color::Grey01,
    .pressed = Color::Grey03 + Color::Grey01,
    .disabled = Color::Grey01 + Color::Grey01
}; inline const Theme Theme::MonokaiDark = Theme {
    .isMonoMode = true,
    .primary = Color::Black,
    .secondary = Color::Grey01 + Color::Grey01,
    .text = Color::White,
    .hovered = Color::Grey03 + Color::Grey01,
    .pressed = Color::Grey05 + Color::Grey01,
    .disabled = Color::Grey05 + Color::Grey03
};

// ——————————————————————————————————————————————————

enum class ThemeColor : uint8_t {
    Primary,
    Secondary,
    Text,
    Hovered,
    Pressed,
    Disabled,
// Button colors ————————————————————————————————————
    ButtonFill,
    ButtonOutline,
    ButtonText,
    ButtonHovered,
    ButtonPressed,
    ButtonDisabled,
// Checkbox colors ——————————————————————————————————
    CheckboxFill,
    CheckboxOutline,
    CheckboxText,
    CheckboxHovered,
    CheckboxPressed,
    CheckboxDisabled,
// Slider colors ————————————————————————————————————
    SliderFill,
    SliderOutline,
    SliderText,
    SliderHovered,
    SliderPressed,
    SliderDisabled,
// Scrollbar colors —————————————————————————————————
    ScrollbarFill,
    ScrollbarOutline,
    ScrollbarHovered,
    ScrollbarPressed,
    ScrollbarDisabled
// ——————————————————————————————————————————————————
};

// theme option handler color pick handler ——————————

// Receive the ThemeColor option and return the 
// corrresponding color from the current theme
// @param theme current theme
// @param colorType type of theme color to retrieve
inline auto wThemeColorHandler4f(const Theme& theme, ThemeColor colorType) -> Color {
    if (theme.isMonoMode) {
        if (theme.isAutoAccent) {
            switch (colorType) {
                case ThemeColor::Primary:
                case ThemeColor::ButtonFill:
                case ThemeColor::CheckboxFill:
                case ThemeColor::SliderFill:
                case ThemeColor::ScrollbarFill:
                    return theme.primary;
                case ThemeColor::Secondary:
                case ThemeColor::ButtonOutline:
                case ThemeColor::CheckboxOutline:
                case ThemeColor::SliderOutline:
                case ThemeColor::ScrollbarOutline:
                    return theme.primary * 0.8f;                
                case ThemeColor::Text:
                case ThemeColor::ButtonText:
                case ThemeColor::CheckboxText:
                case ThemeColor::SliderText:
                    return theme.text;
                case ThemeColor::Hovered:
                case ThemeColor::ButtonHovered:
                case ThemeColor::CheckboxHovered:
                case ThemeColor::SliderHovered:
                case ThemeColor::ScrollbarHovered:
                    return theme.primary * 0.6f;
                case ThemeColor::Pressed:
                case ThemeColor::ButtonPressed:
                case ThemeColor::CheckboxPressed:
                case ThemeColor::SliderPressed:
                case ThemeColor::ScrollbarPressed:
                    return theme.primary * 0.4f;
                case ThemeColor::Disabled:
                case ThemeColor::ButtonDisabled:
                case ThemeColor::CheckboxDisabled:
                case ThemeColor::SliderDisabled:
                case ThemeColor::ScrollbarDisabled:
                    return theme.primary * 0.2f;
            }
        } else {
            switch (colorType) {
                case ThemeColor::Primary:
                case ThemeColor::ButtonFill:
                case ThemeColor::CheckboxFill:
                case ThemeColor::SliderFill:
                case ThemeColor::ScrollbarFill:
                    return theme.primary;
                case ThemeColor::Secondary:
                case ThemeColor::ButtonOutline:
                case ThemeColor::CheckboxOutline:
                case ThemeColor::SliderOutline:
                case ThemeColor::ScrollbarOutline:
                    return theme.secondary;
                case ThemeColor::Text:
                case ThemeColor::ButtonText:
                case ThemeColor::CheckboxText:
                case ThemeColor::SliderText:
                    return theme.text;
                case ThemeColor::Hovered:
                case ThemeColor::ButtonHovered:
                case ThemeColor::CheckboxHovered:
                case ThemeColor::SliderHovered:
                case ThemeColor::ScrollbarHovered:
                    return theme.hovered;
                case ThemeColor::Pressed:
                case ThemeColor::ButtonPressed:
                case ThemeColor::CheckboxPressed:
                case ThemeColor::SliderPressed:
                case ThemeColor::ScrollbarPressed:
                    return theme.pressed;
                case ThemeColor::Disabled:
                case ThemeColor::ButtonDisabled:
                case ThemeColor::CheckboxDisabled:
                case ThemeColor::SliderDisabled:
                case ThemeColor::ScrollbarDisabled:
                    return theme.disabled;
            }
        }
    } else {
        if (theme.isAutoAccent) {
            switch (colorType) {
                case ThemeColor::Primary:
                    return theme.primary;
                case ThemeColor::Secondary:
                    return theme.primary * 0.8f;
                case ThemeColor::Hovered:
                    return theme.primary * 0.6f;
                case ThemeColor::Pressed:
                    return theme.primary * 0.4f;
                case ThemeColor::Disabled:
                    return theme.primary * 0.2f;
                case ThemeColor::ButtonFill:
                    return theme.buttonFill;
                case ThemeColor::ButtonOutline:
                    return theme.buttonFill * 0.8f;
                case ThemeColor::ButtonText:
                    return theme.buttonText;
                case ThemeColor::ButtonHovered:
                    return theme.buttonFill * 0.6f;
                case ThemeColor::ButtonPressed:
                    return theme.buttonFill * 0.4f;
                case ThemeColor::ButtonDisabled:
                    return theme.buttonFill * 0.2f;
                case ThemeColor::CheckboxFill:
                    return theme.checkboxFill;
                case ThemeColor::CheckboxOutline:
                    return theme.checkboxFill * 0.8f;
                case ThemeColor::CheckboxText:
                    return theme.checkboxText;
                case ThemeColor::CheckboxHovered:
                    return theme.checkboxFill * 0.6f;
                case ThemeColor::CheckboxPressed:
                    return theme.checkboxFill * 0.4f;
                case ThemeColor::CheckboxDisabled:
                    return theme.checkboxFill * 0.2f;
                case ThemeColor::SliderFill:
                    return theme.sliderFill;
                case ThemeColor::SliderOutline:
                    return theme.sliderFill * 0.8f;
                case ThemeColor::SliderText:
                    return theme.sliderText;
                case ThemeColor::SliderHovered:
                    return theme.sliderFill * 0.6f;
                case ThemeColor::SliderPressed:
                    return theme.sliderFill * 0.4f;
                case ThemeColor::SliderDisabled:
                    return theme.sliderFill * 0.2f;
                case ThemeColor::ScrollbarFill:
                    return theme.scrollbarFill;
                case ThemeColor::ScrollbarOutline:
                    return theme.scrollbarFill * 0.8f;
                case ThemeColor::ScrollbarHovered:
                    return theme.scrollbarFill * 0.6f;
                case ThemeColor::ScrollbarPressed:
                    return theme.scrollbarFill * 0.4f;
                case ThemeColor::ScrollbarDisabled:
                    return theme.scrollbarFill * 0.2f;
            }
        } else {
            switch (colorType) {
                case ThemeColor::Primary:
                    return theme.primary;
                case ThemeColor::Secondary:
                    return theme.secondary;
                case ThemeColor::Hovered:
                    return theme.hovered;
                case ThemeColor::Pressed:
                    return theme.pressed;
                case ThemeColor::Disabled:
                    return theme.disabled;
                case ThemeColor::ButtonFill:
                    return theme.buttonFill;
                case ThemeColor::ButtonOutline:
                    return theme.buttonOutline;
                case ThemeColor::ButtonHovered:
                    return theme.buttonHovered;
                case ThemeColor::ButtonPressed:
                    return theme.buttonPressed;
                case ThemeColor::ButtonDisabled:
                    return theme.buttonDisabled;
                case ThemeColor::ButtonText:
                    return theme.buttonText;
                case ThemeColor::CheckboxFill:
                    return theme.checkboxFill;
                case ThemeColor::CheckboxOutline:
                    return theme.checkboxOutline;
                case ThemeColor::CheckboxText:
                    return theme.checkboxText;
                case ThemeColor::CheckboxHovered:
                    return theme.checkboxHovered;
                case ThemeColor::CheckboxPressed:
                    return theme.checkboxPressed;
                case ThemeColor::CheckboxDisabled:
                    return theme.checkboxDisabled;
                case ThemeColor::SliderFill:
                    return theme.sliderFill;
                case ThemeColor::SliderOutline:
                    return theme.sliderOutline;
                case ThemeColor::SliderText:
                    return theme.sliderText;
                case ThemeColor::SliderHovered:
                    return theme.sliderHovered;
                case ThemeColor::SliderPressed:
                    return theme.sliderPressed;
                case ThemeColor::SliderDisabled:
                    return theme.sliderDisabled;
                case ThemeColor::ScrollbarFill:
                    return theme.scrollbarFill;
                case ThemeColor::ScrollbarOutline:
                    return theme.scrollbarOutline;
                case ThemeColor::ScrollbarHovered:
                    return theme.scrollbarHovered;
                case ThemeColor::ScrollbarPressed:
                    return theme.scrollbarPressed;
                case ThemeColor::ScrollbarDisabled:
                    return theme.scrollbarDisabled; 
            }
        }
    }
    return Color::Black; 
}

// ——————————————————————————————————————————————————

#endif // SHARED_ENGINE_HPP