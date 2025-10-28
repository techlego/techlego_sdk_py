#include "pch.h"
#include "pose_3d.h"
#include "pos3d.h"

void pose_3d::init(py::module_& m)
{
    py::class_<techlego::pose_3d, techlego::rotate_3d>(m, "pose_3d")
        .def(py::init())
        .def(py::init([](Eigen::Matrix3d mat, Eigen::Vector3d vec) {
        techlego::pose_3d v{};
        for (int i = 0; i < 3; ++i)
        {
            v.m_t[i] = vec(i);

            for (int j = 0; j < 3; ++j)
            {
                v.m_r[i][j] = mat(i, j);
            }
        }
        return v;
    }), "r"_a, "t"_a)
        .def("t_to_np", [](const techlego::pose_3d& v) {
        Eigen::Vector3d vec{ v.m_t[0], v.m_t[1], v.m_t[2] };
        return vec;
    }, (const char*)u8R"(平移向量转换为numpy格式)")
        .def_readwrite("t", &techlego::pose_3d::m_t)
        .def("get_distance_between_pose_3d", &techlego::pose_3d::get_distance_between_pose_3d, "ref_pt"_a, "p3d"_a)
        .def("__str__", [](const techlego::pose_3d& pose) {
        std::stringstream ss;
        ss << "R(";

        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
            {
                ss << pose.m_r[i][j];
                if (not (i == 2 && j == 2))
                {
                    ss << " ";
                }
            }
        }
        ss << ") T(";
        for (int i = 0; i < 3; ++i)
        {
            ss << pose.m_t[i];
            if (i != 2)
            {
                ss << " ";
            }
        }
        ss << ")";
        return ss.str();
    });
}
