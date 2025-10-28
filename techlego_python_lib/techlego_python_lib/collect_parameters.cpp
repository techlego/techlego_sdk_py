#include "pch.h"
#include "collect_parameters.h"

void collect_parameters::init(py::module_& m)
{
    py::class_< h_python_wrap<techlego::h_collect_parameters>>(m, "collect_parameters")
        .def(py::init())
        .def("set_h_scan_range", &h_python_wrap<techlego::h_collect_parameters>::set_h_scan_range, py::arg("val"), py::arg("enable") = true)
        .def("set_v_scan_range", &h_python_wrap<techlego::h_collect_parameters>::set_v_scan_range, py::arg("val"), py::arg("enable") = true)
        .def("set_recognition_sense", &h_python_wrap<techlego::h_collect_parameters>::set_recognition_sense, py::arg("val"), py::arg("enable") = true)
        .def("set_gray_noise", &h_python_wrap<techlego::h_collect_parameters>::set_gray_noise, py::arg("val"), py::arg("enable") = true)
        .def("set_bad_points_removal", &h_python_wrap<techlego::h_collect_parameters>::set_bad_points_removal, py::arg("val"), py::arg("enable") = true)
        .def("set_allow_over_exposure", &h_python_wrap<techlego::h_collect_parameters>::set_allow_over_exposure, py::arg("val"), py::arg("enable") = true)
        .def("set_super_bright_scanning", &h_python_wrap<techlego::h_collect_parameters>::set_super_bright_scanning, py::arg("val"), py::arg("enable") = true)
        .def("set_gray_range_min", &h_python_wrap<techlego::h_collect_parameters>::set_gray_range_min, py::arg("val"), py::arg("enable") = true)
        .def("set_gray_range_max", &h_python_wrap<techlego::h_collect_parameters>::set_gray_range_max, py::arg("val"), py::arg("enable") = true)
        .def("set_accuracy_first", &h_python_wrap<techlego::h_collect_parameters>::set_accuracy_first, py::arg("val"), py::arg("enable") = true)
        .def("set_no_raster", &h_python_wrap<techlego::h_collect_parameters>::set_no_raster, py::arg("val"), py::arg("enable") = true)
        .def("set_resolution_level", &h_python_wrap<techlego::h_collect_parameters>::set_resolution_level, py::arg("val"), py::arg("enable") = true)
        .def("set_fast_scan", &h_python_wrap<techlego::h_collect_parameters>::set_fast_scan, py::arg("val"), py::arg("enable") = true);
}
