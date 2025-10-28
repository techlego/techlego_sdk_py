#pragma once
#include "common.hpp"
struct hand_eye_data_res
{
    bool m_valid;
    techlego::hand_eye_data m_data;
};

class hand_eye_data_res_mod
{
public:
    static void init(py::module_& m);
};

