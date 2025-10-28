#include "pch.h"
#include "valid_pos_normal.h"

void valid_pos_normal::init(py::module_& m)
{
    py::class_< techlego::valid_pos_normal>(m, "valid_pos_normal")
        .def(py::init())
        .def_readwrite("pos_valid", &techlego::valid_pos_normal::m_pos_valid)
        .def_readwrite("normal_valid", &techlego::valid_pos_normal::m_normal_valid)
        .def_readwrite("x", &techlego::valid_pos_normal::m_x)
        .def_readwrite("y", &techlego::valid_pos_normal::m_y)
        .def_readwrite("z", &techlego::valid_pos_normal::m_z)
        .def_readwrite("nx", &techlego::valid_pos_normal::m_nx)
        .def_readwrite("ny", &techlego::valid_pos_normal::m_ny)
        .def_readwrite("nz", &techlego::valid_pos_normal::m_nz);
}
