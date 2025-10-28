#include "pch.h"
#include "remove_overlap.h"

void remove_overlap::init(py::module_& m)
{
    py::class_< h_python_wrap<techlego::h_remove_overlap>>(m, "remove_overlap")
        .def(py::init())
        .def("set_enable", &h_python_wrap<techlego::h_remove_overlap>::set_enable, py::arg("val"), py::arg("enable") = true)
        .def("set_factor", &h_python_wrap<techlego::h_remove_overlap>::set_factor, py::arg("val"), py::arg("enable") = true)
        .def("set_deep", &h_python_wrap<techlego::h_remove_overlap>::set_deep, py::arg("val"), py::arg("enable") = true);
}
