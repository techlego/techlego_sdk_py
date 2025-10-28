#include "pch.h"
#include "pos6f_bvec.h"

void pos6f_bvec::init(py::module_& m)
{
    py::class_<bin::vector<techlego::pos6f>>(m, "pos6f_bvec")
        .def(py::init<>())
        .def("clear", &bin::vector<techlego::pos6f>::clear)
        .def("pop_back", &bin::vector<techlego::pos6f>::pop_back)
        .def("emplace_back", [](bin::vector<techlego::pos6f>& v, float x, float y, float z, float nx, float ny, float nz) {
        v.emplace_back(techlego::pos6f{ x, y, z, nx, ny, nz });
    }, "x"_a, "y"_a, "z"_a, "nx"_a, "ny"_a, "nz"_a)
        .def("emplace_back", [](bin::vector<techlego::pos6f>& v, const techlego::pos6f& p) {
        v.emplace_back(p);
    }, "p"_a)
        .def("__getitem__", [](const bin::vector<techlego::pos6f>& v, size_t key) {
        return v[key];
    })
        .def("__setitem__", [](bin::vector<techlego::pos6f>& v, size_t key, const techlego::pos6f& p) {
        v[key] = p;
    })
        .def("__str__", [](const bin::vector<techlego::pos6f>& v) {
        std::string ss;
        if (v.m_size == 0)
        {
            return ss;
        }
        ss += "(";
        for (const auto& p : v)
        {
            ss += std::format("(x:{} y:{} z:{} nx:{} ny:{} nz:{})", p.m_x, p.m_y, p.m_z, p.m_nx, p.m_ny, p.m_nz);
            ss += " ";
        }
        ss.pop_back();
        ss += ")";
        return ss;
    })
        .def("__len__", [](const bin::vector<techlego::pos6f>& v) { return v.m_size; })
        .def("__iter__", [](bin::vector<techlego::pos6f>& v) {
        return py::make_iterator(v.begin(), v.end());
    }, py::keep_alive<0, 1>());
}
