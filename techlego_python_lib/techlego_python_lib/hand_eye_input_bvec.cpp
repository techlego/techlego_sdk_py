#include "pch.h"
#include "hand_eye_input_bvec.h"

void hand_eye_input_bvec::init(py::module_& m)
{
    py::class_<bin::vector<techlego::hand_eye_input>>(m, "hand_eye_input_bvec")
        .def(py::init<>())
        .def("clear", &bin::vector<techlego::hand_eye_input>::clear)
        .def("pop_back", &bin::vector<techlego::hand_eye_input>::pop_back)
        .def("emplace_back", [](bin::vector<techlego::hand_eye_input>& v, const techlego::hand_eye_input& p) {
        v.emplace_back(p);
    }, "p"_a)
        .def("__add__", [](bin::vector<techlego::hand_eye_input>& v, const techlego::hand_eye_input& p) {
        v.emplace_back(p);
    }, "p"_a)
        .def("__getitem__", [](const bin::vector<techlego::hand_eye_input>& v, size_t key) {
        return v[key];
    })
        .def("__setitem__", [](bin::vector<techlego::hand_eye_input>& v, size_t key, const techlego::hand_eye_input& p) {
        v[key] = p;
    })
        .def("__len__", [](const bin::vector<techlego::hand_eye_input>& v) { return v.m_size; })
        .def("__iter__", [](bin::vector<techlego::hand_eye_input>& v) {
        return py::make_iterator(v.begin(), v.end());
    }, py::keep_alive<0, 1>());
}
