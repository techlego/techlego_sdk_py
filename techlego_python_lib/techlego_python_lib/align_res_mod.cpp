#include "pch.h"
#include "align_res_mod.h"

void align_res_mod::init(py::module_& m)
{
    py::class_<align_res>(m, "align_res")
        .def(py::init())
        .def_readwrite("pose", &align_res::m_pose)
        .def_readwrite("error", &align_res::m_error)
        .def_readwrite("valid", &align_res::m_valid)
        .def_readwrite("indices", &align_res::m_indices);

}
