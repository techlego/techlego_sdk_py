#include "pch.h"
#include "pos6d.h"

void pos6d::init(py::module_& m)
{
    py::class_<techlego::pos6d>(m, "pos6d")
        .def(py::init())
        .def(py::init([](double x, double y, double z, double nx, double ny, double nz) {
        return techlego::pos6d{ x, y, z, nx, ny, nz };
    }), "x"_a, "y"_a, "z"_a, "nx"_a, "ny"_a, "nz"_a)
        .def("__str__", [](const techlego::pos6d& p) {
        return std::format("(x:{} y:{} z:{} nx:{} ny:{} nz:{})", p.m_x, p.m_y, p.m_z, p.m_nx, p.m_ny, p.m_nz);
    })
        .def("__hash__", [](const techlego::pos6d& p) {
        return std::hash<double>{}(p.m_x) | std::hash<double>{}(p.m_y) | std::hash<double>{}(p.m_z) | std::hash<double>{}(p.m_nx) | std::hash<double>{}(p.m_ny) | std::hash<double>{}(p.m_nz);
    })
        .def("__sizeof__", [](const techlego::pos6d& p) {
        return sizeof(techlego::pos6d);
    })
        .def("__eq__", [](const techlego::pos6d& p1, const techlego::pos6d& p2) {
        return pos6d_eq(p1, p2);
    })
        .def("__ne__", [](const techlego::pos6d& p1, const techlego::pos6d& p2) {
        return !pos6d_eq(p1, p2);
    })
        .def("__repr__", [](const techlego::pos6d& p) {
        return std::format("{} {} {} {} {} {}", p.m_x, p.m_y, p.m_z, p.m_nx, p.m_ny, p.m_nz);
    })
        .def("dot", [](const techlego::pos6d& p, Eigen::Ref<Eigen::Matrix3d> mat) {
        Eigen::Vector3d ep{ p.m_x, p.m_y, p.m_z };
        Eigen::Vector3d en{ p.m_nx, p.m_ny, p.m_nz };
        Eigen::Vector3d epr = mat * ep;
        Eigen::Vector3d enr = mat * en;
        techlego::pos6d res{};
        res.m_x = epr.x();
        res.m_y = epr.y();
        res.m_z = epr.z();
        res.m_nx = enr.x();
        res.m_ny = enr.y();
        res.m_nz = enr.z();
        return res;
    })
        .def("__mul__", [](const techlego::pos6d& p, Eigen::Ref<Eigen::Matrix3d> mat) {
        Eigen::Vector3d ep{ p.m_x, p.m_y, p.m_z };
        Eigen::Vector3d en{ p.m_nx, p.m_ny, p.m_nz };
        Eigen::Vector3d epr = mat * ep;
        Eigen::Vector3d enr = mat * en;
        techlego::pos6d res{};
        res.m_x = epr.x();
        res.m_y = epr.y();
        res.m_z = epr.z();
        res.m_nx = enr.x();
        res.m_ny = enr.y();
        res.m_nz = enr.z();
        return res;
    })
        .def("__add__", [](const techlego::pos6d& p, Eigen::Ref<Eigen::Vector3d> vec) {
        Eigen::Vector3d ep{ p.m_x, p.m_y, p.m_z };
        Eigen::Vector3d epr = ep + vec;
        techlego::pos6d res = p;
        res.m_x = epr.x();
        res.m_y = epr.y();
        res.m_z = epr.z();
        return res;
    })
        .def_readwrite("x", &techlego::pos6d::m_x)
        .def_readwrite("y", &techlego::pos6d::m_y)
        .def_readwrite("z", &techlego::pos6d::m_z)
        .def_readwrite("nx", &techlego::pos6d::m_nx)
        .def_readwrite("ny", &techlego::pos6d::m_ny)
        .def_readwrite("nz", &techlego::pos6d::m_nz)
        .def("to_np", [](const techlego::pos6d& v) {

        Eigen::Matrix<double, 6, 1> vec{ v.m_x, v.m_y, v.m_z, v.m_nx, v.m_ny, v.m_nz };

        return vec;
    }, (const char*)u8R"(转换为numpy格式)");
}
