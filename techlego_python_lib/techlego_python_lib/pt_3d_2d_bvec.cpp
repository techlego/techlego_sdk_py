#include "pch.h"
#include "pt_3d_2d_bvec.h"

void pt_3d_2d_bvec::init(py::module_& m)
{
    py::class_<bin::vector<techlego::pt_3d_2d>>(m, "pt_3d_2d_bvec")
        .def(py::init<>())
        .def("clear", &bin::vector<techlego::pt_3d_2d>::clear)
        .def("pop_back", &bin::vector<techlego::pt_3d_2d>::pop_back)
        .def("emplace_back", [](bin::vector<techlego::pt_3d_2d>& v, const techlego::pt_3d_2d& p) {
        v.emplace_back(p);
    }, "p"_a)
        .def("__add__", [](bin::vector<techlego::pt_3d_2d>& v, const techlego::pt_3d_2d& p) {
        v.emplace_back(p);
    }, "p"_a)
        .def("__getitem__", [](const bin::vector<techlego::pt_3d_2d>& v, size_t key) {
        return v[key];
    })
        .def("__setitem__", [](bin::vector<techlego::pt_3d_2d>& v, size_t key, const techlego::pt_3d_2d& p) {
        v[key] = p;
    })
        .def("__str__", [](const bin::vector<techlego::pt_3d_2d>& v) {
        std::string ss;
        ss += "(";
        for (const auto& p : v)
        {
            ss += std::format("(wx: {} {} {} px: {} {})", p.m_wx[0], p.m_wx[1], p.m_wx[2], p.m_px[0], p.m_px[1]);
            ss += " ";
        }
        ss.pop_back();
        ss += ")";
        return ss;
    })
        .def("__len__", [](const bin::vector<techlego::pt_3d_2d>& v) { return v.m_size; })
        .def("__iter__", [](bin::vector<techlego::pt_3d_2d>& v) {
        return py::make_iterator(v.begin(), v.end());
    }, py::keep_alive<0, 1>());
}
