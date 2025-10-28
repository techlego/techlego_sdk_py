#include "pch.h"
#include "pose_3d_with_pt.h"

void pose_3d_with_pt::init(py::module_& m)
{
    py::class_<techlego::pose_3d_with_pt>(m, "pose_3d_with_pt")
        .def(py::init())
        .def_readwrite("pose", &techlego::pose_3d_with_pt::m_pose)
        .def_readwrite("pt", &techlego::pose_3d_with_pt::m_pt);

}
