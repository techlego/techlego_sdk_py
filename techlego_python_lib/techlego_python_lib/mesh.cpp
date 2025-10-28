#include "pch.h"
#include "mesh.h"

void mesh::init(py::module_& m)
{
    py::class_< h_python_wrap<techlego::h_mesh>>(m, "mesh")
        .def(py::init())
        .def_readwrite("vertices", &h_python_wrap<techlego::h_mesh>::m_vertices)
        .def_readwrite("triangles", &h_python_wrap<techlego::h_mesh>::m_triangles);
}
