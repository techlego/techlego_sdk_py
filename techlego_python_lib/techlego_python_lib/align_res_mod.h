#pragma once
#include "common.hpp"
struct align_res
{
    bool m_valid;
    techlego::pose_3d m_pose;
    double m_error;
    bin::vector<int> m_indices;
};

class align_res_mod
{
public:
    static void init(py::module_& m);
};

