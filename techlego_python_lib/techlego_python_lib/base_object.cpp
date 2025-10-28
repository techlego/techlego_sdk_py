#include "pch.h"
#include "base_object.h"

void base_object::init(py::module_& m)
{
    py::class_<h_python_wrap<techlego::h_base_object>>(m, "base_object")
        .def(py::init())
        .def("get_name", &h_python_wrap<techlego::h_base_object>::get_name, (const char*)u8R"(得到对象的名称)")
        .def("set_name", &h_python_wrap<techlego::h_base_object>::set_name, "name"_a, (const char*)u8R"(设置对象的名称,用于标识,避免混乱和辅助调试)")
        .def("dynamic_cast_to_h_coordinate", &h_python_wrap<techlego::h_base_object>::dynamic_cast_to_h_coordinate, (const char*)u8R"(类型转换为h_coordinate*,相当于dynamic_cast到继承类)")
        .def("dynamic_cast_to_h_pt_cloud", &h_python_wrap<techlego::h_base_object>::dynamic_cast_to_h_pt_cloud, (const char*)u8R"(类型转换为h_pt_cloud*,相当于dynamic_cast到继承类)");

}
