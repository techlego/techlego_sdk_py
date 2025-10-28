#include "pch.h"
#include "hand_eye_data.h"

void hand_eye_data::init(py::module_& m)
{
    py::class_<techlego::hand_eye_data>(m, "hand_eye_data")
        .def(py::init())
        .def_readwrite("error", &techlego::hand_eye_data::m_error)
        .def_readwrite("eye_in_robot", &techlego::hand_eye_data::m_eye_in_robot)
        .def_readwrite("rt", &techlego::hand_eye_data::m_rt);
}
