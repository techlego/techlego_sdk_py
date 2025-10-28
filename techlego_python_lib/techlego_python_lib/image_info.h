#pragma once
#include "common.hpp"

template<>
class h_python_wrap<techlego::h_image_info>
{
public:
    h_python_wrap() {}

    h_python_wrap(techlego::h_image_info& img)
    {
        img.get_information(m_img, m_width, m_height, m_byte_count);
    }
    int m_width{};
    int m_height{};
    unsigned char m_byte_count{};
    bin::vector<unsigned char> m_img{};
};

class image_info
{
public:
    static void init(py::module_& m);
};

