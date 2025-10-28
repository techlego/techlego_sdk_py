#pragma once
#include "common.hpp"

template<>
struct h_python_wrap<techlego::h_feature_align_correct_parameters>
{
public:
    h_python_wrap()
    {
        m_ins = techlego::h_feature_align_correct_parameters::make_unique();
    }

    void set_enable(bool val, bool enable) noexcept
    {
        m_ins->set_enable(val, enable);
    }

    void set_min_connection(double val, bool enable = true) noexcept
    {
        m_ins->set_min_connection(val, enable);
    }

    void set_max_connection(double val, bool enable = true) noexcept
    {
        m_ins->set_max_connection(val, enable);
    }

    void set_iterations(int32_t val, bool enable = true)noexcept
    {
        m_ins->set_iterations(val, enable);
    }

    void set_sample_moving(bool val, bool enable = true)noexcept
    {
        m_ins->set_sample_moving(val, enable);
    }

    void set_sample_count(int32_t val, bool enable = true)noexcept
    {
        m_ins->set_sample_count(val, enable);
    }

    void set_project_dist(bool val, bool enable = true)noexcept
    {
        m_ins->set_project_dist(val, enable);
    }

    bin::unique_ptr<techlego::h_feature_align_correct_parameters> m_ins;

};

class feature_align_correct_parameters
{
public:
    static void init(py::module_& m);
};

