#pragma once
#include "common.hpp"
#include <optional>

template<>
class h_python_wrap<techlego::h_marks_erasing>
{
public:
    h_python_wrap() : m_prop(techlego::h_marks_erasing::make_unique()) {}
    h_python_wrap(bin::unique_ptr<techlego::h_marks_erasing>&& prop) : m_prop(std::move(prop)) {}

    
    void set_enable(std::optional<bool> val)
    {
        bool* varptr{ nullptr };
        if (val)
        {
            varptr = &(*val);
        }
        m_prop->set_enable(varptr);
    }

    void set_factor(std::optional<double> val)
    {
        double* varptr{ nullptr };
        if (val)
        {
            varptr = &(*val);
        }
        m_prop->set_factor(varptr);
    }


    void set_depth(std::optional<double> val)
    {
        double* varptr{ nullptr };
        if (val)
        {
            varptr = &(*val);
        }
        m_prop->set_depth(varptr);
    }

    void set_min_diameter(std::optional<double> val)
    {
        double* varptr{ nullptr };
        if (val)
        {
            varptr = &(*val);
        }
        m_prop->set_min_diameter(varptr);
    }

    void set_max_diameter(std::optional<double> val)
    {
        double* varptr{ nullptr };
        if (val)
        {
            varptr = &(*val);
        }
        m_prop->set_max_diameter(varptr);
    }


    bin::unique_ptr<techlego::h_marks_erasing> m_prop;
};
class marks_erasing
{
public:
    static void init(py::module_& m);
};

