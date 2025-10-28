#include "pch.h"
#include "pt_cloud.h"

void pt_cloud::init(py::module_& m)
{
    py::class_<h_python_wrap<techlego::h_pt_cloud>>(m, "pt_cloud")
        .def(py::init())
        .def("get_pts", &h_python_wrap<techlego::h_pt_cloud>::get_pts, (const char*)u8R"(得到点云)")
        .def("set_pts", &h_python_wrap<techlego::h_pt_cloud>::set_pts, "pts"_a, (const char*)u8R"(设置点云)")
        .def("cast_to_h_base_object", &h_python_wrap<techlego::h_pt_cloud>::cast_to_h_base_object, (const char*)u8R"(类型转换为h_base_object*,相当于转换到基类)")
        .def("__deepcopy__", [](const h_python_wrap <techlego::h_pt_cloud>& own) {
        h_python_wrap <techlego::h_pt_cloud> res{};
        res.m_ins = techlego::h_pt_cloud::make_shared();
        (*res.m_ins) = (*own.m_ins);
        return res;
    });

}
