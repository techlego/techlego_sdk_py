#pragma once
#include "common.hpp"
#include "base_object_variant.h"


template<>
class h_python_wrap<techlego::h_pt_cloud>
{
public:
    h_python_wrap()
    {

    }

    bin::vector<techlego::pos6f> get_pts()
    {
        return m_ins->get_pts();
    }

    void set_pts(const bin::vector<techlego::pos6f>& pts)
    {
        m_ins->get_pts() = pts;
    }

    base_object_variant cast_to_h_base_object()
    {
        auto* ptr = m_ins->cast_to_h_base_object();
        base_object_variant res{ .m_ptr = ptr };
        return res;
    }

    std::shared_ptr<techlego::h_pt_cloud> m_ins{ nullptr };
};

class pt_cloud
{
public:
    static void init(py::module_& m);
};

