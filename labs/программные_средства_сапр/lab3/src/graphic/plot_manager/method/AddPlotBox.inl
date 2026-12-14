#ifndef ADD_PLOT_BOX_INL
#define ADD_PLOT_BOX_INL

template<typename LayoutT> requires SUPPORT_PACKAGE(GraphicPositionExtentPackage) || SUPPORT_PACKAGE(GraphicShiftPackage)
inline PlotManager<LayoutT>* PlotManager<LayoutT>::add_plot_file(Window window,
                                                                 HWND h_wnd,
                                                                 const std::string& file_name,
                                                                 std::deque<PlotData>& plot_data,
                                                                 COLORREF color_background) {
    if (plot_data.empty()) return this;

    PlotFileGroup group {
        .name = file_name,
        .first_plot = sc<u32>(_plot_boxes.size()),
        .plot_count = sc<u32>(plot_data.size()),
        .min_x = 0.0,
        .max_x = 0.0,
        .min_y = 0.0,
        .max_y = 0.0
    };

    bool has_range = false;
    for (const PlotData data : plot_data) {
        const auto values = data->get_data();
        for (u32 i = 0; i < values.num_points; ++i) {
            const f64 x = sc<f64>(values.points[i].x) / values.x_scale;
            const f64 y = sc<f64>(values.points[i].y) / values.y_scale;
            if (!has_range) {
                group.min_x = group.max_x = x;
                group.min_y = group.max_y = y;
                has_range = true;
            } else {
                group.min_x = std::min(group.min_x, x);
                group.max_x = std::max(group.max_x, x);
                group.min_y = std::min(group.min_y, y);
                group.max_y = std::max(group.max_y, y);
            }
        }
    }

    const u32 group_index = sc<u32>(_file_groups.size());
    _file_groups.push_back(group);
    COLORREF first_plot_color = RGB(1, 50, 32);

    while (!plot_data.empty()) {
        const u32 plot_index = sc<u32>(_plot_boxes.size());
        const u32 plot_index_in_file = plot_index - group.first_plot;
        const COLORREF plot_color = (plot_index_in_file == 0)
            ? RGB(1, 50, 32)
            : (plot_index_in_file == 1 ? RGB(0, 0, 255) : RGB(0, 0, 0));
        if (plot_index == group.first_plot) first_plot_color = plot_color;

        const auto data = plot_data.front();
        RECT rect = {};
        GetClientRect(h_wnd, &rect);
        const WindowExtentPackage client_extent {
            .width = sc<u32>(rect.right - rect.left),
            .height = sc<u32>(rect.bottom - rect.top)
        };
        const auto shift_extent = this->template get_position_extent<GraphicShiftPackage>(client_extent);
        auto* plot_box = new PlotBox<GraphicShiftPackage>(
            shift_extent, data, _math_visual_features, color_background, plot_color);
        plot_box->set_shared_data_range(group.min_x, group.max_x, group.min_y, group.max_y);
        _plot_boxes.push_back(plot_box);

        _text_boxes.push_back(new TextBox<GraphicPositionExtentPackage>(
            GraphicPositionExtentPackage { .pos_x = 0, .pos_y = 0, .width = 100, .height = 50 },
            data->get_data().name,
            [this, plot_index, h_wnd]() -> void {
                this->set_active_plot(plot_index, h_wnd);
                InvalidateRect(h_wnd, nullptr, TRUE);
            },
            [this, plot_index, h_wnd]() -> void {
                this->save_plot(h_wnd, plot_index);
            },
            plot_color));
        plot_data.pop_front();
    }

    _file_tabs.push_back(new TextBox<GraphicPositionExtentPackage>(
        GraphicPositionExtentPackage { .pos_x = 0, .pos_y = 0, .width = 100, .height = 50 },
        file_name,
        [this, group_index, h_wnd]() -> void {
            this->set_active_file(group_index, h_wnd);
            InvalidateRect(h_wnd, nullptr, TRUE);
        },
        []() -> void {},
        first_plot_color));

    _active_file_index = group_index;
    _active_plot_index = group.first_plot;
    _has_active_plot = false;

    if (_file_groups.size() == 1) {
        window->add_hotkey(new Zoom(0.1f, this));
    }

    RECT rect = {};
    GetClientRect(h_wnd, &rect);
    this->init_runtime(h_wnd, WindowExtentPackage {
        .width = sc<u32>(rect.right - rect.left),
        .height = sc<u32>(rect.bottom - rect.top)
    });

    return this;
}

#endif // ADD_PLOT_BOX_INL
