#pragma once

#include <ostream>
#include <vector>

struct Pos2 {
    int x;
    int y;

    constexpr Pos2 operator+(Pos2 other) const noexcept {
        return {x + other.x, y + other.y};
    }

    constexpr bool operator==(Pos2 other) const noexcept {
        return x == other.x && y == other.y;
    }
};

enum Conditions {
    CHECKED_BIT      = 0b0001,
    POINT_A_BIT      = 0b0010,
    POINT_B_BIT      = 0b0100,
    MARK_AS_PATH_BIT = 0b1000
};

class Matrix2 {
public:
    struct Element {
        char symbol = '-';
        int condition = 0;
        int info = 0; // Номер волны от начала пути.
    };

    Matrix2(int size_x, int size_y) : size{size_x, size_y}, cells(size_x * size_y) {}

    Pos2 get_size() const noexcept { return size; }

    bool contains(Pos2 pos) const noexcept {
        return pos.x >= 0 && pos.x < size.x && pos.y >= 0 && pos.y < size.y;
    }

    const Element& get(Pos2 pos) const {
        return cells[pos.y * size.x + pos.x];
    }

    void set(Element elem, Pos2 pos) {
        cells[pos.y * size.x + pos.x] = elem;
    }

    template<typename Formatter>
    void print(std::ostream& out, Formatter print_func) const {
        for (int y = 0; y < size.y; ++y) {
            for (int x = 0; x < size.x; ++x) {
                out << print_func(get({x, y})) << (x + 1 == size.x ? '\n' : ' ');
            }
        }
    }

private:
    Pos2 size;
    std::vector<Element> cells;
};
