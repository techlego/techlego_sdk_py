#include "pch.h"
#include "pose_3d_bvec.h"

void pose_3d_bvec::init(py::module_& m)
{
    py::class_<bin::vector<techlego::pose_3d>>(m, "pose_3d_bvec")
        .def(py::init<>())
        .def("clear", &bin::vector<techlego::pose_3d>::clear)
        .def("pop_back", &bin::vector<techlego::pose_3d>::pop_back)
        .def("emplace_back", [](bin::vector<techlego::pose_3d>& v, const techlego::pose_3d& p) {
        v.emplace_back(p);
    }, "p"_a)
        .def("__add__", [](bin::vector<techlego::pose_3d>& v, const techlego::pose_3d& p) {
        v.emplace_back(p);
    }, "p"_a)
        .def("__getitem__", [](const bin::vector<techlego::pose_3d>& v, size_t key) {
        return v[key];
    })
        .def("__setitem__", [](bin::vector<techlego::pose_3d>& v, size_t key, const techlego::pose_3d& p) {
        v[key] = p;
    })
        .def("__len__", [](const bin::vector<techlego::pose_3d>& v) { return v.m_size; })
        .def("__iter__", [](bin::vector<techlego::pose_3d>& v) {
        return py::make_iterator(v.begin(), v.end());
    }, py::keep_alive<0, 1>());
}
