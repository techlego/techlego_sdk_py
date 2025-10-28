#include "pch.h"
#include "unsigned_short_bvec.h"

void unsigned_short_bvec::init(py::module_& m)
{
    py::class_<bin::vector<unsigned short>>(m, "unsigned_short_bvec")
        .def(py::init<>())
        .def("clear", &bin::vector<unsigned short>::clear)
        .def("pop_back", &bin::vector<unsigned short>::pop_back)
        .def("emplace_back", [](bin::vector<unsigned short>& v, int val) {
        v.emplace_back(val);
    }, "val"_a)
        .def("__getitem__", [](const bin::vector<unsigned short>& v, size_t key) {
        return v[key];
    })
        .def("__setitem__", [](bin::vector<unsigned short>& v, size_t key, int val) {
        v[key] = val;
    })
        .def("__str__", [](const bin::vector<unsigned short>& vals) {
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
        .def("__len__", [](const bin::vector<unsigned short>& v) { return v.m_size; })
        .def("__iter__", [](bin::vector<unsigned short>& v) {
        return py::make_iterator(v.begin(), v.end());
    }, py::keep_alive<0, 1>());
}
