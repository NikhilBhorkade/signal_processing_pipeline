#include <pybind11/pybind11.h>

#include "filters/moving_average.hpp"
#include "filters/low_pass.hpp"
#include "filters/median_filter.hpp"

namespace py = pybind11;

using namespace signal_processing;

PYBIND11_MODULE(signal_processing_cpp, m)
{
    m.doc() = "Signal Processing Library";

    py::class_<MovingAverage<float>>(m, "MovingAverage")
        .def(py::init<std::size_t>())
        .def("update", &MovingAverage<float>::update)
        .def("reset", &MovingAverage<float>::reset);

    py::class_<LowPass<float>>(m, "LowPass")
        .def(py::init<double>())
        .def("update", &LowPass<float>::update)
        .def("reset", &LowPass<float>::reset);

    py::class_<MedianFilter<float>>(m, "MedianFilter")
        .def(py::init<std::size_t>())
        .def("update", &MedianFilter<float>::update)
        .def("reset", &MedianFilter<float>::reset);
}