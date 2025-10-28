#include "pch.h"
#include "robot_type.h"

void robot_type::init(py::module_& m)
{
    py::enum_<techlego::robot_type>(m, "robot_type")
        .value("ABB", techlego::robot_type::m_abb)
        .value("UR", techlego::robot_type::m_ur)
        .value("TECHLEGO", techlego::robot_type::m_techlego)
        .value("SIASUN", techlego::robot_type::m_siasun)
        .value("HUASHU", techlego::robot_type::m_huashu)
        .value("AUBO", techlego::robot_type::m_aubo)
        .value("JAKA", techlego::robot_type::m_jaka)
        .value("KUKA", techlego::robot_type::m_kuka)
        .export_values();
}
