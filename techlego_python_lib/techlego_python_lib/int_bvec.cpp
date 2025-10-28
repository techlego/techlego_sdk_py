#include "pch.h"
#include "int_bvec.h"

void int_bvec::init(py::module_& m)
{

    py::class_<bin::vector<int>>(m, "int_bvec")
        .def(py::init<>())
        .def("clear", &bin::vector<int>::clear)
        .def("pop_back", &bin::vector<int>::pop_back)
        .def("emplace_back", [](bin::vector<int>& v, int val) {
        v.emplace_back(val);
    }, "val"_a)
        .def("__getitem__", [](const bin::vector<int>& v, size_t key) {
        return v[key];
    })
        .def("__setitem__", [](bin::vector<int>& v, size_t key, int val) {
        v[key] = val;
    })
        .def("__str__", [](const bin::vector<int>& vals) {
        std::string ss;
        if (vals.m_size == 0)
        {
            return ss;
        }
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
        .def("__len__", [](const bin::vector<int>& v) { return v.m_size; })
        .def("__iter__", [](bin::vector<int>& v) {
        return py::make_iterator(v.begin(), v.end());
    }, py::keep_alive<0, 1>());
}
