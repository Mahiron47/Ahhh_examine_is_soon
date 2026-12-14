#ifndef PLOT_BOX_HPP
#define PLOT_BOX_HPP

#include <iomanip>
#include <sstream>
#include <vector>

struct MathVisualFeatures {
    bool is_mark_min_x = false;
    bool is_mark_max_x = false;
};

template<typename LayoutT> requires SUPPORT_PACKAGE(GraphicPositionExtentPackage) || SUPPORT_PACKAGE(GraphicShiftPackage)
class PlotBox : public IgraphicLayout<LayoutT> {
    struct AxisLabel {
        LONG value;
        std::string text;
        i32 position;
        SIZE size;
        i32 start;
        i32 end;
    };

    Grid<LayoutT, CellCountType>* _grid;
    Plot<LayoutT>*                _plot;
    MathVisualFeatures            _math_visual_features;
    i32                           _name_height = 0;
    Point<i32>                    _marks_width { .x = 0, .y = 0 };

    std::string format_x_value(LONG value) const {
        std::ostringstream formatted;
        formatted << std::setprecision(7)
                  << static_cast<double>(value) / _plot->get_data_original().x_scale;
        return formatted.str();
    }

    std::string format_y_value(LONG value) const {
        std::ostringstream formatted;
        formatted << std::setprecision(7)
                  << static_cast<f64>(value) / _plot->get_data_original().y_scale;
        return formatted.str();
    }

    std::vector<AxisLabel> get_x_axis_labels(HDC h_dc, const GraphicPositionExtentPackage& plot_area) const {
        const auto data = _plot->get_data_original();
        std::vector<LONG> values;
        values.reserve(data.num_points);
        for (u32 i = 0; i < data.num_points; ++i) {
            values.push_back(data.points[i].x);
        }
        std::sort(values.begin(), values.end());
        values.erase(std::unique(values.begin(), values.end()), values.end());

        std::vector<AxisLabel> candidates;
        for (const LONG value : values) {
            const f64 actual_value = static_cast<f64>(value) / data.x_scale;
            const i32 position = _plot->map_x_value(actual_value, plot_area);
            if (position < sc<i32>(plot_area.pos_x) ||
                position > sc<i32>(plot_area.pos_x + plot_area.width)) continue;

            const std::string text = format_x_value(value);
            SIZE size;
            GetTextExtentPoint32A(h_dc, text.c_str(), sc<int>(text.size()), &size);
            const i32 start = position - size.cx / 2;
            candidates.push_back(AxisLabel {
                value, text, position, size, start, start + size.cx
            });
        }

        std::vector<AxisLabel> labels;
        for (const auto& candidate : candidates) {
            if (labels.empty() || candidate.start >= labels.back().end + 4) {
                labels.push_back(candidate);
            }
        }
        if (!candidates.empty() &&
            (labels.empty() || labels.back().value != candidates.back().value)) {
            const auto& last = candidates.back();
            while (!labels.empty() && last.start < labels.back().end + 4) {
                labels.pop_back();
            }
            labels.push_back(last);
        }
        return labels;
    }

    std::vector<AxisLabel> get_y_axis_labels(HDC h_dc, const GraphicPositionExtentPackage& plot_area) const {
        const auto data = _plot->get_data_original();
        std::vector<LONG> values;
        values.reserve(data.num_points);
        for (u32 i = 0; i < data.num_points; ++i) {
            values.push_back(data.points[i].y);
        }
        std::sort(values.begin(), values.end());
        values.erase(std::unique(values.begin(), values.end()), values.end());

        std::vector<AxisLabel> candidates;
        for (const LONG value : values) {
            const f64 actual_value = static_cast<f64>(value) / data.y_scale;
            const i32 position = _plot->map_y_value(actual_value, plot_area);
            if (position < sc<i32>(plot_area.pos_y) ||
                position > sc<i32>(plot_area.pos_y + plot_area.height)) continue;

            const std::string text = format_y_value(value);
            SIZE size;
            GetTextExtentPoint32A(h_dc, text.c_str(), sc<int>(text.size()), &size);
            const i32 start = position - size.cy / 2;
            candidates.push_back(AxisLabel {
                value, text, position, size, start, start + size.cy
            });
        }
        std::sort(candidates.begin(), candidates.end(),
                  [](const AxisLabel& left, const AxisLabel& right) {
                      return left.position < right.position;
                  });

        std::vector<AxisLabel> labels;
        for (const auto& candidate : candidates) {
            if (labels.empty() || candidate.start >= labels.back().end + 4) {
                labels.push_back(candidate);
            }
        }
        if (!candidates.empty() &&
            (labels.empty() || labels.back().value != candidates.back().value)) {
            const auto& last = candidates.back();
            while (!labels.empty() && last.start < labels.back().end + 4) {
                labels.pop_back();
            }
            labels.push_back(last);
        }
        return labels;
    }

    void draw_marks(HDC h_dc, const GraphicPositionExtentPackage& plot_area) {
        u32 line_width = 1;
        u32 line_lenght = 3;
        const i32 x_axis_y = sc<i32>(plot_area.pos_y + plot_area.height);
        const i32 y_axis_x = sc<i32>(plot_area.pos_x + plot_area.width);

        for (const auto& label : get_x_axis_labels(h_dc, plot_area)) {
            PaintTools::PaintFilledRectangle(h_dc, label.position + line_width, x_axis_y + line_lenght,
                                                   label.position - line_width, x_axis_y - line_lenght);
            PaintTools::PaintText(h_dc, label.text, label.start, x_axis_y + 4, RGB(50, 50, 50));
        }

        for (const auto& label : get_y_axis_labels(h_dc, plot_area)) {
            PaintTools::PaintFilledRectangle(h_dc, y_axis_x + line_lenght, label.position + line_width,
                                                   y_axis_x - line_lenght, label.position - line_width);
            PaintTools::PaintText(h_dc, label.text, y_axis_x + 4, label.start, RGB(50, 50, 50));
        }
    }

    void draw_extrema_labels(HDC h_dc) {
        const POINT* __restrict points            = _plot->get_data_original().points;
        const POINT* __restrict normalised_points = _plot->get_data_normalised().points;

        if (_math_visual_features.is_mark_min_x) {
            POINT min_point = points[0];
            for (u32 i = 1; i < _plot->get_data_original().num_points; ++i) {
                if (points[i].x < min_point.x) min_point = points[i];
            }

            const std::string label = format_x_value(min_point.x);
            SIZE ts;
            GetTextExtentPoint32A(h_dc, label.c_str(), sc<int>(label.size()), &ts);

            for (u32 i = 0; i < _plot->get_data_original().num_points; ++i) {
                if (points[i].x != min_point.x) continue;

                PaintTools::PaintText(h_dc, label, normalised_points[i].x - 0.5f * ts.cx, normalised_points[i].y - ts.cy - 5, RGB(50, 50, 50));
        }   }
        if (_math_visual_features.is_mark_max_x) {
            POINT max_point = points[0];
            for (u32 i = 1; i < _plot->get_data_original().num_points; ++i) {
                if (points[i].x > max_point.x) max_point = points[i];
            }

            const std::string label = format_x_value(max_point.x);
            SIZE ts;
            GetTextExtentPoint32A(h_dc, label.c_str(), sc<int>(label.size()), &ts);

            for (u32 i = 0; i < _plot->get_data_original().num_points; ++i) {
                if (points[i].x != max_point.x) continue;

                PaintTools::PaintText(h_dc, label, normalised_points[i].x - 0.5f * ts.cx, normalised_points[i].y - ts.cy - 5, RGB(50, 50, 50));
    }   }   }

    void draw_math_marks(HDC h_dc) {
        const POINT* __restrict normalised_points = _plot->get_data_normalised().points;

        for (u32 i = 0; i < _plot->get_data_original().num_points; ++i) {
            PaintTools::PaintCross(h_dc, normalised_points[i].x, normalised_points[i].y, 5);
        }

        draw_extrema_labels(h_dc);
    }

public:
    constexpr PlotBox(const LayoutT& layout,
                      PlotData plot_data,
                      MathVisualFeatures math_visual_features = MathVisualFeatures {},
                      COLORREF color_background = RGB(255, 255, 255),
                      COLORREF color_plot = RGB(0, 0, 0)) : IgraphicLayout<LayoutT>(layout, color_background),
                                                            _math_visual_features(math_visual_features) {
        this->_grid = new Grid(layout, CellCountType {
            .cell_count = 10
        }, false, RGB(0, 0, 0), new LineGrid(3));
        this->_plot = new Plot(layout, plot_data, Point<f32> {
            .x = 0.05f,
            .y = 0.05f
        }, color_plot);
    }

    void set_dashed(bool dashed) noexcept {
        _plot->set_dashed(dashed);
    }

    u32 get_point_count() const noexcept {
        return _plot->get_data_original().num_points;
    }

    PlotDataPack get_data() const noexcept {
        return _plot->get_data_original();
    }

    Point<i32> get_marks_width() const noexcept {
        return _marks_width;
    }

    void set_shared_data_range(f64 min_x, f64 max_x, f64 min_y, f64 max_y) noexcept {
        _plot->set_shared_data_range(min_x, max_x, min_y, max_y);
    }

    i32 measure_y_axis(HDC h_dc, const GraphicPositionExtentPackage& plot_area) {
        i32 max_label_width = 0;
        for (const auto& label : get_y_axis_labels(h_dc, plot_area)) {
            max_label_width = std::max(max_label_width, sc<i32>(label.size.cx));
        }
        _marks_width.x = max_label_width + 10;
        return _marks_width.x;
    }

    void set_plot_area(const GraphicShiftPackage& layout, const WindowExtentPackage& window_extent) {
        _grid->set_layout(layout, window_extent);
        _plot->set_layout(layout, window_extent);
    }

    i32 get_name_height() const noexcept {
        return _name_height;
    }

    void init_runtime(HWND h_wnd, const WindowExtentPackage& window_extent) override {
        HDC h_dc;

        const auto& plot_data = _plot->get_data_original();
        const auto& shifts = this->template get_position_extent<GraphicShiftPackage>(window_extent);
        
        h_dc = GetDC(h_wnd);

        SIZE ts_name;

        Point<SIZE> ts = Point<SIZE> {
            .x = SIZE {
                .cx = 0,
                .cy = 0
            },
            .y = SIZE {
                .cx = 0,
                .cy = 0
            }
        };

        GetTextExtentPoint32A(h_dc, plot_data.name.c_str(), sc<int>(plot_data.name.size()), &ts_name);
        const std::string first_x_label = format_x_value(plot_data.points[0].x);
        const std::string first_y_label = format_y_value(plot_data.points[0].y);
        GetTextExtentPoint32A(h_dc, first_x_label.c_str(), sc<int>(first_x_label.size()), &ts.x);
        GetTextExtentPoint32A(h_dc, first_y_label.c_str(), sc<int>(first_y_label.size()), &ts.y);
        
        Point<u32> max_lenght = Point<u32> {
            .x = sc<u32>(ts.y.cx),
            .y = sc<u32>(ts.x.cy)
        };

        for (u32 i = 1; i < plot_data.num_points; ++i) {
            const std::string x_label = format_x_value(plot_data.points[i].x);
            const std::string y_label = format_y_value(plot_data.points[i].y);
            GetTextExtentPoint32A(h_dc, x_label.c_str(), sc<int>(x_label.size()), &ts.x);
            GetTextExtentPoint32A(h_dc, y_label.c_str(), sc<int>(y_label.size()), &ts.y);
            
            max_lenght = Point<u32> {
                .x = std::max(max_lenght.x, sc<u32>(ts.y.cx)),
                .y = std::max(max_lenght.y, sc<u32>(ts.x.cy))
            };
        }

        ReleaseDC(h_wnd, h_dc);

        _name_height = ts_name.cy + 6;
        _marks_width = Point<i32> {
            .x = sc<i32>(max_lenght.x) + 10,
            .y = sc<i32>(max_lenght.y) + 10
        };

        const GraphicShiftPackage plot_layout {
            .left_border_shift = shifts.left_border_shift,
            .right_border_shift = shifts.right_border_shift + _marks_width.x,
            .top_border_shift = shifts.top_border_shift + _name_height,
            .bottom_border_shift = shifts.bottom_border_shift + _marks_width.y
        };
        _grid->set_layout(plot_layout, window_extent);
        _plot->set_layout(plot_layout, window_extent);

        _grid->init_runtime(h_wnd, window_extent);
        _plot->init_runtime(h_wnd, window_extent);
    }

    void send_message(Point<u32> mouse_pos, Message msg, const WindowExtentPackage& window_extent) override {
        _plot->send_message(mouse_pos, msg, window_extent);

        const auto& position_extent = this->template get_position_extent<GraphicPositionExtentPackage>(window_extent);

        if ((mouse_pos.x < position_extent.pos_x || mouse_pos.x > position_extent.pos_x + position_extent.width ||
             mouse_pos.y < position_extent.pos_y || mouse_pos.y > position_extent.pos_y + position_extent.height) && 
            (mouse_pos.x != UINT32_MAX && mouse_pos.y != UINT32_MAX)) return;

        switch (msg.message_id) {
        case MESSAGE_ID_UPDATE:
            this->_update = true;   
            break;
        case MESSAGE_ID_CLICK:
            break;
        case MESSAGE_ID_ZOOM:
            break;
        }
    }

    void draw_background(HDC h_dc, const WindowExtentPackage& actual_paint_window_extent) {
        const auto& position_extent = this->template get_position_extent<GraphicPositionExtentPackage>(actual_paint_window_extent);

        HPEN old_pen;
        HPEN pen = PaintTools::TakePen(h_dc, this->_color, old_pen);
        HBRUSH old_brush;
        HBRUSH brush = PaintTools::TakeBrush(h_dc, this->_color, old_brush);

        PaintTools::PaintFilledRectangle(h_dc, position_extent.pos_x, position_extent.pos_y, 
                                               position_extent.pos_x + position_extent.width, 
                                               position_extent.pos_y + position_extent.height);

        PaintTools::ResetBrush(h_dc, old_brush, brush);
        PaintTools::ResetPen(h_dc, old_pen, pen);
    }

    void draw_grid(HDC h_dc, const WindowExtentPackage& actual_paint_window_extent) {
        _grid->draw(h_dc, actual_paint_window_extent);
    }

    void draw_background_and_grid(HDC h_dc, const WindowExtentPackage& actual_paint_window_extent) {
        draw_background(h_dc, actual_paint_window_extent);
        draw_grid(h_dc, actual_paint_window_extent);
    }

    void draw_annotations(HDC h_dc, const WindowExtentPackage& actual_paint_window_extent) {
        const auto& position_extent = this->template get_position_extent<GraphicPositionExtentPackage>(actual_paint_window_extent);
        const auto& plot_area = _plot->template get_position_extent<GraphicPositionExtentPackage>(actual_paint_window_extent);

        HPEN old_pen;
        HPEN pen = PaintTools::TakePen(h_dc, RGB(0, 0, 0), old_pen);
        HBRUSH old_brush;
        HBRUSH brush = PaintTools::TakeBrush(h_dc, RGB(0, 0, 0), old_brush);

        int save_dc = SaveDC(h_dc);
        IntersectClipRect(h_dc, plot_area.pos_x, plot_area.pos_y,
                                plot_area.pos_x + plot_area.width,
                                plot_area.pos_y + plot_area.height);
        this->draw_math_marks(h_dc);
        RestoreDC(h_dc, save_dc);

        save_dc = SaveDC(h_dc);
        IntersectClipRect(h_dc, position_extent.pos_x, plot_area.pos_y,
                                position_extent.pos_x + position_extent.width,
                                position_extent.pos_y + position_extent.height);
        this->draw_marks(h_dc, plot_area);
        RestoreDC(h_dc, save_dc);

        PaintTools::ResetBrush(h_dc, old_brush, brush);
        PaintTools::ResetPen(h_dc, old_pen, pen);
    }

    void draw_extrema_labels(HDC h_dc, const WindowExtentPackage& actual_paint_window_extent) {
        const auto& plot_area = _plot->template get_position_extent<GraphicPositionExtentPackage>(actual_paint_window_extent);

        HPEN old_pen;
        HPEN pen = PaintTools::TakePen(h_dc, RGB(0, 0, 0), old_pen);
        int save_dc = SaveDC(h_dc);
        IntersectClipRect(h_dc, plot_area.pos_x, plot_area.pos_y,
                                plot_area.pos_x + plot_area.width,
                                plot_area.pos_y + plot_area.height);
        draw_extrema_labels(h_dc);
        RestoreDC(h_dc, save_dc);
        PaintTools::ResetPen(h_dc, old_pen, pen);
    }

    void draw(HDC h_dc, const WindowExtentPackage& actual_paint_window_extent) override {
        draw_background_and_grid(h_dc, actual_paint_window_extent);
        _plot->draw(h_dc, actual_paint_window_extent);
        draw_annotations(h_dc, actual_paint_window_extent);
    }

    void draw_plot(HDC h_dc, const WindowExtentPackage& actual_paint_window_extent) {
        _plot->draw(h_dc, actual_paint_window_extent);
    }

   ~PlotBox() {
        if (_grid) delete _grid;
        if (_plot) delete _plot;
    }

    PlotBox(const PlotBox&&) = delete;
    PlotBox& operator=(const PlotBox&&) = delete;
    PlotBox(const PlotBox&) = delete;
    PlotBox& operator=(const PlotBox&) = delete;
};

#endif // PLOT_BOX_HPP