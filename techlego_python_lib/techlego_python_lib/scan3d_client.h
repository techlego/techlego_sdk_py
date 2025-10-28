#pragma once
#include "common.hpp"
#include "robot_type.h"
#include "int_vec.h"
#include "image_info.h"
#include "remove_overlap.h"
#include "rotate_3d.h"
#include "pos6d.h"
#include "pos3f.h"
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
#include "marks_erasing.h"

template<>
class h_python_wrap<techlego::h_scan3d_client>
{
public:
    h_python_wrap()
    {
    }

    h_python_wrap(std::shared_ptr<techlego::h_binary_protocol> proto)
    {
        m_ins = techlego::h_scan3d_client::make_shared(proto);
    }

    h_python_wrap(std::shared_ptr<techlego::h_scan3d_client> ins) : m_ins(ins) {}

    std::tuple<bool, bin::vector < techlego::pos6f>> scan_and_get_data()
    {
        std::tuple<bool, bin::vector < techlego::pos6f>> res;
        auto& valid = std::get<bool>(res);
        auto& vec = std::get< bin::vector < techlego::pos6f>>(res);
        valid = m_ins->scan_and_get_data(vec);
        return res;
    }

    std::vector< h_python_wrap<techlego::h_image_info>> get_camera_data()
    {
        bin::vector_h<techlego::h_image_info> tmp;
        m_ins->get_camera_data(tmp);
        std::vector< h_python_wrap<techlego::h_image_info>> res;
        for (size_t i = 0; i < tmp.m_size; ++i)
        {
            res.emplace_back(tmp[i]);
        }
        return res;
    }

    h_python_wrap<techlego::h_image_info> get_single_camera_data(int camera_index)
    {
        auto tmp = techlego::h_image_info::make_unique();
        m_ins->get_single_camera_data(*tmp, (char)camera_index);
        h_python_wrap<techlego::h_image_info> res(*tmp);
        return res;
    }

    bool create_project(const std::string& path, const std::string& name)
    {
        return m_ins->create_project(path.c_str(), name.c_str());
    }


    bool start_scan()
    {
        return m_ins->start_scan();
    }

    bool process_data()
    {
        return m_ins->process_data();
    }

    void export_point_cloud_file(const std::string& fullpath)
    {
        m_ins->export_point_cloud_file(fullpath.c_str());
    }


    bool open_project(const std::string& fullpath)
    {
        return m_ins->open_project(fullpath.c_str());
    }

    bin::vector<techlego::pos6d>get_scan_data_by_index(short index)
    {
        bin::vector_h<techlego::h_point_info> point_info;
        m_ins->get_scan_data_by_index(point_info, index);
        bin::vector<techlego::pos6d> points;
        points.resize(point_info.m_size);
        for (size_t i = 0; i < point_info.m_size; ++i)
        {
            auto& info = point_info[i];
            bin::vector<double> point_data;
            info.get_point_info(point_data);
            points[i].m_x = point_data[0];
            points[i].m_y = point_data[1];
            points[i].m_z = point_data[2];
            points[i].m_nx = point_data[3];
            points[i].m_ny = point_data[4];
            points[i].m_nz = point_data[5];
        }
        return points;
    }

    bool open_camera(short index)
    {
        return m_ins->open_camera((char)index);
    }

    void close_camera()
    {
        m_ins->close_camera();
    }

    bool get_camera_state()
    {
        return m_ins->get_camera_state();
    }

    bin::vector<techlego::pos6d> get_scan_data_all()
    {
        bin::vector_h<techlego::h_point_info> point_info;
        m_ins->get_scan_data_all(point_info);
        bin::vector<techlego::pos6d> points;
        points.resize(point_info.m_size);
        for (size_t i = 0; i < point_info.m_size; ++i)
        {
            auto& info = point_info[i];
            bin::vector<double> point_data;
            info.get_point_info(point_data);
            points[i].m_x = point_data[0];
            points[i].m_y = point_data[1];
            points[i].m_z = point_data[2];
            points[i].m_nx = point_data[3];
            points[i].m_ny = point_data[4];
            points[i].m_nz = point_data[5];
        }
        return points;
    }

    bool set_project_mode(int ctrl_code)
    {
        return m_ins->set_project_mode((char)ctrl_code);
    }

    void set_feature_mark_diameters(double min, double max)
    {
        m_ins->set_feature_mark_diameters(min, max);
    }

    void set_cameras_anti_shake_level(int level)
    {
        m_ins->set_cameras_anti_shake_level((char)level);
    }

    int get_total_scan_groups()
    {
        return static_cast<int>(m_ins->get_total_scan_groups());
    }

    void delete_all_scan_groups()
    {
        m_ins->delete_all_scan_groups();
    }

    bool delete_scan_groups(std::vector<short> indices)
    {
        return m_ins->delete_scan_groups(indices);
    }


    void set_camera_brightness(int level)
    {
        m_ins->set_camera_brightness((char)level);
    }


    bin::vector<techlego::pos6d> get_feature_data()
    {
        bin::vector_h<techlego::h_point_info> point_info;
        m_ins->get_feature_data(point_info);
        bin::vector<techlego::pos6d> points;
        points.resize(point_info.m_size);
        for (size_t i = 0; i < point_info.m_size; ++i)
        {
            auto& info = point_info[i];
            bin::vector<double> point_data;
            info.get_point_info(point_data);
            points[i].m_x = point_data[0];
            points[i].m_y = point_data[1];
            points[i].m_z = point_data[2];
            points[i].m_nx = point_data[3];
            points[i].m_ny = point_data[4];
            points[i].m_nz = point_data[5];
        }
        return points;
    }

    bin::vector<techlego::pos6d> get_last_feature_data()
    {
        bin::vector_h<techlego::h_point_info> point_info;
        m_ins->get_last_feature_data(point_info);
        bin::vector<techlego::pos6d> points;
        points.resize(point_info.m_size);
        for (size_t i = 0; i < point_info.m_size; ++i)
        {
            auto& info = point_info[i];
            bin::vector<double> point_data;
            info.get_point_info(point_data);
            points[i].m_x = point_data[0];
            points[i].m_y = point_data[1];
            points[i].m_z = point_data[2];
            points[i].m_nx = point_data[3];
            points[i].m_ny = point_data[4];
            points[i].m_nz = point_data[5];
        }
        return points;
    }

    bin::vector<techlego::pos6f> get_last_scan_data_binary()
    {
        bin::vector<techlego::pos6f> points;
        m_ins->get_last_scan_data_binary(points);

        return points;
    }

    void set_mesh_parameters(signed char mesh_connect,
        signed char points_noise, int remove_small_components,
        int filling_hole, const signed char smooth_level,
        signed char sharp_level, signed char delete_percentage,
        double fill_mark)
    {
        m_ins->set_mesh_parameters(mesh_connect,
            points_noise, remove_small_components,
            filling_hole, smooth_level,
            sharp_level, delete_percentage,
            fill_mark);

    }

    void set_mesh_parameters2(char enable_absolute, int filling_hole, int refine, int smooth_level)
    {
        m_ins->set_mesh_parameters2(enable_absolute, filling_hole, refine, smooth_level);
    }


    void export_mesh_file(const std::string& fullpath)
    {
        m_ins->export_mesh_file(fullpath.c_str());
    }

    h_python_wrap<techlego::h_mesh> export_mesh_file2(const std::string& fullpath)
    {
        auto mesh = techlego::h_mesh::make_unique();
        m_ins->export_mesh_file2(str2wstr(fullpath).c_str(), *mesh);
        h_python_wrap<techlego::h_mesh> res(std::move(mesh));
        return res;
    }

    void main_window_show(bool is_show)
    {
        int cmd{ 0 };
        if (is_show)
        {
            cmd = 5;
        }
        m_ins->main_window_show(cmd);
    }

    void main_window_close()
    {
        m_ins->main_window_close();
    }

    void export_window_show()
    {
        m_ins->export_window_show();
    }

    bool export_window_close()
    {
        return m_ins->export_window_close();
    }

    void export_window_set_remove_overlap(h_python_wrap<techlego::h_remove_overlap>& ro)
    {
        m_ins->export_window_set_remove_overlap(*ro.m_prop);
    }

    void start_scan_by_index(int index)
    {
        m_ins->start_scan_by_index(static_cast<short>(index));
    }

    void start_scan_by_index_after_project_light(int index)
    {
        m_ins->start_scan_by_index_after_project_light(static_cast<short>(index));
    }

    void get_scan_data_with_pixel_pos_by_index(bin::vector<double>& pt_clouds_with_pixel, int index)
    {
        m_ins->get_scan_data_with_pixel_pos_by_index(pt_clouds_with_pixel, static_cast<short>(index));
    }

    void save_project()
    {
        m_ins->save_project();
    }

    void free_mode_turntable_move(double degree, bool is_x)
    {
        m_ins->free_mode_turntable_move(degree, is_x);
    }

    void free_mode_no_marker_scan(bool is_turntable, int robot_type, std::string ip, int port)
    {
        m_ins->free_mode_no_marker_scan(is_turntable, (char)robot_type, ip.c_str(), port);
    }

    void free_mode_marker_scan(bool is_turntable, int robot_type, std::string ip, int port)
    {
        m_ins->free_mode_marker_scan(is_turntable, (char)robot_type, ip.c_str(), port);
    }

    bool free_mode_connect_robot(techlego::robot_type type, std::string ip, int port)
    {
        return m_ins->free_mode_connect_robot((techlego::robot_type)type, ip.c_str(), port);
    }

    void move_robot_by_robot_six_angle(const bin::vector<double>& pos, bool as_line)
    {
        m_ins->move_robot_by_robot_six_angle(pos, as_line);
    }

    void move_robot_by_robot_pos_and_orientation(const bin::vector<double>& ori_xyz, const bin::vector<double>& ref_pos, bool as_line)
    {
        m_ins->move_robot_by_robot_pos_and_orientation(ori_xyz, ref_pos, as_line);
    }

    bool start_scan_return_after_project_light()
    {
        return m_ins->start_scan_return_after_project_light();
    }

    void wait_for_scan_finished()
    {
        m_ins->wait_for_scan_finished();
    }

    void set_feature_align_parameters(double model_sampling, double scene_sampling,
        short classification_angle, double search_ratio, double model_curvature_sampling,
        double scene_curvature_sampling)
    {
        m_ins->set_feature_align_parameters(model_sampling, scene_sampling,
            classification_angle, search_ratio, model_curvature_sampling,
            scene_curvature_sampling);
    }

    void load_feature_align_data_from_project(bool reserved_groups_info, bool as_reference)
    {
        m_ins->load_feature_align_data_from_project(reserved_groups_info, as_reference);
    }

    bool load_feature_align_data_from_memory(const bin::vector<techlego::pos6f>& points, bool as_reference)
    {
        return m_ins->load_feature_align_data_from_memory(points, as_reference);
    }

    bool load_feature_align_data_from_file(const std::string& points_cloud_file, bool as_reference)
    {
        return m_ins->load_feature_align_data_from_file(str2wstr(points_cloud_file).c_str(), as_reference);
    }

    bin::vector<double> feature_align()
    {
        bin::vector<double> res;
        m_ins->feature_align(res);
        return res;
    }

    align_res feature_align2()
    {
        align_res res{};

        res.m_valid = m_ins->feature_align(res.m_pose, res.m_error, res.m_indices);

        return res;
    }

    void set_feature_align_correct_parameters(const h_python_wrap<techlego::h_feature_align_correct_parameters>& p)
    {
        m_ins->set_feature_align_correct_parameters(*p.m_ins);
    }

    align_res icp_align(const std::vector<techlego::pose_3d>& initial_poses)
    {
        align_res res{};
        res.m_valid = m_ins->icp_align(initial_poses, res.m_pose, res.m_error, res.m_indices);
        return res;
    }

    void convert_align_data_to_scan_groups()
    {
        m_ins->convert_align_data_to_scan_groups();
    }

    void merge_project(std::string project_name)
    {
        m_ins->merge_project(str2wstr(project_name).c_str());
    }

    void replace_scan_data_by_index_without_rt(const short group_index, const bin::vector<techlego::pos6f>& pt_clouds)
    {
        m_ins->replace_scan_data_by_index_without_rt(group_index, pt_clouds, {});
    }

    void auto_scan_by_turntable(short degree)
    {
        m_ins->auto_scan_by_turntable(degree);
    }

    void set_camera_calibration_para(const int rows, const int columns, const double temperature,
        const double x_size, const double y_size, const double thermal_factor,
        const bool use_calibration_file, const std::string& calibration_file_path,
        const std::string& finetune_file_path)
    {
        m_ins->set_camera_calibration_para(rows, columns, temperature, x_size, y_size, thermal_factor, use_calibration_file, calibration_file_path.c_str(), finetune_file_path.c_str());
    }

    bool calibration_by_index(unsigned int index)
    {
        return m_ins->calibration_by_index((unsigned char)index);
    }

    void calibration_resolve(bool is_wait_finish)
    {
        m_ins->calibration_resolve(is_wait_finish);
    }

    void change_point_clouds_coordinate_by_index(short index, bin::vector<double> q4_xyz,
        const std::string& handy_eye_file)
    {
        m_ins->change_point_clouds_coordinate_by_index(index, q4_xyz, handy_eye_file.c_str());
    }

    void change_point_clouds_coordinate_by_index2(short index, bin::vector<double> q4_xyz)
    {
        m_ins->change_point_clouds_coordinate_by_index2(index, { q4_xyz.m_first, sizeof(double), 7 });
    }

    void load_hand_eye_file(const std::string& handy_eye_file)
    {
        m_ins->load_hand_eye_file(str2wstr(handy_eye_file).c_str());
    }

    hand_eye_data_res  get_current_hand_eye_calibrate_data()
    {
        hand_eye_data_res res{};
        res.m_valid = m_ins->get_current_hand_eye_calibrate_data(res.m_data);
        return res;
    }

    void reset_rotations()
    {
        m_ins->reset_rotations();
    }

    void set_reset_pos_after_scan(bool b)
    {
        m_ins->set_reset_pos_after_scan(b);
    }

    bin::vector<double> get_turntable_pos()
    {
        bin::vector<double> res;
        m_ins->get_turntable_pos(res);
        return res;
    }

    pose_res manual_align_window_get_result()
    {
        pose_res res{};
        res.m_valid = m_ins->manual_align_window_get_result(res.m_pose);
        return res;
    }

    void turntable_move_to_zero(bool is_x)
    {
        m_ins->turntable_move_to_zero(is_x);
    }

    std::vector<h_python_wrap<techlego::h_mark_info>> get_mark_data()
    {
        bin::vector_h<techlego::h_mark_info> infos;
        m_ins->get_mark_data(infos);
        std::vector<h_python_wrap<techlego::h_mark_info>> res;
        res.reserve(infos.m_size);
        for (size_t i = 0; i < infos.m_size; ++i)
        {
            res.emplace_back(infos[i]);
        }
        return res;
    }

    bin::vector<double> get_camera_rt_by_group_index(short index)
    {
        bin::vector<double> res;
        res.resize(12, 0);
        m_ins->get_camera_rt_by_group_index(index, { res.m_first, sizeof(double), 12 });
        return res;
    }

    void select_isolated_points(int level)
    {
        m_ins->select_isolated_points(static_cast<unsigned char>(level));
    }

    bin::vector<techlego::pos6f> get_select_points()
    {
        auto buf = techlego::h_buffer::make_unique();
        auto pos = m_ins->get_select_points(*buf);
        bin::vector<techlego::pos6f> res;
        res.reserve(pos.size());
        for (size_t i = 0; i < pos.size(); ++i)
        {
            res.emplace_back(pos[i]);
        }
        return res;
    }

    void remove_selected_points()
    {
        m_ins->remove_selected_points();
    }

    void collect_params_window_set(const h_python_wrap<techlego::h_collect_parameters>& cp)
    {
        m_ins->collect_params_window_set(*cp.m_prop);
    }

    void set_highest_sensitivity()
    {
        m_ins->set_highest_sensitivity();
    }

    h_python_wrap<techlego::h_sensitivity_param> get_sensitivity_param()
    {
        h_python_wrap<techlego::h_sensitivity_param> res;
        m_ins->get_sensitivity_param(*res.m_prop);
        return res;
    }

    void set_sensitivity_param(const h_python_wrap<techlego::h_sensitivity_param>& param)
    {
        m_ins->set_sensitivity_param(*param.m_prop);
    }

    bin::vector<double> get_robot_pos()
    {
        bin::vector<double> res;
        m_ins->get_robot_pos(res);
        return res;
    }

    bin::vector<double> get_robot_pos_by_index(unsigned short group_index)
    {
        bin::vector<double> res;
        m_ins->get_robot_pos_by_index(res, group_index);
        return res;
    }

    std::pair<bool, techlego::pose_3d> robot_joint_pos_to_orientation(const std::vector<double>& input)
    {
        std::pair<bool, techlego::pose_3d> res{};
        res.first = m_ins->robot_joint_pos_to_orientation(input, res.second);
        return res;
    }


    bool move_robot_to_pose(const techlego::pose_3d& pose, const std::vector<double>& ref_pos, bool as_line)
    {
        return m_ins->move_robot_to_pose(pose, ref_pos, as_line);
    }

    bool move_robot_to_pose(const techlego::pose_3d& pose, bool as_line)
    {
        return m_ins->move_robot_to_pose(pose, as_line);
    }

    bool scan_to_reference()
    {
        return m_ins->scan_to_reference();
    }

    bool scan_marks_to_reference(bool coded)
    {
        return m_ins->scan_marks_to_reference(coded);
    }

    bool has_unalign_group()
    {
        return m_ins->has_unalign_group();
    }

    bool set_robot_global_end_max_line_speed(double max_speed)
    {
        return m_ins->set_robot_global_end_max_line_speed(max_speed);
    }

    bool set_robot_global_end_max_angle_speed(double max_speed)
    {
        return m_ins->set_robot_global_end_max_angle_speed(max_speed);
    }

    void set_silent_mode()
    {
        m_ins->set_silent_mode();
    }

    pose_res robot_calibrate_compute_rt()
    {
        pose_res res{  };
        res.m_valid = m_ins->robot_calibrate_compute_rt(res.m_pose);
        return res;
    }

    pose_res robot_calibrate_compute_rt2(const techlego::pose_3d& rt1, const techlego::pose_3d& rt2)
    {
        pose_res res{  };
        res.m_valid = m_ins->robot_calibrate_compute_rt2(res.m_pose, rt1, rt2);
        return res;
    }

    bool robot_calibrate_project_by_rt()
    {
        return m_ins->robot_calibrate_project_by_rt();
    }

    bool robot_calibrate_hand_eye_by_rt()
    {
        return m_ins->robot_calibrate_hand_eye_by_rt();
    }

    std::tuple<bool, bin::vector<techlego::camera_para2>> get_camera_calibration_intrinsic_parameters(unsigned short group_index)
    {
        std::tuple<bool, bin::vector<techlego::camera_para2>> res{};
        auto& valid = std::get<bool>(res);
        auto& vec = std::get<bin::vector<techlego::camera_para2>>(res);
        vec.resize(2);
        valid = m_ins->get_camera_calibration_intrinsic_parameters({ vec.m_first, sizeof(techlego::camera_para2), 2 }, group_index);
        return res;
    }

    std::tuple<bool, techlego::pose_3d> get_camera_calibration_extrinsic_parameters(unsigned short group_index)
    {
        std::tuple<bool, techlego::pose_3d> res{};
        auto& valid = std::get<bool>(res);
        auto& pose = std::get<techlego::pose_3d>(res);
        valid = m_ins->get_camera_calibration_extrinsic_parameters(pose, group_index);
        return res;
    }

    bool do_hand_eye_calibrate(const bin::vector<techlego::hand_eye_input>& input, bool eye_in_hand)
    {
        if (input.m_size < 5)
        {
            return false;
        }
        return m_ins->do_hand_eye_calibrate({ input.m_first, sizeof(techlego::hand_eye_input), 5 }, eye_in_hand);
    }


    bool save_hand_eye_calibrate(const std::string& full_name)
    {
        return m_ins->save_hand_eye_calibrate(str2wstr(full_name).c_str());
    }

    std::string get_guid_by_group_index(unsigned short group_index)
    {
        auto buf = techlego::h_buffer::make_unique();
        m_ins->get_guid_by_group_index(group_index, *buf);
        return buf->get_data();
    }

    bin::vector<techlego::pose_3d> get_calibration_target_rt_to_left_camera()
    {
        return m_ins->get_calibration_target_rt_to_left_camera();
    }

    void moving_data_to_scan_group(bool from_reference)
    {
        m_ins->moving_data_to_scan_group(from_reference);
    }

    void reset_error_msg()
    {
        m_ins->reset_error_msg();
    }

    std::string get_error_msg()
    {
        auto buf = techlego::h_buffer::make_unique();
        m_ins->get_error_msg(*buf);
        return buf->get_data();
    }

    std::tuple<bool, double> get_camera_temperature(unsigned int camera_index)
    {
        std::tuple<bool, double> res{};
        auto& valid = std::get<bool>(res);
        auto& temperature = std::get<double>(res);
        valid = m_ins->get_camera_temperature((unsigned char)camera_index, temperature);
        return res;
    }

    bool bind_robot_pose_to_scaned_group(unsigned short group_index)
    {
        return m_ins->bind_robot_pose_to_scaned_group(group_index);
    }

    bool collect_marks_only(bool detect_coded)
    {
        return m_ins->collect_marks_only(detect_coded);
    }

    bin::vector<double> get_turntable_pos_by_index( unsigned short group_index)
    {
        bin::vector<double> res;
        m_ins->get_turntable_pos_by_index(res, group_index);
        return res;
    }

    void export_window_set_marks_erasing(const h_python_wrap<techlego::h_marks_erasing>& param)
    {
        m_ins->export_window_set_marks_erasing(*param.m_prop);
    }

    bin::vector<techlego::pos6f> get_robot_based_all_point_cloud2(std::vector<short> index, std::vector<techlego::pose_3d> mp)
    {
        return m_ins->get_robot_based_all_point_cloud2(index, mp);
    }





    techlego::h_scan3d_client& value()
    {
        return (*m_ins);
    }

    std::shared_ptr<techlego::h_scan3d_client> ptr()
    {
        return m_ins;
    }

    std::shared_ptr<techlego::h_scan3d_client> m_ins;
};

class scan3d_client
{
public:
    static void init(py::module_& m);
};

