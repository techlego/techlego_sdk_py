#include "pch.h"
#include "common.hpp"
#include "robot_type.h"
#include "size_t_bvec.h"
#include "int_vec.h"
#include "unsigned_short_bvec.h"
#include "image_info.h"
#include "remove_overlap.h"
#include "rotate_3d.h"
#include "pos6d.h"
#include "pos3f.h"
#include "pos3f_bvec.h"
#include "pos3d.h"
#include "pos6f.h"
#include "pos6d_bvec.h"
#include "pose_3d.h"
#include "pos6f_bvec.h"
#include "double_bvec.h"
#include "int_bvec.h"
#include "binary_protocol.h"
#include "align_res_mod.h"
#include "hand_eye_data.h"
#include "hand_eye_data_res_mod.h"
#include "pose_res_mod.h"
#include "mark_info.h"
#include "mesh.h"
#include "collect_parameters.h"
#include "sensitivity_param.h"
#include "pt_3d_2d.h"
#include "pt_3d_2d_bvec.h"
#include "camera_para.h"
#include "camera_para2.h"
#include "camera_para2_bvec.h"
#include "hand_eye_input.h"
#include "hand_eye_input_bvec.h"
#include "pose_3d_bvec.h"
#include "feature_align_correct_parameters.h"
#include "pose_3d_with_pt.h"
#include "scan3d_client.h"
#include "depth_mapping.h"
#include "depth_mapping_input.h"
#include "valid_pos_normal.h"
#include "tree_3f.h"
#include "base_object_variant.h"

#include "base_object.h"
#include "coordinate.h"
#include "pt_cloud.h"
#include "base_object_shared_ptr_bvec.h"
#include "binding_objects.h"
#include "marks_erasing.h"


void init_am_submodule(py::module_& m);

PYBIND11_MODULE(techlego_sdk, m)
{
    m.doc() = "techlego sdk";

    size_t_bvec::init(m);
    robot_type::init(m);
    int_vec::init(m);
    unsigned_short_bvec::init(m);
    image_info::init(m);
    remove_overlap::init(m);
    rotate_3d::init(m);
    pos6d::init(m);
    pos3f::init(m);
    pos3f_bvec::init(m);
    pos3d::init(m);
    pos6f::init(m);
    pos6d_bvec::init(m);
    pos6f_bvec::init(m);
    pose_3d::init(m);
    double_bvec::init(m);
    int_bvec::init(m);
    binary_protocol::init(m);
    align_res_mod::init(m);
    hand_eye_data::init(m);
    hand_eye_data_res_mod::init(m);
    pose_res_mod::init(m);
    mark_info::init(m);
    mesh::init(m);
    collect_parameters::init(m);
    sensitivity_param::init(m);
    pt_3d_2d::init(m);
    pt_3d_2d_bvec::init(m);
    camera_para::init(m);
    camera_para2::init(m);
    camera_para2_bvec::init(m);
    hand_eye_input::init(m);
    hand_eye_input_bvec::init(m);
    pose_3d_bvec::init(m);
    feature_align_correct_parameters::init(m);
    pose_3d_with_pt::init(m);
    marks_erasing::init(m);

    scan3d_client::init(m);
    depth_mapping::init(m);
    depth_mapping_input::init(m);
    valid_pos_normal::init(m);
    tree_3f::init(m);
    base_object_variant::init(m);
    base_object::init(m);
    coordinate::init(m);
    pt_cloud::init(m);
    base_object_shared_ptr_bvec::init(m);
    binding_objects::init(m);

    m.def("create_binary_protocol", [](const std::string& ip, int port) {
        auto proto = techlego::create_binary_protocol(str2wstr(ip).c_str(), port);
        h_python_wrap<techlego::h_binary_protocol> res{ proto };
        return res;
    }, "ip"_a, "port"_a, (char*)u8R"(创建通讯)");

    m.def("create_coordinates_from_file", [](const std::string& file_name) {
        auto coordinates = techlego::create_coordinates_from_file(str2wstr(file_name).c_str());
        std::vector<h_python_wrap<techlego::h_coordinate>> res{};
        res.reserve(coordinates.m_size);
        for (auto coordinate : coordinates)
        {
            h_python_wrap<techlego::h_coordinate> tmp{};
            tmp.m_ins = coordinate;
            res.emplace_back(tmp);
        }
        return res;
    });

    m.def("create_symmetry_axis_from_file", [](const std::string& file_name) {
        std::pair<bool, techlego::pos6d> res;
        //res.second = pos;
        res.first = techlego::create_symmetry_axis_from_file(str2wstr(file_name).c_str(), res.second);
        return res;
    }, "file_name"_a, (char*)u8R"(从文件中得到对称轴,文件格式为x y z nx ny nz)");

    m.def("equivalent_pose_by_axis", [](const techlego::pos6d& axis1, const techlego::pose_3d& pose1) {
        std::pair<techlego::pos6d, techlego::pose_3d> res;
        techlego::equivalent_pose_by_axis(axis1, pose1, res.first, res.second);
        return res;
    }, "axis1"_a, "pose1"_a, (char*)u8R"(针对具有轴对称的物体,找到等价的旋转平移,保证移动后的旋转轴不发生变化,并且移动的角度最小)");


    m.def("equivalent_pose_by_axis", [](const techlego::pos6d& axis1, const techlego::pose_3d& pose1, const std::optional<techlego::pos3d> test_pt) {
        std::pair<techlego::pos6d, std::vector<techlego::pose_3d_with_pt>> res{};
        techlego::pos6d& axis2 = std::get<techlego::pos6d>(res);
        bin::vector<techlego::pose_3d_with_pt> pts{};
        if (test_pt.has_value())
        {

            auto& pt = *test_pt;
            techlego::equivalent_pose_by_axis(axis1, pose1, &pt, axis2, pts);
        }
        else
        {
            techlego::equivalent_pose_by_axis(axis1, pose1, nullptr, axis2, pts);

        }
        res.second.reserve(pts.m_size);
        for (const auto& pt : pts)
        {
            res.second.emplace_back(pt);
        }
        return res;
    }, "axis1"_a, "pose1"_a, "test_pt"_a, (char*)u8R"(针对具有轴对称的物体,找到等价的指定数量的旋转平移,保证移动后的旋转轴不发生变化)");

    m.def("equivalent_pose_by_axis2", [](const techlego::pos6d& axis1, const techlego::pose_3d& pose1) {
        std::pair<techlego::pos6d, techlego::pose_3d> res;
        techlego::equivalent_pose_by_axis2(axis1, pose1, res.first, res.second);
        return res;
    }, "axis1"_a, "pose1"_a, (char*)u8R"(针对具有轴对称的物体,并且基于旋转轴指定的点,同时具备180°旋转对称,找到等价的旋转平移,保证移动后的旋转轴不发生变化,并且移动的角度最小)");

    m.def("equivalent_pose_by_center", [](const techlego::pos3d& center1, const techlego::pose_3d& pose1) {
        std::pair<techlego::pos3d, techlego::pose_3d> res;
        techlego::equivalent_pose_by_center(center1, pose1, res.first, res.second);
        return res;
    }, "axis1"_a, "pose1"_a, (char*)u8R"(针对具有中心点对称的物体(例如球体),找到等价的旋转平移,保证移动后的中心点不发生变化,并且只做平动,不做转动)");

    m.def("get_rt_by_point_vector_pair", [](const techlego::pos3d& p0, const techlego::pos3d& v0, const techlego::pos3d& p1, const techlego::pos3d& v1) {
        techlego::pose_3d res{};
        techlego::get_rt_by_point_vector_pair(p0, v0, p1, v1, res);
        return res;
    }, "p0"_a, "v0"_a, "p1"_a, "v1"_a, (char*)u8R"(把点和向量移动到新位置,得到变换关系pose,满足:p1=pose.m_r*p0+pose.m_t,v1=pose.m_r*v0)");

    m.def("get_rt_by_point_pair", [](const techlego::pos3d& p0, const techlego::pos3d& p1) {
        techlego::pose_3d res{};
        techlego::get_rt_by_point_pair(p0, p1, res);
        return res;
    }, "p0"_a, "p1"_a, (char*)u8R"(把点移动到新位置,得到变换关系pose,满足:p1=p0+pose.m_t,pose.m_r=I)");

    m.def("calculate_boundary", [](const bin::vector<techlego::pos6f>& inputs, double radius_search, int k_search, float angle_threshold) {
        std::vector<unsigned int> res;
        auto bres = techlego::calculate_boundary(inputs, radius_search, k_search, angle_threshold);
        res.reserve(bres.m_size);
        for (const auto& t : bres)
        {
            res.emplace_back(t);
        }
        return res;
    }, "inputs"_a, "radius_search"_a, "k_search"_a = 0, "angle_threshold"_a = 1.57079632679489661923, (char*)u8R"(计算点云边界)");

    m.def("calculate_curvature", [](const bin::vector<techlego::pos6f>& inputs, double radius_search, int k_search) {
        std::vector<float> res;
        auto bres = techlego::calculate_curvature(inputs, radius_search, k_search);
        res.reserve(bres.m_size);
        for (const auto& t : bres)
        {
            res.emplace_back(t);
        }
        return res;
    }, "inputs"_a, "radius_search"_a, "k_search"_a = 0, (char*)u8R"(计算点云曲率)");


    m.def("read_file", [](const std::string& full_name) {
        std::tuple<std::string, bin::vector<techlego::pos6f>> res;
        auto& emsg = std::get<0>(res);
        auto& points = std::get<1>(res);
        auto m = techlego::read_file(str2wstr(full_name).c_str(), points);
        if (m == nullptr)
        {
            return res;
        }
        emsg = m;
        return res;
    }, "full_name"_a, (char*)u8R"(从文件中读取点云,支持asc,ply,stl,obj,dxf,3ds,ive,osg格式)");

    m.def("write_file", [](const std::string& full_name, const bin::vector<techlego::pos6f>& cloud) {
        std::string res;
        bin::h_span<const techlego::pos6f> point_view = cloud;
        auto m = techlego::write_file(str2wstr(full_name).c_str(), point_view);
        if (m == nullptr)
        {
            return res;
        }
        res = m;
        return res;
    }, "full_name"_a, "cloud"_a, (char*)u8R"(点云写入文件,支持asc,ply.点的顺序可能会发生改变)");


    m.def("write_file", [](const std::string& full_name, const bin::vector<techlego::pos3f>& cloud) {
        std::string res;
        bin::h_span<const techlego::pos3f> point_view = cloud;
        auto m = techlego::write_file(str2wstr(full_name).c_str(), point_view);
        if (m == nullptr)
        {
            return res;
        }
        res = m;
        return res;
    }, "full_name"_a, "cloud"_a, (char*)u8R"(点云写入文件,支持asc,ply.点的顺序可能会发生改变)");

    py::enum_<techlego::create_process_result>(m, "create_process_result")
        .value("FAILED", techlego::create_process_result::m_failed)
        .value("ALREADY_EXIST", techlego::create_process_result::m_already_exist)
        .value("NEW_PROCESS", techlego::create_process_result::m_new_process)
        .export_values();
    init_am_submodule(m);
}


void init_am_submodule(py::module_& m)
{
    py::module_ sub_m = m.def_submodule("am", "algorithm");

    sub_m.def("compute_ordered_point_cloud_normal", [](const techlego::valid_pos_normal& pts, int width, int height) {
        techlego::valid_pos_normal tmp = pts;
        techlego::am::compute_ordered_point_cloud_normal(&tmp, width, height);
        return tmp;
    }, "pts"_a, "width"_a, "height"_a, (char*)u8R"(有序点云计算法向)");

    sub_m.def("enable_memory_leak_report", &techlego::am::enable_memory_leak_report, "enable"_a, (char*)u8R"(是否激活内存泄漏信息输出,默认是激活状态,只针对DEBUG版有效)");

    sub_m.def("enable_memory_leak_trace", &techlego::am::enable_memory_leak_trace, "enable"_a, (char*)u8R"(是否激活内存泄漏追踪,默认是激活状态,只针对DEBUG版有效)");

    sub_m.def("create_techlego_process", [](const std::string& full_path, bool cmd_show) {
        int show = 5;
        int hid = 0;
        int cmd = 0;
        if (cmd_show)
        {
            cmd = show;
        }
        return techlego::am::create_techlego_process(str2wstr(full_path).c_str(), cmd);
    }, "full_pah"_a, "cmd_show"_a, (char*)u8R"(创建techlego的服务进程)");

    sub_m.def("create_techlego_process2", [](const std::string& full_path, bool cmd_show) {
        int show = 5;
        int hid = 0;
        int cmd = 0;
        if (cmd_show)
        {
            cmd = show;
        }
        return techlego::am::create_techlego_process2(str2wstr(full_path).c_str(), cmd);
    }, "full_pah"_a, "cmd_show"_a, (char*)u8R"(创建techlego的服务进程,该函数返回的时候,服务已经正常运行.如果永远不返回,请升级techlego到最新旗舰版本)");

    sub_m.def("get_rt_by_pt_pairs", [](const bin::vector<techlego::pos3f>& pts1, const bin::vector<techlego::pos3f>& pts2, int total) {
        techlego::pose_3d p3d{};
        techlego::am::get_rt_by_pt_pairs(pts1.m_first, pts2.m_first, total, (double(*)[3])p3d.m_r.data(), (double*)p3d.m_t.data());
        return p3d;
    }, "pts1"_a, "pts2"_a, "total"_a, (char*)u8R"(得到旋转矩阵和平移向量m,t, 使得pst1=m*pst2+t最接近)");

    sub_m.def("get_rotate_vector_and_axis_pt", [](const techlego::pose_3d& pose1, const techlego::pose_3d& pose2) {
        std::array<double, 6> res{};
        techlego::am::get_rotate_vector_and_axis_pt(pose1, pose2, res);
        return res;
    }, "pose1"_a, "pose2"_a, (char*)u8R"(如果pose1到pose2只有转动没有平动,该函数将求出pose1到pose2的转轴信息)");



}
