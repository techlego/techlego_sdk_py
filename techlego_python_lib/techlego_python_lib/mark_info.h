#pragma once
#include "common.hpp"

template<>
class h_python_wrap<techlego::h_mark_info>
{
public:
    h_python_wrap() {}

    h_python_wrap(techlego::h_mark_info& val)
    {
        bin::vector<double> tmp;
        val.get_mark_info(tmp);
        if (tmp.m_size != 7)
        {
            throw std::exception("get mark info error");
        }
        m_x = tmp[0];
        m_y = tmp[1];
        m_z = tmp[2];
        m_nx = tmp[3];
        m_ny = tmp[4];
        m_nz = tmp[5];
        m_r = tmp[6];
    }
    double m_x{};
    double m_y{};
    double m_z{};
    double m_nx{};
    double m_ny{};
    double m_nz{};
    double m_r{};
};

class mark_info
{
public:
    static void init(py::module_& m);
};

