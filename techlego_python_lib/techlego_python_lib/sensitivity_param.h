#pragma once
#include "common.hpp"
#pragma warning(disable:4996)
template<>
class h_python_wrap<techlego::h_sensitivity_param>
{
public:
    h_python_wrap() : m_prop(techlego::h_sensitivity_param::make_unique()) {}
    h_python_wrap(bin::unique_ptr<techlego::h_sensitivity_param>&& prop) : m_prop(std::move(prop)) {}

    int get_sensitivity()
    {
        return m_prop->sensitivity();
    }

    void set_sensitivity(int val)
    {
        m_prop->sensitivity() = (char)val;
    }

    int get_max_angle()
    {
        return m_prop->max_angle();
    }

    void set_max_angle(int val)
    {
        m_prop->max_angle() = (char)val;
    }

    bool get_remove_fake_points()
    {
        return m_prop->remove_fake_points();
    }

    void set_remove_fake_points(bool val)
    {
        m_prop->remove_fake_points() = val;
    }

    std::string get_focus_level()
    {
        return m_prop->get_focus_level();
    }

    void set_focus_level(const std::string& val)
    {
        m_prop->set_focus_level(val.c_str());
    }

    int get_camera_sensitivity()
    {
        return m_prop->camera_sensitivity();
    }

    void set_camera_sensitivity(int val)
    {
        m_prop->camera_sensitivity() = val;
    }

    short get_low_gray_value()
    {
        return m_prop->low_gray_value();
    }

    void set_low_gray_value(short val)
    {
        m_prop->low_gray_value() = val;
    }

    short get_high_gray_value()
    {
        return m_prop->high_gray_value();
    }

    void set_high_gray_value(short val)
    {
        m_prop->high_gray_value() = val;
    }

    bool get_allow_overexposure()
    {
        return m_prop->allow_overexposure();
    }

    void set_allow_overexposure(bool val)
    {
        m_prop->allow_overexposure() = val;
    }

    bin::unique_ptr <techlego::h_sensitivity_param> m_prop;
};

class sensitivity_param
{
public:
    static void init(py::module_& m);
};

