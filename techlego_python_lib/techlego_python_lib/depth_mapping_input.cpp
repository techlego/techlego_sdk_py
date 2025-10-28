#include "pch.h"
#include "depth_mapping_input.h"

void depth_mapping_input::init(py::module_& m)
{
    py::class_<techlego::depth_mapping_input>(m, "depth_mapping_input")
        .def(py::init())
        .def_readwrite("offset_x", &techlego::depth_mapping_input::m_offset_x)
        .def_readwrite("offset_y", &techlego::depth_mapping_input::m_offset_y)
        .def_readwrite("offset_z", &techlego::depth_mapping_input::m_offset_z)
        .def_readwrite("width", &techlego::depth_mapping_input::m_width)
        .def_readwrite("height", &techlego::depth_mapping_input::m_height)
        .def_readwrite("mapping_x", &techlego::depth_mapping_input::m_mapping_x)
        .def_readwrite("mapping_y", &techlego::depth_mapping_input::m_mapping_y)
        .def_readwrite("mapping_z", &techlego::depth_mapping_input::m_mapping_z)
        .def_readwrite("zero_as_invalid", &techlego::depth_mapping_input::m_zero_as_invalid)
        .def("mapping", [](const techlego::depth_mapping_input& val, const bin::vector<techlego::pos3f>& points) {
        std::tuple<bool, techlego::depth_mapping> tup{};
        auto& is_right = std::get<0>(tup);
        auto& res = std::get<1>(tup);
        is_right = val.mapping(points, res);
        return tup;
    }, "points"_a, (const char*)u8"映射点云,作为深度图.针对一个像素的整数坐标(nx,ny,nz),针对nz为有效映射数据时,还原的3D坐标为")
        .def("mapping", [](const techlego::depth_mapping_input& val, const bin::vector<techlego::pos3f>& points, float radius, bool bounding) {
        std::tuple<bool, techlego::depth_mapping> tup{};
        auto& is_right = std::get<0>(tup);
        auto& res = std::get<1>(tup);
        is_right = val.mapping(points, res, radius, bounding);
        return tup;
    }, "points"_a, "radius"_a, "bounding"_a = true, (const char*)u8"以插值填充的方式映射点云,作为深度图.针对一个像素的整数坐标(nx,ny,nz),针对nz为有效映射数据时,还原的3D坐标为");
}
