#pragma once
#include "common.hpp"

template<>
class h_python_wrap<techlego::h_mesh>
{
public:
    h_python_wrap() : m_mesh(techlego::h_mesh::make_unique()) {}

    h_python_wrap(bin::unique_ptr<techlego::h_mesh>&& mesh) : m_mesh(std::move(mesh))
    {
        auto vertices = m_mesh->get_vertices();
        m_vertices.resize(vertices.size());
        for (size_t i = 0; i < vertices.size(); ++i)
        {
            const auto& src = vertices[i];
            auto& dst = m_vertices[i];
            dst.m_x = src.m_x;
            dst.m_y = src.m_y;
            dst.m_z = src.m_z;
        }

        auto triangles = m_mesh->get_triangles();
        m_triangles.resize(triangles.size());
        for (size_t i = 0; i < triangles.size(); ++i)
        {
            m_triangles[i] = triangles[i];
        }
    }

    std::vector<techlego::pos3d> m_vertices;
    std::vector<std::array<unsigned, 3>> m_triangles;
    bin::unique_ptr<techlego::h_mesh> m_mesh;
};

class mesh
{
public:
    static void init(py::module_& m);
};

