#ifndef PLOT_INFO_HPP
#define PLOT_INFO_HPP

class PlotInfoHotkey : public IhotKey {
    PlotManager<GraphicShiftPackage>* _plot_manager;

public:
    PlotInfoHotkey(PlotManager<GraphicShiftPackage>* plot_manager) : IhotKey('I'), _plot_manager(plot_manager) {}

    void execute(u32 msg, HWND h_wnd, WPARAM w_param, LPARAM) override {
        if (msg == WM_KEYDOWN && w_param == _key) {
            _plot_manager->show_plot_info(h_wnd);
        }
    }
};

#endif // PLOT_INFO_HPP
