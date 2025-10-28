#include "pch.h"
#include "sensitivity_param.h"

void sensitivity_param::init(py::module_& m)
{
    py::class_< h_python_wrap<techlego::h_sensitivity_param>>(m, "sensitivity_param")
        .def(py::init())
        .def_property("sensitivity", &h_python_wrap<techlego::h_sensitivity_param>::get_sensitivity, &h_python_wrap<techlego::h_sensitivity_param>::set_sensitivity)
        .def_property("max_angle", &h_python_wrap<techlego::h_sensitivity_param>::get_max_angle, &h_python_wrap<techlego::h_sensitivity_param>::set_max_angle)
        .def_property("remove_fake_points", &h_python_wrap<techlego::h_sensitivity_param>::get_remove_fake_points, &h_python_wrap<techlego::h_sensitivity_param>::set_remove_fake_points)
        .def_property("focus_level", &h_python_wrap<techlego::h_sensitivity_param>::get_focus_level, &h_python_wrap<techlego::h_sensitivity_param>::set_focus_level)
        .def_property("camera_sensitivity", &h_python_wrap<techlego::h_sensitivity_param>::get_camera_sensitivity, &h_python_wrap<techlego::h_sensitivity_param>::set_camera_sensitivity)
        .def_property("low_gray_value", &h_python_wrap<techlego::h_sensitivity_param>::get_low_gray_value, &h_python_wrap<techlego::h_sensitivity_param>::set_low_gray_value)
        .def_property("high_gray_value", &h_python_wrap<techlego::h_sensitivity_param>::get_high_gray_value, &h_python_wrap<techlego::h_sensitivity_param>::set_high_gray_value)
        .def_property("allow_overexposure", &h_python_wrap<techlego::h_sensitivity_param>::get_allow_overexposure, &h_python_wrap<techlego::h_sensitivity_param>::set_allow_overexposure);

}
