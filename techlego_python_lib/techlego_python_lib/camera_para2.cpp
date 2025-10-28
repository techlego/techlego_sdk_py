#include "pch.h"
#include "camera_para2.h"

void camera_para2::init(py::module_& m)
{
    py::class_<techlego::camera_para2, techlego::camera_para>(m, "camera_para2")
        .def(py::init())
        .def_property("kc", [](const techlego::camera_para2& own) { return own.m_kc; }, [](techlego::camera_para2& own, const std::array<double, 5>& kc) { own.m_kc = kc; })
        .def("__str__", [](const techlego::camera_para2& p) {
        return std::format("(fc: {} {} cc: {} {} kc: {} {} {} {} {})", p.m_fc[0], p.m_fc[1], p.m_cc[0], p.m_cc[1], p.m_kc[0], p.m_kc[1], p.m_kc[2], p.m_kc[3], p.m_kc[4]);
    })
        .def("fine_tune_camera_pose", [](techlego::camera_para2& cp, const bin::vector<techlego::pt_3d_2d>& pts, const techlego::pose_3d& pose_in) {
        std::tuple<double, techlego::pose_3d> res;
        auto& error = std::get<double>(res);
        auto& p = std::get<techlego::pose_3d>(res);
        p = pose_in;
        error = cp.fine_tune_camera_pose(pts, p);
        return res;
    }, "pts"_a, "pose_in"_a, (const char*)u8R"(精确计算相机位姿)");
}
