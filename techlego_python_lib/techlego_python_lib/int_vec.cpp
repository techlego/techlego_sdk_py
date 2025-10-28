#include "pch.h"
#include "int_vec.h"

void int_vec::init(py::module_& m)
{
    py::class_<std::vector<int>>(m, "int_vec")
        .def(py::init<>())
        .def("clear", &std::vector<int>::clear)
        .def("pop_back", &std::vector<int>::pop_back)
        .def("__str__", [](const std::vector<int>& v) {
        std::string ss;
        ss += "(";
        for (const auto& t : v)
        {
            ss += std::to_string(t);
            ss += " ";
        }
        ss.pop_back();
        ss += ")";
        return ss;
    })
        .def("__len__", [](const std::vector<int>& v) { return v.size(); })
        .def("__iter__", [](std::vector<int>& v) {
        return py::make_iterator(v.begin(), v.end());
    }, py::keep_alive<0, 1>());
}
