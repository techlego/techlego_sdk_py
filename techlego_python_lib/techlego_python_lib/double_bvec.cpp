#include "pch.h"
#include "double_bvec.h"

void double_bvec::init(py::module_& m)
{
    py::class_<bin::vector<double>>(m, "double_bvec")
        .def(py::init<>())
        .def("clear", &bin::vector<double>::clear)
        .def("pop_back", &bin::vector<double>::pop_back)
        .def("emplace_back", [](bin::vector<double>& v, double val) {
        v.emplace_back(val);
    }, "val"_a)
        .def("__getitem__", [](const bin::vector<double>& v, size_t key) {
        return v[key];
    })
        .def("__setitem__", [](bin::vector<double>& v, size_t key, double val) {
        v[key] = val;
    })
        .def("__str__", [](const bin::vector<double>& vals) {
        std::string ss;
        ss += "(";
        for (const auto& v : vals)
        {
            ss += std::to_string(v);
            ss += " ";
        }
        ss.pop_back();
        ss += ")";
        return ss;
    })
        .def("__len__", [](const bin::vector<double>& v) { return v.m_size; })
        .def("__iter__", [](bin::vector<double>& v) {
        return py::make_iterator(v.begin(), v.end());
    }, py::keep_alive<0, 1>());
}
