#include "pch.h"
#include "feature_align_correct_parameters.h"

void feature_align_correct_parameters::init(py::module_& m)
{

    py::class_< h_python_wrap<techlego::h_feature_align_correct_parameters>>(m, "feature_align_correct_parameters")
        .def(py::init())
        .def("set_enable", &h_python_wrap<techlego::h_feature_align_correct_parameters>::set_enable, "val"_a, "enable"_a = true)
        .def("set_min_connection", &h_python_wrap<techlego::h_feature_align_correct_parameters>::set_min_connection, "val"_a, "enable"_a = true)
        .def("set_max_connection", &h_python_wrap<techlego::h_feature_align_correct_parameters>::set_max_connection, "val"_a, "enable"_a = true)
        .def("set_iterations", &h_python_wrap<techlego::h_feature_align_correct_parameters>::set_iterations, "val"_a, "enable"_a = true)
        .def("set_sample_moving", &h_python_wrap<techlego::h_feature_align_correct_parameters>::set_sample_moving, "val"_a, "enable"_a = true)
        .def("set_sample_count", &h_python_wrap<techlego::h_feature_align_correct_parameters>::set_sample_count, "val"_a, "enable"_a = true)
        .def("set_project_dist", &h_python_wrap<techlego::h_feature_align_correct_parameters>::set_project_dist, "val"_a, "enable"_a = true);
}
