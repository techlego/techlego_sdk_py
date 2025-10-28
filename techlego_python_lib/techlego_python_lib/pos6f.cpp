#include "pch.h"
#include "pos6f.h"

void pos6f::init(py::module_& m)
{

    py::class_<techlego::pos6f>(m, "pos6f")
        .def(py::init())
        .def(py::init([](float x, float y, float z, float nx, float ny, float nz) {
        return techlego::pos6f{ x, y, z, nx, ny, nz };
    }))
        .def("__str__", [](const techlego::pos6f& p) {
        return std::format("(x:{} y:{} z:{} nx:{} ny:{} nz:{})", p.m_x, p.m_y, p.m_z, p.m_nx, p.m_ny, p.m_nz);
    })
        .def("__hash__", [](const techlego::pos6f& p) {
        return std::hash<float>{}(p.m_x) | std::hash<float>{}(p.m_y) | std::hash<float>{}(p.m_z) | std::hash<float>{}(p.m_nx) | std::hash<float>{}(p.m_ny) | std::hash<float>{}(p.m_nz);
    })
        .def("__sizeof__", [](const techlego::pos6f& p) {
        return sizeof(techlego::pos6f);
    })
        .def("__eq__", [](const techlego::pos6f& p1, const techlego::pos6f& p2) {
        return pos6f_eq(p1, p2);
    })
        .def("__ne__", [](const techlego::pos6f& p1, const techlego::pos6f& p2) {
        return !pos6f_eq(p1, p2);
    })
        .def("__repr__", [](const techlego::pos6f& p) {
        return std::format("{} {} {} {} {} {}", p.m_x, p.m_y, p.m_z, p.m_nx, p.m_ny, p.m_nz);
    })
        .def("dot", [](const techlego::pos6f& p, Eigen::Ref<Eigen::Matrix3f> mat) {
        Eigen::Vector3f ep{ p.m_x, p.m_y, p.m_z };
        Eigen::Vector3f en{ p.m_nx, p.m_ny, p.m_nz };
        Eigen::Vector3f epr = mat * ep;
        Eigen::Vector3f enr = mat * en;
        techlego::pos6f res{};
        res.m_x = epr.x();
        res.m_y = epr.y();
        res.m_z = epr.z();
        res.m_nx = enr.x();
        res.m_ny = enr.y();
        res.m_nz = enr.z();
        return res;
    })
        .def("__mul__", [](const techlego::pos6f& p, Eigen::Ref<Eigen::Matrix3f> mat) {
        Eigen::Vector3f ep{ p.m_x, p.m_y, p.m_z };
        Eigen::Vector3f en{ p.m_nx, p.m_ny, p.m_nz };
        Eigen::Vector3f epr = mat * ep;
        Eigen::Vector3f enr = mat * en;
        techlego::pos6f res{};
        res.m_x = epr.x();
        res.m_y = epr.y();
        res.m_z = epr.z();
        res.m_nx = enr.x();
        res.m_ny = enr.y();
        res.m_nz = enr.z();
        return res;
    })
        .def("__add__", [](const techlego::pos6f& p, Eigen::Ref<Eigen::Vector3f> vec) {
        Eigen::Vector3f ep{ p.m_x, p.m_y, p.m_z };
        Eigen::Vector3f epr = ep + vec;
        techlego::pos6f res = p;
        res.m_x = epr.x();
        res.m_y = epr.y();
        res.m_z = epr.z();
        return res;
    })
        .def_readwrite("x", &techlego::pos6f::m_x)
        .def_readwrite("y", &techlego::pos6f::m_y)
        .def_readwrite("z", &techlego::pos6f::m_z)
        .def_readwrite("nx", &techlego::pos6f::m_nx)
        .def_readwrite("ny", &techlego::pos6f::m_ny)
        .def_readwrite("nz", &techlego::pos6f::m_nz)
        .def("to_np", [](const techlego::pos6f& v) {

        Eigen::Matrix<float, 6, 1> vec{ v.m_x, v.m_y, v.m_z, v.m_nx, v.m_ny, v.m_nz };

        return vec;
    }, (const char*)u8R"(转换为numpy格式)");
}
