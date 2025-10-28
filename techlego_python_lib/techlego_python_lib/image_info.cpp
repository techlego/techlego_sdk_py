#include "pch.h"
#include "image_info.h"

void image_info::init(py::module_& m)
{
    py::class_< h_python_wrap<techlego::h_image_info>>(m, "image_info")
        .def(py::init())
        .def_readwrite("width", &h_python_wrap<techlego::h_image_info>::m_width)
        .def_readwrite("height", &h_python_wrap<techlego::h_image_info>::m_height)
        .def_readwrite("byte_count", &h_python_wrap<techlego::h_image_info>::m_byte_count)
        .def("data", [](const h_python_wrap<techlego::h_image_info>& p) {
        return py::bytes((const char*)p.m_img.m_first, p.m_img.m_size);
    });
}
