#include "pch.h"
#include "pose_res_mod.h"

void pose_res_mod::init(py::module_& m)
{
    py::class_<pose_res>(m, "pose_res")
        .def(py::init())
        .def_readwrite("valid", &pose_res::m_valid)
        .def_readwrite("pose", &pose_res::m_pose);
}
