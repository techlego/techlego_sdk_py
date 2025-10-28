#include "pch.h"
#include "mark_info.h"

void mark_info::init(py::module_& m)
{
    py::class_<h_python_wrap<techlego::h_mark_info>>(m, "mark_info")
        .def(py::init())
        .def_readwrite("x", &h_python_wrap<techlego::h_mark_info>::m_x)
        .def_readwrite("y", &h_python_wrap<techlego::h_mark_info>::m_y)
        .def_readwrite("z", &h_python_wrap<techlego::h_mark_info>::m_z)
        .def_readwrite("nx", &h_python_wrap<techlego::h_mark_info>::m_nx)
        .def_readwrite("ny", &h_python_wrap<techlego::h_mark_info>::m_ny)
        .def_readwrite("nz", &h_python_wrap<techlego::h_mark_info>::m_nz)
        .def_readwrite("r", &h_python_wrap<techlego::h_mark_info>::m_r)
        .def("__str__", [](const h_python_wrap<techlego::h_mark_info>& p) {
        return std::format("(x:{} y:{} z:{} nx:{} ny:{} nz:{} r:{})", p.m_x, p.m_y, p.m_z, p.m_nx, p.m_ny, p.m_nz, p.m_r);
    });
}
