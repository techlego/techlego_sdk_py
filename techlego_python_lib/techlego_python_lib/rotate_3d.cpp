#include "pch.h"
#include "rotate_3d.h"

void rotate_3d::init(py::module_& m)
{
    py::class_<techlego::rotate_3d>(m, "rotate_3d")
        .def(py::init())
        .def(py::init([](Eigen::Matrix3d mat) {
        techlego::rotate_3d v{};
        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
            {
                v.m_r[i][j] = mat(i, j);
            }
        }
        return v;
    }), "r"_a)
        .def("r_to_np", [](const techlego::rotate_3d& v) {
        Eigen::Matrix3d mat;
        copy(v, mat);
        return mat;
    }, (const char*)u8R"(旋转矩阵转换为numpy格式)")
        .def_readwrite("r", &techlego::rotate_3d::m_r)
        .def("get_angle_between_rotate_3d", &techlego::rotate_3d::get_angle_between_rotate_3d, "r3d"_a, (const char*)u8R"(得到两个旋转姿态之间的绝对旋转角度)")
        .def("to_rpy", [](const techlego::rotate_3d& v) {
        std::array<double, 3> rpy;
        v.to_rpy(rpy);
        return rpy;
    }, (const char*)u8R"(旋转矩阵到欧拉角)")
        .def("from_rpy", [](techlego::rotate_3d& v, std::array<double, 3> rpy) {
        v.from_rpy(rpy);
    }, "rpy"_a, (const char*)u8R"(欧拉角到旋转矩阵)")
        .def("to_quaternion", [](const techlego::rotate_3d& v) {
        std::array<double, 4> qua{};
        v.to_quaternion(qua);
        return qua;
    }, (const char*)u8R"(旋转矩阵转换到四元数)")
        .def("from_quaternion", [](techlego::rotate_3d& v, std::array<double, 4> qua) {
        v.from_quaternion(qua);
    }, "q"_a, (const char*)u8R"(四元数转换到旋转矩阵)")
        .def("to_vector", [](const techlego::rotate_3d& v) {
        std::array<double, 3> vec;
        v.to_vector(vec);
        return vec;
    }, (const char*)u8R"(旋转矩阵转换到旋转向量)")
        .def("from_vector", [](techlego::rotate_3d& v, std::array<double, 3> vec) {
        v.from_vector(vec);
    }, "rpy"_a, (const char*)u8R"(旋转向量换到旋转矩阵)")
        .def("__str__", [](const techlego::rotate_3d& pose) {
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
        ss << ")";
        return ss.str();
    });
}
