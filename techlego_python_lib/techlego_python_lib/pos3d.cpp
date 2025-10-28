#include "pch.h"
#include "pos3d.h"

void pos3d::init(py::module_& m)
{
    py::class_<techlego::pos3d>(m, "pos3d")
        .def(py::init())
        .def(py::init([](double x, double y, double z) {
        return techlego::pos3d{ x, y, z };
    }), "x"_a, py::arg("y"), "z"_a)
        .def("__str__", [](const techlego::pos3d& p) {
        return std::format("(x:{} y:{} z:{})", p.m_x, p.m_y, p.m_z);
    })
        .def("__hash__", [](const techlego::pos3d& p) {
        return std::hash<double>{}(p.m_x) | std::hash<double>{}(p.m_y) | std::hash<double>{}(p.m_z);
    })
        .def("__sizeof__", [](const techlego::pos3d& p) {
        return sizeof(techlego::pos3d);
    })
        .def("__eq__", [](const techlego::pos3d& p1, const techlego::pos3d& p2) {
        return pos3d_eq(p1, p2);
    })
        .def("__ne__", [](const techlego::pos3d& p1, const techlego::pos3d& p2) {
        return !pos3d_eq(p1, p2);
    })
        .def("__repr__", [](const techlego::pos3d& p) {
        return std::format("{} {} {}", p.m_x, p.m_y, p.m_z);
    })
        .def("dot", [](const techlego::pos3d& p, Eigen::Ref<Eigen::Matrix3d> mat) {
        Eigen::Vector3d ep{ p.m_x, p.m_y, p.m_z };
        Eigen::Vector3d epr = mat * ep;
        techlego::pos3d res{};
        res.m_x = epr.x();
        res.m_y = epr.y();
        res.m_z = epr.z();
        return res;
    })
        .def("__mul__", [](const techlego::pos3d& p, Eigen::Ref<Eigen::Matrix3d> mat) {
        Eigen::Vector3d ep{ p.m_x, p.m_y, p.m_z };
        Eigen::Vector3d epr = mat * ep;
        techlego::pos3d res{};
        res.m_x = epr.x();
        res.m_y = epr.y();
        res.m_z = epr.z();
        return res;
    })
        .def("__add__", [](const techlego::pos3d& p, Eigen::Ref<Eigen::Vector3d> vec) {
        Eigen::Vector3d ep{ p.m_x, p.m_y, p.m_z };
        Eigen::Vector3d epr = ep + vec;
        techlego::pos3d res = p;
        res.m_x = epr.x();
        res.m_y = epr.y();
        res.m_z = epr.z();
        return res;
    })
        .def_readwrite("x", &techlego::pos3d::m_x)
        .def_readwrite("y", &techlego::pos3d::m_y)
        .def_readwrite("z", &techlego::pos3d::m_z)
        .def("to_np", [](const techlego::pos3d& v) {
        Eigen::Vector3d vec{ v.m_x, v.m_y, v.m_z };
        return vec;
    }, (const char*)u8R"(转换为numpy格式)");
}
