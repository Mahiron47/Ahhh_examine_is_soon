#pragma once

#include "Matrix2.hpp"

#include <queue>
#include <stdexcept>

enum class Results { SUCCESS, PATH_NOT_FOUND, INVALID_INPUT };

class WaveAlgorithm {
    struct Node2 {
        Pos2 pos;
        int wave;
    };

    // Порядок обхода из первой лабораторной. Диагональных переходов нет.
    static constexpr Pos2 directions[] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

    Matrix2& matrix;
    int path_length = 0;

    void get_neighbors(Node2 node, std::queue<Node2>& queue) {
        for (Pos2 direction : directions) {
            const Pos2 pos = node.pos + direction;
            if (!matrix.contains(pos)) continue;

            auto neighbor = matrix.get(pos);
            if (neighbor.symbol == '%' || (neighbor.condition & CHECKED_BIT)) continue;

            neighbor.condition |= CHECKED_BIT;
            neighbor.info = node.wave + 1;
            matrix.set(neighbor, pos);
            queue.push({pos, neighbor.info});
        }
    }

    void mark_path(Node2 node) {
        // От B идём по убывающим номерам волн. A и B оставляем без метки пути.
        for (int wave = node.wave - 1; wave > 0; --wave) {
            for (Pos2 direction : directions) {
                const Pos2 pos = node.pos + direction;
                if (!matrix.contains(pos)) continue;

                auto cell = matrix.get(pos);
                if ((cell.condition & CHECKED_BIT) && cell.info == wave) {
                    cell.condition |= MARK_AS_PATH_BIT;
                    matrix.set(cell, pos);
                    node = {pos, cell.info};
                    break;
                }
            }
            if (node.wave != wave) throw std::logic_error("Broken wave sequence");
        }
    }

public:
    explicit WaveAlgorithm(Matrix2& matrix) : matrix(matrix) {}

    Results initiate(Pos2 point_a, Pos2 point_b) {
        path_length = 0;
        if (!matrix.contains(point_a) || !matrix.contains(point_b) || point_a == point_b ||
            matrix.get(point_a).symbol == '%' || matrix.get(point_b).symbol == '%') {
            return Results::INVALID_INPUT;
        }

        const Pos2 size = matrix.get_size();
        for (int y = 0; y < size.y; ++y) {
            for (int x = 0; x < size.x; ++x) {
                if (matrix.get({x, y}).symbol != '%') matrix.set({}, {x, y});
            }
        }
        matrix.set({'A', POINT_A_BIT | CHECKED_BIT, 0}, point_a);
        matrix.set({'B', POINT_B_BIT, 0}, point_b);

        std::queue<Node2> queue;
        queue.push({point_a, 0});
        while (!queue.empty()) {
            const Node2 node = queue.front();
            queue.pop();
            if (node.pos == point_b) {
                path_length = node.wave;
                mark_path(node);
                return Results::SUCCESS;
            }
            get_neighbors(node, queue);
        }
        return Results::PATH_NOT_FOUND;
    }

    int get_path_length() const noexcept { return path_length; }
};
