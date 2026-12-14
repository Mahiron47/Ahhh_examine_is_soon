#ifndef PLOT_MANAGER_HPP
#define PLOT_MANAGER_HPP

#include <vector>

template<typename LayoutT> requires SUPPORT_PACKAGE(GraphicPositionExtentPackage) || SUPPORT_PACKAGE(GraphicShiftPackage)
class PlotManager : public IgraphicLayout<LayoutT> {
    struct PlotFileGroup {
        std::string name;
        u32 first_plot;
        u32 plot_count;
        f64 min_x;
        f64 max_x;
        f64 min_y;
        f64 max_y;
    };

    std::string                                        _element_title;
    std::deque<PlotBox<GraphicShiftPackage>*>          _plot_boxes;
    std::deque<TextBox<GraphicPositionExtentPackage>*> _text_boxes;
    std::deque<PlotFileGroup>                          _file_groups;
    std::deque<TextBox<GraphicPositionExtentPackage>*> _file_tabs;
    MathVisualFeatures                                 _math_visual_features;
    u32                                                _active_plot_index;
    u32                                                _active_file_index = 0;
    HWND                                               _h_wnd = nullptr;
    bool                                               _has_active_plot = false;

    const PlotFileGroup& get_active_file() const {
        return _file_groups[_active_file_index];
    }

    u32 get_selected_plot() const {
        const auto& file = get_active_file();
        return _has_active_plot && _active_plot_index >= file.first_plot &&
               _active_plot_index < file.first_plot + file.plot_count
            ? _active_plot_index
            : file.first_plot;
    }

    void refresh_layout(HWND h_wnd) {
        RECT rect = {};
        GetClientRect(h_wnd, &rect);
        init_runtime(h_wnd, WindowExtentPackage {
            .width = sc<u32>(rect.right - rect.left),
            .height = sc<u32>(rect.bottom - rect.top)
        });
    }

public:
    constexpr PlotManager(const LayoutT& layout,
                          const std::string& element_title,
                          MathVisualFeatures math_visual_features = MathVisualFeatures {},
                          COLORREF color = RGB(0, 0, 0)) : IgraphicLayout<LayoutT>(layout, color), 
                                                           _element_title(element_title),
                                                           _math_visual_features(math_visual_features),
                                                           _active_plot_index(0) {}

    PlotManager<LayoutT>* add_plot_file(Window, HWND, const std::string&,
                                        std::deque<PlotData>&, COLORREF);

    void set_active_plot(u32 index, HWND h_wnd) {
        if (!_file_groups.empty()) {
            const auto& file = get_active_file();
            if (index < file.first_plot || index >= file.first_plot + file.plot_count) return;
            _active_plot_index = index;
            _has_active_plot = true;
            this->_update = true;
            refresh_layout(h_wnd);
        }
    }

    void set_active_file(u32 index, HWND h_wnd) {
        if (index >= _file_groups.size()) return;
        _active_file_index = index;
        _active_plot_index = _file_groups[index].first_plot;
        _has_active_plot = false;
        this->_update = true;
        refresh_layout(h_wnd);
    }

    void clear_active_plot() {
        _has_active_plot = false;
        this->_update = true;
        if (_h_wnd) refresh_layout(_h_wnd);
    }

    void show_plot_info(HWND h_wnd) const {
        std::string info;
        for (u32 i = 0; i < _text_boxes.size(); ++i) {
            info += _text_boxes[i]->get_text() + ": " +
                    std::to_string(_plot_boxes[i]->get_point_count()) + "\r\n";
        }
        MessageBoxA(h_wnd, info.c_str(), "Количество точек", MB_OK | MB_ICONINFORMATION);
    }

    void save_plot(HWND h_wnd, u32 index) const {
        if (index >= _plot_boxes.size()) return;

        wchar_t file_path[MAX_PATH] = {};
        OPENFILENAMEW dialog = {};
        dialog.lStructSize = sizeof(dialog);
        dialog.hwndOwner = h_wnd;
        dialog.lpstrFilter = L"Текстовые файлы (*.txt)\0*.txt\0Все файлы (*.*)\0*.*\0";
        dialog.lpstrFile = file_path;
        dialog.nMaxFile = MAX_PATH;
        dialog.lpstrDefExt = L"txt";
        dialog.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;
        if (!GetSaveFileNameW(&dialog)) return;

        const auto data = _plot_boxes[index]->get_data();
        std::ofstream file { std::filesystem::path(file_path) };
        if (!file.is_open()) {
            MessageBoxA(h_wnd, "Не удалось открыть файл для записи.", "Ошибка сохранения", MB_OK | MB_ICONERROR);
            return;
        }
        for (u32 point = 0; point < data.num_points; ++point) {
            file << data.points[point].x << ' ' << data.points[point].y << '\n';
        }
    }

    void init_runtime(HWND h_wnd, const WindowExtentPackage& window_extent) override {
        if (_file_groups.empty()) return;
        _h_wnd = h_wnd;

        HDC h_dc = GetDC(h_wnd);
        const auto& position_extent = this->template get_position_extent<GraphicPositionExtentPackage>(window_extent);
        const auto& file = get_active_file();
        u32 plot_tab_height = 0;
        u32 file_tab_height = 0;
        std::vector<SIZE> plot_tab_sizes(file.plot_count);
        std::vector<SIZE> file_tab_sizes(_file_tabs.size());

        for (u32 i = 0; i < file.plot_count; ++i) {
            auto* tab = _text_boxes[file.first_plot + i];
            tab->init_runtime(h_wnd, window_extent);
            GetTextExtentPoint32A(h_dc, tab->get_text().c_str(), sc<int>(tab->get_text().size()),
                                 &plot_tab_sizes[i]);
            plot_tab_height = std::max(plot_tab_height, sc<u32>(plot_tab_sizes[i].cy));
        }
        for (u32 i = 0; i < _file_tabs.size(); ++i) {
            GetTextExtentPoint32A(h_dc, _file_tabs[i]->get_text().c_str(),
                                 sc<int>(_file_tabs[i]->get_text().size()), &file_tab_sizes[i]);
            file_tab_height = std::max(file_tab_height, sc<u32>(file_tab_sizes[i].cy));
        }

        u32 file_tab_x = position_extent.pos_x;
        const u32 file_tab_y = position_extent.pos_y + position_extent.height - file_tab_height - 2;
        for (u32 i = 0; i < _file_tabs.size(); ++i) {
            const u32 width = sc<u32>(file_tab_sizes[i].cx) + 12;
            _file_tabs[i]->set_layout(GraphicPositionExtentPackage {
                .pos_x = file_tab_x,
                .pos_y = file_tab_y,
                .width = width,
                .height = file_tab_height
            }, window_extent);
            file_tab_x += width + 2;
        }

        u32 plot_tab_x = position_extent.pos_x;
        const u32 plot_tab_y = file_tab_y - plot_tab_height - 2;
        for (u32 i = 0; i < file.plot_count; ++i) {
            const u32 width = sc<u32>(plot_tab_sizes[i].cx) + 12;
            _text_boxes[file.first_plot + i]->set_layout(GraphicPositionExtentPackage {
                .pos_x = plot_tab_x,
                .pos_y = plot_tab_y,
                .width = width,
                .height = plot_tab_height
            }, window_extent);
            plot_tab_x += width + 2;
        }

        const auto& shift = this->template get_position_extent<GraphicShiftPackage>(window_extent);
        const u32 tab_height = plot_tab_height + file_tab_height + 8;
        const GraphicShiftPackage base_layout {
            .left_border_shift = shift.left_border_shift,
            .right_border_shift = shift.right_border_shift,
            .top_border_shift = shift.top_border_shift,
            .bottom_border_shift = shift.bottom_border_shift + tab_height
        };
        i32 max_name_height = 0;
        i32 max_x_label_height = 0;
        for (u32 i = 0; i < file.plot_count; ++i) {
            auto* plot_box = _plot_boxes[file.first_plot + i];
            plot_box->set_layout(base_layout, window_extent);
            plot_box->init_runtime(h_wnd, window_extent);
            max_name_height = std::max(max_name_height, plot_box->get_name_height());
            max_x_label_height = std::max(max_x_label_height, plot_box->get_marks_width().y);
        }

        const u32 plot_height = window_extent.height > base_layout.top_border_shift +
                base_layout.bottom_border_shift + sc<u32>(max_name_height + max_x_label_height)
            ? window_extent.height - base_layout.top_border_shift - base_layout.bottom_border_shift -
                  sc<u32>(max_name_height + max_x_label_height)
            : 1;
        const u32 selected_plot = get_selected_plot();
        const GraphicPositionExtentPackage plot_area {
            .pos_x = base_layout.left_border_shift,
            .pos_y = base_layout.top_border_shift + sc<u32>(max_name_height),
            .width = window_extent.width - base_layout.left_border_shift - base_layout.right_border_shift,
            .height = plot_height
        };
        const i32 y_label_width = _plot_boxes[selected_plot]->measure_y_axis(h_dc, plot_area);
        const GraphicShiftPackage plot_layout {
            .left_border_shift = base_layout.left_border_shift,
            .right_border_shift = base_layout.right_border_shift + sc<u32>(y_label_width),
            .top_border_shift = base_layout.top_border_shift + sc<u32>(max_name_height),
            .bottom_border_shift = base_layout.bottom_border_shift + sc<u32>(max_x_label_height)
        };
        for (u32 i = 0; i < file.plot_count; ++i) {
            _plot_boxes[file.first_plot + i]->set_plot_area(plot_layout, window_extent);
        }

        ReleaseDC(h_wnd, h_dc);
    }   

    void send_message(Point<u32> mouse_position, Message message, const WindowExtentPackage& window_extent) override {
        const auto& position_extent = this->template get_position_extent<GraphicPositionExtentPackage>(window_extent);

        if ((mouse_position.x < position_extent.pos_x || mouse_position.x >= position_extent.pos_x + position_extent.width ||
             mouse_position.y < position_extent.pos_y || mouse_position.y >= position_extent.pos_y + position_extent.height) && 
            (mouse_position.x != UINT32_MAX && mouse_position.y != UINT32_MAX)) return;
        

        if (_file_groups.empty()) return;

        const auto& file = get_active_file();
        switch (message.message_id) {
            case MESSAGE_ID_UPDATE:
                for (u32 i = 0; i < file.plot_count; ++i) {
                    _plot_boxes[file.first_plot + i]->send_message(mouse_position, message, window_extent);
                    _text_boxes[file.first_plot + i]->send_message(mouse_position, message, window_extent);
                }
                for (auto* file_tab : _file_tabs) {
                    file_tab->send_message(mouse_position, message, window_extent);
                }
                if (_h_wnd) refresh_layout(_h_wnd);
                this->_update = true;
                return;

            case MESSAGE_ID_CLICK: {
                _plot_boxes[get_selected_plot()]->send_message(mouse_position, message, window_extent);
                const auto& data = *reinterpret_cast<ClickMessagePackage*>(message.message_data);

                if (data.key == MK_RBUTTON) {
                    for (u32 i = 0; i < file.plot_count; ++i) {
                        _text_boxes[file.first_plot + i]->send_message(mouse_position, message, window_extent);
                    }
                    return;
                }
                if (data.key != MK_LBUTTON) return;

                for (auto* file_tab : _file_tabs) {
                    if (file_tab->contains(mouse_position, window_extent)) {
                        file_tab->send_message(mouse_position, message, window_extent);
                        return;
                    }
                }

                bool clicked_plot_tab = false;
                for (u32 i = 0; i < file.plot_count; ++i) {
                    auto* plot_tab = _text_boxes[file.first_plot + i];
                    clicked_plot_tab = clicked_plot_tab || plot_tab->contains(mouse_position, window_extent);
                    plot_tab->send_message(mouse_position, message, window_extent);
                }
                if (!clicked_plot_tab) clear_active_plot();
                return;
            }

            case MESSAGE_ID_ZOOM:
                for (u32 i = 0; i < file.plot_count; ++i) {
                    _plot_boxes[file.first_plot + i]->send_message(mouse_position, message, window_extent);
                }
                if (_h_wnd) refresh_layout(_h_wnd);
                return;
        }
    }

    void draw(HDC h_dc, const WindowExtentPackage& actual_paint_window_extent) override {
        if (_file_groups.empty()) return;

        HPEN old_pen;
        const auto& file = get_active_file();
        const auto& position_extent = this->template get_position_extent<GraphicPositionExtentPackage>(actual_paint_window_extent);
        const u32 selected_plot = get_selected_plot();

        for (u32 i = 0; i < file.plot_count; ++i) {
            const u32 plot_index = file.first_plot + i;
            _plot_boxes[plot_index]->set_dashed(plot_index != selected_plot);
        }

        _plot_boxes[file.first_plot]->draw_background_and_grid(h_dc, actual_paint_window_extent);
        for (u32 i = 0; i < file.plot_count; ++i) {
            const u32 plot_index = file.first_plot + i;
            if (plot_index != selected_plot) {
                _plot_boxes[plot_index]->draw_plot(h_dc, actual_paint_window_extent);
            }
        }
        _plot_boxes[selected_plot]->draw_plot(h_dc, actual_paint_window_extent);
        _plot_boxes[selected_plot]->draw_annotations(h_dc, actual_paint_window_extent);
        for (u32 i = 0; i < file.plot_count; ++i) {
            const u32 plot_index = file.first_plot + i;
            if (plot_index != selected_plot) {
                _plot_boxes[plot_index]->draw_extrema_labels(h_dc, actual_paint_window_extent);
            }
        }

        for (u32 i = 0; i < file.plot_count; ++i) {
            _text_boxes[file.first_plot + i]->draw(h_dc, actual_paint_window_extent);
        }
        for (auto* file_tab : _file_tabs) {
            file_tab->draw(h_dc, actual_paint_window_extent);
        }

        const auto selected_data = _plot_boxes[selected_plot]->get_data();
        SIZE name_size;
        GetTextExtentPoint32A(h_dc, selected_data.name.c_str(), sc<int>(selected_data.name.size()), &name_size);
        PaintTools::PaintText(h_dc, selected_data.name,
                              position_extent.pos_x + 0.5f * (position_extent.width - name_size.cx),
                              position_extent.pos_y + 2, RGB(50, 50, 50));

        const auto group_extent = _plot_boxes[file.first_plot]
            ->template get_position_extent<GraphicPositionExtentPackage>(actual_paint_window_extent);
        HPEN group_pen = PaintTools::TakePen(h_dc, this->_color, old_pen);
        PaintTools::PaintRectangle(h_dc, group_extent.pos_x, group_extent.pos_y,
                                         group_extent.pos_x + group_extent.width,
                                         group_extent.pos_y + group_extent.height);
        PaintTools::ResetPen(h_dc, old_pen, group_pen);

        HPEN pen = PaintTools::TakePen(h_dc, this->_color, old_pen);

        PaintTools::PaintRectangle(h_dc, position_extent.pos_x, position_extent.pos_y, 
                                         position_extent.pos_x + position_extent.width, 
                                         position_extent.pos_y + position_extent.height);
        
        PaintTools::ResetPen(h_dc, old_pen, pen);
    }

    ~PlotManager() override {
        for (auto* plot_box : _plot_boxes) {
            delete plot_box;
        }
        for (auto* text_box : _text_boxes) {
            delete text_box;
        }
        for (auto* file_tab : _file_tabs) {
            delete file_tab;
        }
    }

    PlotManager(const PlotManager&&) = delete;
    PlotManager& operator=(const PlotManager&&) = delete;
    PlotManager(const PlotManager&) = delete;
    PlotManager& operator=(const PlotManager&) = delete;
};

#endif // PLOT_MANAGER_HPP