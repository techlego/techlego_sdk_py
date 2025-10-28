#pragma once
#include "common.hpp"
struct pose_res
{
    bool m_valid;
    techlego::pose_3d m_pose;
};

class pose_res_mod
{
public:
    static void init(py::module_& m);
};

