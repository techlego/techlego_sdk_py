#pragma once
#include "common.hpp"
#include "base_object_variant.h"


template<>
class h_python_wrap<techlego::h_base_object>
{
public:
    h_python_wrap()
    {
    }

    std::string get_name()
    {
        return wstr2str(m_ins->get_name());
    }

    void set_name(const std::string str)
    {
        m_ins->set_name(str2wstr(str).c_str());
    }

    base_object_variant dynamic_cast_to_h_coordinate()
    {
        auto* ptr =  m_ins->dynamic_cast_to_h_coordinate();
        base_object_variant res{ .m_ptr = ptr };
        return res;
    }

    base_object_variant dynamic_cast_to_h_pt_cloud()
    {
        auto* ptr = m_ins->dynamic_cast_to_h_pt_cloud();
        base_object_variant res{ .m_ptr = ptr };
        return res;
    }

    std::shared_ptr<techlego::h_base_object> m_ins{ nullptr };
};


class base_object
{
public:
    static void init(py::module_& m);
};

