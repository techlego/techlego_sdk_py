#include "pch.h"
#include "hand_eye_input.h"

void hand_eye_input::init(py::module_& m)
{
    py::class_<techlego::hand_eye_input>(m, "hand_eye_input")
        .def(py::init())
        .def_readwrite("scan_pt", &techlego::hand_eye_input::m_scan_pt)
        .def_readwrite("hand", &techlego::hand_eye_input::m_hand)
        .def_readwrite("q0", &techlego::hand_eye_input::m_q0)
        .def_readwrite("q1", &techlego::hand_eye_input::m_q1)
        .def_readwrite("q2", &techlego::hand_eye_input::m_q2)
        .def_readwrite("q3", &techlego::hand_eye_input::m_q3);
}
