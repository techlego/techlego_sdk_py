#include "pch.h"
#include "camera_para.h"

void camera_para::init(py::module_& m)
{
    py::class_<techlego::camera_para>(m, "camera_para")
        .def(py::init())
        .def_property("fc", [](const techlego::camera_para& own) { return own.m_fc; }, [](techlego::camera_para& own, const std::array<double, 2>& fc) { own.m_fc = fc; })
        .def_property("cc", [](const techlego::camera_para& own) { return own.m_cc; }, [](techlego::camera_para& own, const std::array<double, 2>& cc) { own.m_cc = cc; })
        .def("estimate_camera_pose", [](techlego::camera_para& cp, const bin::vector<techlego::pt_3d_2d>& pts) {
        std::tuple<bool, techlego::pose_3d> res;
        auto& valid = std::get<bool>(res);
        valid = cp.estimate_camera_pose(pts, std::get<techlego::pose_3d>(res));
        return res;
    }, "pts"_a, (const char*)u8R"(估算相机位姿)")
        .def("estimate_camera_pose2", [](techlego::camera_para& cp, const bin::vector<techlego::pt_3d_2d>& pts) {
        std::tuple<bool, techlego::pose_3d> res;
        auto& valid = std::get<bool>(res);
        valid = cp.estimate_camera_pose2(pts, std::get<techlego::pose_3d>(res));
        return res;
    }, "pts"_a, (const char*)u8R"(估算相机位姿)");

}
