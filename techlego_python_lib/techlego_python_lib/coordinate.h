#pragma once
#include "common.hpp"
#include "base_object_variant.h"


template<>
class h_python_wrap<techlego::h_coordinate>
{
public:
    h_python_wrap()
    {
    }

    techlego::pose_3d get_pose()
    {
        return m_ins->get_pose();
    }

    void set_pose(const techlego::pose_3d& p)
    {
        m_ins->get_pose() = p;
    }

    techlego::pose_3d compute_moving_pose(const h_python_wrap<techlego::h_coordinate>& dest, techlego::pose_3d moving_pose)
    {
        m_ins->compute_moving_pose(dest.m_ins.get(), moving_pose);
        return moving_pose;
    }

    base_object_variant cast_to_h_base_object()
    {
        auto* ptr = m_ins->cast_to_h_base_object();
        base_object_variant res{ .m_ptr = ptr };
        return res;
    }

    std::shared_ptr<techlego::h_coordinate> m_ins{ nullptr };
};

class coordinate
{
public:
    static void init(py::module_& m);
};

