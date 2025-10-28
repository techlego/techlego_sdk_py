#include "pch.h"
#include "tree_3f.h"

void tree_3f::init(py::module_& m)
{
    py::class_<h_python_wrap<techlego::h_tree_3f>>(m, "tree_3f")
        .def(py::init([](const bin::vector<techlego::pos3f>& pts) {
        h_python_wrap<techlego::h_tree_3f> res{ pts };
        return res;
    }), "pts"_a)
        .def("build_tree", &h_python_wrap<techlego::h_tree_3f>::build_tree, (const char*)u8R"(构建空间搜索树)")
        .def("knn_search", &h_python_wrap<techlego::h_tree_3f>::knn_search, "query_pt"_a, "k"_a, (const char*)u8R"(k近邻搜索)")
        .def("radius_search", &h_python_wrap<techlego::h_tree_3f>::radius_search, "query_pt"_a, "k"_a, "radius"_a, "sorted"_a, (const char*)u8R"(基于半径的搜索)");

}
