#include "pch.h"
#include "depth_mapping.h"

void depth_mapping::init(py::module_& m)
{
    py::class_<techlego::depth_mapping>(m, "depth_mapping")
        .def(py::init())
        .def_readwrite("base_x", &techlego::depth_mapping::m_base_x)
        .def_readwrite("base_y", &techlego::depth_mapping::m_base_y)
        .def_readwrite("base_z", &techlego::depth_mapping::m_base_z)
        .def_readwrite("scale_x", &techlego::depth_mapping::m_scale_x)
        .def_readwrite("scale_y", &techlego::depth_mapping::m_scale_y)
        .def_readwrite("scale_z", &techlego::depth_mapping::m_scale_z)
        .def_readwrite("pixels", &techlego::depth_mapping::m_pixels);
  
}
