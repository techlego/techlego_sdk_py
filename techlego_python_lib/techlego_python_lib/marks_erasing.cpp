#include "pch.h"
#include "marks_erasing.h"
void marks_erasing::init(py::module_& m)
{
    py::class_< h_python_wrap<techlego::h_marks_erasing>>(m, "marks_erasing")
        .def(py::init())
        .def("set_enable", &h_python_wrap<techlego::h_marks_erasing>::set_enable, "enabled"_a, (const char*)u8R"(表示是否激活)")
        .def("set_factor", &h_python_wrap<techlego::h_marks_erasing>::set_factor, "factor"_a, (const char*)u8R"(表示系数)")
        .def("set_depth", &h_python_wrap<techlego::h_marks_erasing>::set_depth, "depth"_a, (const char*)u8R"(表示深度)")
        .def("set_min_diameter", &h_python_wrap<techlego::h_marks_erasing>::set_min_diameter, "min_diameter"_a, (const char*)u8R"(表示最小直径)")
        .def("set_max_diameter", &h_python_wrap<techlego::h_marks_erasing>::set_max_diameter, "max_diameter"_a, (const char*)u8R"(表示最大直径)");
}
