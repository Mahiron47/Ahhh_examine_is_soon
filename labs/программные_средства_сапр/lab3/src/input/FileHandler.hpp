#ifndef FILE_HANDLER_HPP
#define FILE_HANDLER_HPP

#include <cmath>
#include <vector>

#include "input/plot_data/PlotData.hpp"

#define FileHandler FileHandler_T*

class FileHandler_T {
    const std::filesystem::path* _folder_path;
    std::deque<PlotData> _plot_datas;
    std::string _loaded_file_name;

    FileHandler_T(const std::filesystem::path* folder_path,
                  std::deque<PlotData> plot_datas = std::deque<PlotData>()) : _folder_path(folder_path),
                                                                              _plot_datas(plot_datas) {}

public:
    static FileHandler init(const std::filesystem::path&);
    static void destroy(FileHandler);

    bool execute_file_peeker(HWND);

    std::deque<PlotData>& get_plot_data() noexcept {
        return _plot_datas;
    }

    const std::string& get_loaded_file_name() const noexcept {
        return _loaded_file_name;
    }

   ~FileHandler_T() {
        if (_folder_path) delete _folder_path;
        for (auto& elem : _plot_datas) {
            PlotData_T::destroy(elem);
        }
    }
    FileHandler_T(FileHandler_T&& other) noexcept : _folder_path(other._folder_path),
                                                    _plot_datas(other._plot_datas),
                                                    _loaded_file_name(std::move(other._loaded_file_name)) {
        other._folder_path = nullptr;
        other._plot_datas = std::deque<PlotData>();
    }
    FileHandler_T& operator=(FileHandler_T&& other) noexcept {
        if (this == &other) return *this;

        _folder_path = other._folder_path;
        _plot_datas = other._plot_datas;
        _loaded_file_name = std::move(other._loaded_file_name);

        other._folder_path = nullptr;
        other._plot_datas = std::deque<PlotData>();

        return *this;
    }
    FileHandler_T(const FileHandler_T&) = delete;
    FileHandler_T& operator=(const FileHandler_T&) = delete;
};

inline FileHandler FileHandler_T::init(const std::filesystem::path& path) {
    return new FileHandler_T(new std::filesystem::path(path));
}

inline void FileHandler_T::destroy(FileHandler handler) {
    delete handler;
}

inline bool FileHandler_T::execute_file_peeker(HWND h_wnd) {
    wchar_t file_path[MAX_PATH] = {};
    OPENFILENAMEW ofn;

    ZeroMemory(&ofn, sizeof(ofn));

    ofn = OPENFILENAMEW {
        .lStructSize       = sizeof(OPENFILENAME),                                                  // Размер структуры в байтах (версионирование Win32 API)
        .hwndOwner         = h_wnd,                                                                 // Дескриптор родительского окна-владельца диалога
        .hInstance         = NULL,                                                                  // Дескриптор экземпляра модуля (нужен при использовании кастомного шаблона диалога)
        .lpstrFilter       = L"Текстовые файлы (*.txt)\0*.txt\0Все файлы (*.*)\0*.*\0",             // Строка фильтров типов файлов (формат: описание\0шаблон\0...\0\0)
        .lpstrCustomFilter = NULL,                                                                  // Буфер для сохранения пользовательского шаблона фильтра
        .nMaxCustFilter    = 0,                                                                     // Размер буфера пользовательского фильтра
        .nFilterIndex      = 1,                                                                     // 1-based индекс изначально выбранного фильтра из lpstrFilter
        .lpstrFile         = file_path,                                                             // Буфер, в который будет записан полный путь к выбранному файлу
        .nMaxFile          = MAX_PATH,                                                              // Максимальный размер буфера пути в символах (включая завершающий нуль-терминатор)
        .lpstrFileTitle    = NULL,                                                                  // Буфер для сохранения имени файла без пути (не требуется)
        .nMaxFileTitle     = 0,                                                                     // Размер буфера имени файла без пути
        .lpstrInitialDir   = _folder_path && !_folder_path->empty() ? _folder_path->c_str() : NULL, // Начальная директория при открытии проводника
        .lpstrTitle        = L"Выберите файл с данными графиков",                                   // Заголовок диалогового окна выбора файла
        .Flags             = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR,               // Флаги: проверка существования пути и файла, запрет изменения текущей директории приложения
        .nFileOffset       = 0,                                                                     // Смещение до имени файла в строке пути (выходной параметр API)
        .nFileExtension    = 0,                                                                     // Смещение до расширения файла в строке пути (выходной параметр API)
        .lpstrDefExt       = L"txt",                                                                // Расширение по умолчанию при вводе имени без расширения
        .lCustData         = 0,                                                                     // Пользовательские данные, передаваемые в hook-процедуру
        .lpfnHook          = NULL,                                                                  // Указатель на hook-процедуру (обработчик сообщений диалога)
        .lpTemplateName    = NULL,                                                                  // Имя шаблона диалогового окна из ресурсов
        .pvReserved        = 0,                                                                     // Зарезервировано
        .dwReserved        = 0,                                                                     // Зарезервировано
        .FlagsEx           = 0                                                                      // Расширение
    };

    if (GetOpenFileNameW(&ofn)) {
        MessageBoxW(h_wnd, ofn.lpstrFile, L"Имя файла", MB_OK);
    } else {
        return false;
    }

    std::ifstream file(file_path);

    if (!file.is_open()) throw std::runtime_error("FileHandler_T::init : failed to open plot data file.");

    for (auto& plot_data : _plot_datas) {
        PlotData_T::destroy(plot_data);
    }
    _plot_datas.clear();

    std::string token;
    u32 num_plots = 0;

    if (!(file >> token) || token != "header") {
        throw std::runtime_error("FileHandler_T::init : missing header.");
    }
    if (!(file >> num_plots) || num_plots == 0) {
        throw std::runtime_error("FileHandler_T::init : invalid plot count.");
    }
    if (!(file >> token) || token != "names") {
        throw std::runtime_error("FileHandler_T::init : missing names section.");
    }

    std::deque<std::string> names;
    while (file >> token && token != "values") {
        names.push_back(std::move(token));
    }

    if (names.size() != num_plots) {
        throw std::runtime_error("FileHandler_T::init : count of names don't match.");
    }
    if (token != "values") {
        throw std::runtime_error("FileHandler_T::init : missing values section.");
    }

    std::deque<std::vector<double>> rows;
    std::vector<double> scales(num_plots + 1, 1000000.0);

    auto update_scale = [](double scale, const std::string& value) {
        const std::size_t exponent_pos = value.find_first_of("eE");
        if (exponent_pos == std::string::npos) return scale;

        try {
            const i32 exponent = std::stoi(value.substr(exponent_pos + 1));
            if (exponent < 0) {
                long double scientific_scale = std::pow(10.0L, -static_cast<long double>(exponent));
                if (scientific_scale > scale) scale = static_cast<double>(scientific_scale);
            }
        } catch (const std::exception&) {}

        return scale;
    };

    while (file >> token && token != "end") {
        std::vector<double> row;
        row.reserve(num_plots + 1);

        for (u32 i = 0; i <= num_plots; ++i) {
            if (i != 0) {
                if (!(file >> token) || token == "end") {
                    throw std::runtime_error("FileHandler_T::init : count of Y values don't match.");
                }
            }

            std::size_t parsed = 0;
            double value;
            try {
                value = std::stod(token, &parsed);
            } catch (const std::exception&) {
                throw std::runtime_error("FileHandler_T::init : invalid numeric value.");
            }
            if (parsed != token.size()) {
                throw std::runtime_error("FileHandler_T::init : invalid numeric value.");
            }

            scales[i] = update_scale(scales[i], token);
            row.push_back(value);
        }
        rows.push_back(std::move(row));
    }

    if (rows.empty()) {
        throw std::runtime_error("FileHandler_T::init : plot data is empty.");
    }

    for (u32 column = 0; column <= num_plots; ++column) {
        long double max_absolute_value = 0.0L;
        for (const auto& row : rows) {
            max_absolute_value = std::max(max_absolute_value,
                std::abs(static_cast<long double>(row[column])));
        }
        if (max_absolute_value == 0.0L) continue;

        const long double max_scale = static_cast<long double>(LONG_MAX) / max_absolute_value;
        scales[column] = std::min(scales[column], static_cast<double>(max_scale));
    }

    const auto to_long = [](double value, double scale) {
        long double scaled = static_cast<long double>(value) * static_cast<long double>(scale);
        if (scaled > static_cast<long double>(LONG_MAX)) return LONG_MAX;
        if (scaled < static_cast<long double>(LONG_MIN)) return LONG_MIN;
        return static_cast<LONG>(std::llround(scaled));
    };

    for (u32 i = 0; i < num_plots; ++i) {
        POINT* points = new POINT[rows.size()];

        for (u32 j = 0; j < rows.size(); ++j) {
            points[j] = POINT {
                .x = to_long(rows[j][0], scales[0]),
                .y = to_long(rows[j][i + 1], scales[i + 1])
            };
        }

        _plot_datas.push_back(PlotData_T::init(std::move(names[i]), points, sc<u32>(rows.size()),
                                               scales[0], scales[i + 1]));
    }

    _loaded_file_name = std::filesystem::path(file_path).filename().string();
    return true;
}

#endif // FILE_HANDLER_HPP