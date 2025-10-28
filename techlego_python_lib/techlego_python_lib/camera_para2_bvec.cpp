#include "pch.h"
#include "camera_para2_bvec.h"

void camera_para2_bvec::init(py::module_& m)
{
    py::class_<bin::vector<techlego::camera_para2>>(m, "camera_para2_bvec")
        .def(py::init<>())
        .def("clear", &bin::vector<techlego::camera_para2>::clear)
        .def("pop_back", &bin::vector<techlego::camera_para2>::pop_back)
        .def("emplace_back", [](bin::vector<techlego::camera_para2>& v, const techlego::camera_para2& p) {
        v.emplace_back(p);
    }, "p"_a)
        .def("__add__", [](bin::vector<techlego::camera_para2>& v, const techlego::camera_para2& p) {
        v.emplace_back(p);
    }, "p"_a)
        .def("__getitem__", [](const bin::vector<techlego::camera_para2>& v, size_t key) {
        return v[key];
    })
        .def("__setitem__", [](bin::vector<techlego::camera_para2>& v, size_t key, const techlego::camera_para2& p) {
        v[key] = p;
    })
        .def("__str__", [](const bin::vector<techlego::camera_para2>& v) {
        std::string ss;
        ss += "(";
        for (const auto& p : v)
        {
            ss += std::format("(fc: {} {} cc: {} {} kc: {} {} {} {} {})",p.m_fc[0], p.m_fc[1], p.m_cc[0], p.m_cc[1], p.m_kc[0], p.m_kc[1], p.m_kc[2], p.m_kc[3], p.m_kc[4]);
            ss += " ";
        }
        ss.pop_back();
        ss += ")";
        return ss;
    })
        .def("__len__", [](const bin::vector<techlego::camera_para2>& v) { return v.m_size; })
        .def("__iter__", [](bin::vector<techlego::camera_para2>& v) {
        return py::make_iterator(v.begin(), v.end());
    }, py::keep_alive<0, 1>());
}
