#ifndef PLOT_DATA_HPP
#define PLOT_DATA_HPP

struct PlotDataPack {
    std::string name;
    POINT*  points;
    u32 num_points;
    double x_scale;
    double y_scale;
};

#define PlotData PlotData_T*

class PlotData_T {
    std::string _name;
    POINT*  _points;
    u32 _num_points;
    double _x_scale;
    double _y_scale;

    PlotData_T(std::string name, 
             POINT* points, 
             u32 num_points,
             double x_scale,
             double y_scale) : _name(name),
                               _points(points),
                               _num_points(num_points),
                               _x_scale(x_scale),
                               _y_scale(y_scale) {}

public:
    static PlotData init(PlotData instance);
    static PlotData init(std::string name, POINT* points, u32 num_points,
                         double x_scale = 1000000.0, double y_scale = 1000000.0);
    static void destroy(PlotData instance);

    constexpr PlotDataPack get_data() const noexcept {
        return PlotDataPack { 
            _name, _points, _num_points, _x_scale, _y_scale
        };
    }

    ~PlotData_T() {
        if (_points) delete[] _points;
    }
    /*PlotData_T(PlotData_T&& other) noexcept : _name(std::move(other._name)),
                                              _points(other._points),
                                              _num_points(other._num_points) {
        other._points = nullptr;
        other._num_points = 0;
    }
    PlotData_T& operator=(PlotData_T&& other) noexcept {
        if (this == &other) return *this;

        if (_points) delete[] _points;

        this->_name = std::move(other._name);
        this->_points = other._points;
        this->_num_points = other._num_points;

        other._points = nullptr;
        other._num_points = 0;

        return *this;
    }*/
    PlotData_T(const PlotData_T& other) : _name(std::string(other._name)),
                                          _points(new POINT[other._num_points]),
                                          _num_points(other._num_points),
                                          _x_scale(other._x_scale),
                                          _y_scale(other._y_scale) {
        for (u32 i = 0; i < _num_points; ++i) {
            _points[i] = other._points[i];
        }
    }
    /*PlotData_T& operator=(const PlotData_T& other) {
        if (this == &other) return *this;
        
        this->_name = std::string(other._name);
        this->_num_points = other._num_points;
        
        if (_points) delete[] _points;
        
        this->_points = new POINT[other._num_points];
        
        for (u32 i = 0; i < this->_num_points; ++i) {
            this->_points[i] = other._points[i];
        }

        return *this;
    };*/
    PlotData_T(PlotData_T&&) = delete;
    PlotData_T& operator=(PlotData_T&&) = delete;
    PlotData_T& operator=(const PlotData_T&) = delete;
};
    
inline PlotData PlotData_T::init(PlotData instance) {
    return new PlotData_T(*instance);
}

inline PlotData PlotData_T::init(std::string name, POINT* points, u32 num_points, double x_scale, double y_scale) {
    return new PlotData_T(name, points, num_points, x_scale, y_scale);
}

inline void PlotData_T::destroy(PlotData instance) {
    delete instance;
}

#endif // PLOT_DATA_HPP