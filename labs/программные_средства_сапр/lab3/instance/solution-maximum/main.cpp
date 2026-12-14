#include "app/app.hpp"

int WINAPI WinMain(HINSTANCE h_instance, HINSTANCE, LPSTR, int n_cmd_show) {
    FileHandler file_handler = FileHandler_T::init(std::filesystem::current_path().parent_path().parent_path().parent_path() / L"labs" 
                                                   / L"программные_средства_сапр" / L"lab3" / L"instance" / L"solution-maximum" / L"simple");
    
    auto* plot_manager = new PlotManager(GraphicShiftPackage {
        .left_border_shift = 20,
        .right_border_shift = 20,
        .top_border_shift = 20,
        .bottom_border_shift = 20
    }, "Plot Manager", MathVisualFeatures {
        .is_mark_min_x = true,
        .is_mark_max_x = true
    }, RGB(0, 0, 0));

    Window window = Window_T::init(h_instance, 
                                   new InitMainWindow(n_cmd_show, RGB(0, 0, 0),
                                                      new FilePicker(file_handler, VK_INSERT),
                                                      new Grid(GraphicShiftPackage {
                                                          .left_border_shift = 20,
                                                          .right_border_shift = 20,
                                                          .top_border_shift = 20,
                                                          .bottom_border_shift = 20
                                                      }, CellCountType { 
                                                          .cell_count = 10 
                                                      }, RGB(187, 187, 187), true, new LineGrid(3)),
                                                      plot_manager,
                                                      new Click(MK_LBUTTON, plot_manager),
                                                      new Click(MK_RBUTTON, plot_manager),
                                                      new PlotInfoHotkey(plot_manager)));

    window->execute_window([file_handler, window, plot_manager](HWND h_wnd, const MSG& msg) -> void {
        if (msg.hwnd != h_wnd) return;

        switch (msg.message) {
        case WM_APP | APP_FILE_PICKER: {
            if (!file_handler->get_plot_data().empty()) {
                plot_manager->add_plot_file(window, h_wnd, file_handler->get_loaded_file_name(),
                                            file_handler->get_plot_data(), RGB(187, 187, 187));
            }

            InvalidateRect(h_wnd, NULL, TRUE);
            break;
        }   }
    });

    Window_T::destroy(window);
    FileHandler_T::destroy(file_handler);
 
    return 0;
}