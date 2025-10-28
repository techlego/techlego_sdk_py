#include "pch.h"
#include "pos3f.h"

void pos3f::init(py::module_& m)
{
    py::class_<techlego::pos3f>(m, "pos3f")
        .def(py::init())
        .def(py::init([](float x, float y, float z) {
        return techlego::pos3f{ x, y, z };
    }))
        .def("__str__", [](const techlego::pos3f& p) {
        return std::format("(x:{} y:{} z:{})", p.m_x, p.m_y, p.m_z);
    })
        .def("__hash__", [](const techlego::pos3f& p) {
        return std::hash<float>{}(p.m_x) | std::hash<float>{}(p.m_y) | std::hash<float>{}(p.m_z);
    })
        .def("__sizeof__", [](const techlego::pos3f& p) {
        return sizeof(techlego::pos3f);
    })
        .def("__eq__", [](const techlego::pos3f& p1, const techlego::pos3f& p2) {
        return pos3f_eq(p1, p2);
    })
        .def("__ne__", [](const techlego::pos3f& p1, const techlego::pos3f& p2) {
        return !pos3f_eq(p1, p2);
    })
        .def("__repr__", [](const techlego::pos3f& p) {
        return std::format("{} {} {}", p.m_x, p.m_y, p.m_z);
    })
        .def("dot", [](const techlego::pos3f& p, Eigen::Ref<Eigen::Matrix3f> mat) {
        Eigen::Vector3f ep{ p.m_x, p.m_y, p.m_z };
        Eigen::Vector3f epr = mat * ep;
        techlego::pos3f res{};
        res.m_x = epr.x();
        res.m_y = epr.y();
        res.m_z = epr.z();
        return res;
    })
        .def("__mul__", [](const techlego::pos3f& p, Eigen::Ref<Eigen::Matrix3f> mat) {
        Eigen::Vector3f ep{ p.m_x, p.m_y, p.m_z };
        Eigen::Vector3f epr = mat * ep;
        techlego::pos3f res{};
        res.m_x = epr.x();
        res.m_y = epr.y();
        res.m_z = epr.z();
        return res;
    })
        .def("__add__", [](const techlego::pos3f& p, Eigen::Ref<Eigen::Vector3f> vec) {
        Eigen::Vector3f ep{ p.m_x, p.m_y, p.m_z };
        Eigen::Vector3f epr = ep + vec;
        techlego::pos3f res = p;
        res.m_x = epr.x();
        res.m_y = epr.y();
        res.m_z = epr.z();
        return res;
    })
        .def_readwrite("x", &techlego::pos3f::m_x)
        .def_readwrite("y", &techlego::pos3f::m_y)
        .def_readwrite("z", &techlego::pos3f::m_z)
        .def("to_np", [](const techlego::pos3f& v) {
        Eigen::Vector3f vec{ v.m_x, v.m_y, v.m_z };
        return vec;
    }, (const char*)u8R"(转换为numpy格式)");
}
