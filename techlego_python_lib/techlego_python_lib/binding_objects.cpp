#include "pch.h"
#include "binding_objects.h"

void binding_objects::init(py::module_& m)
{
    py::class_<h_python_wrap<techlego::h_binding_objects>>(m, "binding_objects")
        .def(py::init())
        .def("get_objects", [](h_python_wrap<techlego::h_binding_objects>& v) {
        bin::vector<std::shared_ptr<techlego::h_base_object>> tmp = v.value().get_objects();
        return tmp;
    }, U8STR(得到绑定的对象集合))
        .def("set_objects", [](h_python_wrap<techlego::h_binding_objects>& v, const bin::vector<std::shared_ptr<techlego::h_base_object>>& objects) {
        v.value().get_objects() = objects;
    }, "objects"_a, U8STR(设置绑定的对象))
        .def("move_to", [](h_python_wrap<techlego::h_binding_objects>& v, const techlego::pose_3d& pose) {
        v.value().move_to(pose);
    }, "pose"_a, U8STR(把绑定的所有对象以位置相对不变的方式通过移动位姿(旋转平移)进行移动, 绑定的所有对象都会做相应的改动));

}
