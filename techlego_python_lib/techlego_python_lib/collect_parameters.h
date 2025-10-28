#pragma once
#include "common.hpp"
#pragma warning(disable:4996)
template<>
class h_python_wrap<techlego::h_collect_parameters>
{
public:
    h_python_wrap() : m_prop(techlego::h_collect_parameters::make_unique()) {}
    h_python_wrap(bin::unique_ptr<techlego::h_collect_parameters>&& prop) : m_prop(std::move(prop)) {}

    void set_h_scan_range(double val, bool enable)
    {
        m_prop->set_h_scan_range(val, enable);
    }

    void set_v_scan_range(double val, bool enable)
    {
        m_prop->set_v_scan_range(val, enable);
    }

    void set_recognition_sense(int8_t val, bool enable)
    {
        m_prop->set_recognition_sense(val, enable);
    }

    void set_gray_noise(int8_t val, bool enable)
    {
        m_prop->set_gray_noise(val, enable);
    }

    void set_bad_points_removal(int8_t val, bool enable)
    {
        m_prop->set_bad_points_removal(val, enable);
    }

    void set_allow_over_exposure(bool val, bool enable)
    {
        m_prop->set_allow_over_exposure(val, enable);
    }

    void set_super_bright_scanning(bool val, bool enable)
    {
        m_prop->set_super_bright_scanning(val, enable);
    }

    void set_gray_range_min(int16_t val, bool enable)
    {
        m_prop->set_gray_range_min(val, enable);
    }

    void set_gray_range_max(int16_t val, bool enable)
    {
        m_prop->set_gray_range_max(val, enable);
    }

    void set_accuracy_first(double val, bool enable)
    {
        m_prop->set_accuracy_first(val, enable);
    }

    void set_no_raster(bool val, bool enable)
    {
        m_prop->set_no_raster(val, enable);
    }


    void set_resolution_level(int8_t val, bool enable)
    {
        m_prop->set_resolution_level(val, enable);
    }

    void set_fast_scan(bool val, bool enable)
    {
        m_prop->set_fast_scan(val, enable);
    }


    bin::unique_ptr<techlego::h_collect_parameters> m_prop;
};

class collect_parameters
{
public:
    static void init(py::module_& m);
};

