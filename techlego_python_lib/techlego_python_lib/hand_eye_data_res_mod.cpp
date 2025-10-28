#include "pch.h"
#include "hand_eye_data_res_mod.h"

void hand_eye_data_res_mod::init(py::module_& m)
{
    py::class_<hand_eye_data_res>(m, "hand_eye_data_res")
        .def(py::init())
        .def_readwrite("valid", &hand_eye_data_res::m_valid)
        .def_readwrite("data", &hand_eye_data_res::m_data);
}
