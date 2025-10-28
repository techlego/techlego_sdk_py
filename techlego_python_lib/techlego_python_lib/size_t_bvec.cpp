#include "pch.h"
#include "size_t_bvec.h"

void size_t_bvec::init(py::module_& m)
{
    py::class_<bin::vector<size_t>>(m, "size_t_bvec")
        .def(py::init<>())
        .def("clear", &bin::vector<size_t>::clear)
        .def("pop_back", &bin::vector<size_t>::pop_back)
        .def("emplace_back", [](bin::vector<size_t>& v, size_t val) {
        v.emplace_back(val);
    }, "val"_a)
        .def("__getitem__", [](const bin::vector<size_t>& v, size_t key) {
        return v[key];
    })
        .def("__setitem__", [](bin::vector<size_t>& v, size_t key, size_t val) {
        v[key] = val;
    })
        .def("__str__", [](const bin::vector<size_t>& vals) {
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
        .def("__len__", [](const bin::vector<size_t>& v) { return v.m_size; })
        .def("__iter__", [](bin::vector<size_t>& v) {
        return py::make_iterator(v.begin(), v.end());
    }, py::keep_alive<0, 1>());
}
