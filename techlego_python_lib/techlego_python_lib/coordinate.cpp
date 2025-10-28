#include "pch.h"
#include "coordinate.h"

void coordinate::init(py::module_& m)
{
    py::class_<h_python_wrap<techlego::h_coordinate>>(m, "coordinate")
        .def(py::init())
        .def("get_pose", &h_python_wrap<techlego::h_coordinate>::get_pose, (const char*)u8R"(得到坐标系位姿)")
        .def("set_pose", &h_python_wrap<techlego::h_coordinate>::set_pose, "pose"_a, (const char*)u8R"(设置坐标系位姿)")
        .def("compute_moving_pose", &h_python_wrap<techlego::h_coordinate>::compute_moving_pose, "dest"_a, "moving_pose"_a, (const char*)u8R"(得到移动位姿,使得当前坐标系(this)与dest目标坐标系重合)")
        .def("cast_to_h_base_object", &h_python_wrap<techlego::h_coordinate>::cast_to_h_base_object, (const char*)u8R"(类型转换为h_base_object*,相当于转换到基类)")
        .def("__deepcopy__", [](const h_python_wrap <techlego::h_coordinate>& own) {
        h_python_wrap <techlego::h_coordinate> res{};
        res.m_ins = techlego::h_coordinate::make_shared();
        (*res.m_ins) = (*own.m_ins);
        return res;
    });

}
