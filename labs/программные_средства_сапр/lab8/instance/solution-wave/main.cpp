#include "3d_engine.hpp"
#include "lab1/WaveAlgorithm.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <windows.h>

namespace {

bool loadField(Matrix2& matrix, const std::filesystem::path& path) {
    std::ifstream file(path);
    const Pos2 size = matrix.get_size();

    for (int y = 0; y < size.y; ++y) {
        for (int x = 0; x < size.x; ++x) {
            char ch;
            
            if (!(file >> ch) || (ch != '-' && ch != '%')) return false;

            matrix.set({ch}, {x, y});
        }
    }

    char extra;
    
    return !(file >> extra) && file.eof();
}

void printGrid(std::ostream& out, const Matrix2& matrix) {
    matrix.print(out, [](Matrix2::Element elem) {
        return (elem.condition & MARK_AS_PATH_BIT) ? '#' : elem.symbol;
    });
}

void printWave(const Matrix2& matrix) {
    const auto size = matrix.get_size();
    const auto width = std::to_string(size.x * size.y - 1).size();

    matrix.print(std::cout, [width](Matrix2::Element elem) {
        const auto text = elem.symbol == '-' && (elem.condition & CHECKED_BIT) ? std::to_string(elem.info) : 
                                                                                 std::string(1, elem.symbol);

        return std::string(width - text.size(), ' ') + text;
    });
}

int solve(Matrix2& matrix, int argc, wchar_t** argv) {
    if (argc > 2) {
        std::cerr << "Запуск: solution-wave.exe [выходной_файл]\n";
        return -1;
    }

    const auto field = std::filesystem::path(argv[0]).parent_path() / "field.txt";

    if (!loadField(matrix, field)) {
        std::cerr << "Не удалось прочитать поле 24x24 из field.txt рядом с программой.\n";
        return -1;
    }

    std::cout << "Исходное поле (- свободно, % препятствие)\n";
    printGrid(std::cout, matrix);
    std::cout << "\nX — столбец слева направо, Y — строка сверху вниз. Нумерация с 1.\n";

    WaveAlgorithm algorithm(matrix);
    Results result;

    do {
        std::cout << "Введите Ax Ay Bx By (от 1 до 24): ";
        std::string line;
    
        if (!std::getline(std::cin, line)) return -1;
    
        std::istringstream input(line);
        int ax, ay, bx, by;
        char extra;
    
        if (!(input >> ax >> ay >> bx >> by) || 
            (input >> extra) ||
            ax < 1 || ay < 1 || bx < 1 || by < 1) {
            std::cout << "Нужны четыре целых положительных числа.\n";
            
            result = Results::INVALID_INPUT;
    
            continue;
        }
    
        result = algorithm.initiate({ax - 1, ay - 1}, {bx - 1, by - 1});
    
        if (result == Results::INVALID_INPUT) {
            std::cout << "Выберите две разные свободные клетки внутри поля.\n";
        }
    } while (result == Results::INVALID_INPUT);

    std::cout << "\nРаспространение волны от A\n";
    printWave(matrix);

    if (result == Results::SUCCESS) {
        std::cout << "\nКратчайший путь (#) от A до B\n";
        printGrid(std::cout, matrix);
        std::cout << "Длина пути в шагах: " << algorithm.get_path_length() << '\n';
    } else {
        std::cout << "Путь не найден.\n";
    }

    if (argc == 2) {
        const std::filesystem::path outputPath(argv[1]);
        std::error_code error;
        const auto parentPath = outputPath.parent_path();
        
        if (!parentPath.empty()) {
            std::filesystem::create_directories(parentPath, error);
        }

        if (error) {
            std::cerr << "Не удалось создать папки для выходного файла.\n";
            return -1;
        }

        std::ofstream file{outputPath};

        if (!file.is_open()) {
            std::cerr << "Не удалось открыть выходной файл.\n";
            return -1;
        }

        printGrid(file, matrix);
        file.close();
    
        if (!file) {
            std::cerr << "Не удалось записать выходной файл.\n";
            return -1;
        }

        std::cout << "Сетка записана в указанный файл.\n";
    }

    if (result == Results::SUCCESS) {
        std::cout << "Красный куб — A, синий — B. Вращение — ЛКМ, масштаб — +/-, "
                     "вид сверху — T, сброс — R, выход — Esc.\n";
    }

    return algorithm.get_path_length();
}

} // namespace

int wmain(int argc, wchar_t** argv) {
    const UINT codePage = GetConsoleOutputCP();
    if (codePage) SetConsoleOutputCP(CP_UTF8);

    Matrix2 matrix = Matrix2(24, 24);
    const int length = solve(matrix, argc, argv);
    std::cout.flush();

    if (codePage) SetConsoleOutputCP(codePage);
    if (length > 0) mesh::showField(matrix, length);

    return length < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
