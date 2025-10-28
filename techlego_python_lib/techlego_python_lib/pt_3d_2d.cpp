#include "pch.h"
#include "pt_3d_2d.h"

void pt_3d_2d::init(py::module_& m)
{
    py::class_<techlego::pt_3d_2d>(m, "pt_3d_2d")
        .def(py::init())
        .def(py::init([](double wx1, double wx2, double wx3, double px1, double px2) {

        techlego::pt_3d_2d res{ wx1, wx2, wx3, px1, px2 };
        return res;
    }))
        .def_readwrite("px", &techlego::pt_3d_2d::m_px)
        .def_readwrite("wx", &techlego::pt_3d_2d::m_wx)
        .def("__sizeof__", [](const techlego::pt_3d_2d& p) {
        return sizeof(techlego::pt_3d_2d);
    })
        .def("__str__", [](const techlego::pt_3d_2d& p) {
        return std::format("(wx: {} {} {} px: {} {})", p.m_wx[0], p.m_wx[1], p.m_wx[2], p.m_px[0], p.m_px[1]);
    });
}
