#pragma once
#include "common.hpp"

template<>
class h_python_wrap<techlego::h_remove_overlap>
{
public:
    h_python_wrap() : m_prop(techlego::h_remove_overlap::make_unique()) {}
    h_python_wrap(bin::unique_ptr<techlego::h_remove_overlap>&& prop) : m_prop(std::move(prop)) {}

    void set_enable(bool val, bool enable)
    {
        m_prop->set_enable(val, enable);
    }

    void set_factor(double val, bool enable)
    {
        m_prop->set_factor(val, enable);
    }

    void set_deep(double val, bool enable)
    {
        m_prop->set_deep(val, enable);
    }
    bin::unique_ptr<techlego::h_remove_overlap> m_prop;
};

class remove_overlap
{
public:
    static void init(py::module_& m);
};

