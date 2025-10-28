#include "pch.h"
#include "pos3f_bvec.h"

void pos3f_bvec::init(py::module_& m)
{
    py::class_<bin::vector<techlego::pos3f>>(m, "pos3f_bvec")
        .def(py::init<>([]() {
        return bin::vector<techlego::pos3f>{};
    }))
        .def("clear", &bin::vector<techlego::pos3f>::clear)
        .def("pop_back", &bin::vector<techlego::pos3f>::pop_back)
        .def("emplace_back", [](bin::vector<techlego::pos3f>& v, float x, float y, float z) {
        v.emplace_back(techlego::pos3f{ x, y, z});
    }, "x"_a, "y"_a, "z"_a)
        .def("emplace_back", [](bin::vector<techlego::pos3f>& v, const techlego::pos3f& p) {
        v.emplace_back(p);
    }, "p"_a)
        .def("__getitem__", [](const bin::vector<techlego::pos3f>& v, size_t key) {
        return v[key];
    })
        .def("__setitem__", [](bin::vector<techlego::pos3f>& v, size_t key, const techlego::pos3f& p) {
        v[key] = p;
    })
        .def("__str__", [](const bin::vector<techlego::pos3f>& v) {
        std::string ss;
        if (v.m_size == 0)
        {
            return ss;
        }
        ss += "(";
        for (const auto& p : v)
        {
            ss += std::format("(x:{} y:{} z:{})", p.m_x, p.m_y, p.m_z);
            ss += " ";
        }
        ss.pop_back();
        ss += ")";
        return ss;
    })
        .def("__len__", [](const bin::vector<techlego::pos3f>& v) { return v.m_size; })
        .def("__iter__", [](bin::vector<techlego::pos3f>& v) {
        return py::make_iterator(v.begin(), v.end());
    }, py::keep_alive<0, 1>());
}
