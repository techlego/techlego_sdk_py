#pragma once
#include "common.hpp"
#include "size_t_bvec.h"

template<>
class h_python_wrap<techlego::h_tree_3f>
{
public:
    h_python_wrap(const bin::vector<techlego::pos3f>& pts) : m_prop(techlego::h_tree_3f::make_unique(pts)) {}

    h_python_wrap(bin::unique_ptr<techlego::h_tree_3f>&& prop) : m_prop(std::move(prop)) {}

    bool build_tree()
    {
        return m_prop->build_tree();
    }

    bin::vector<size_t> knn_search(techlego::pos3f query_pt, unsigned int k) const
    {
        return m_prop->knn_search(query_pt, k);
    }

    bin::vector<size_t> radius_search(techlego::pos3f query_pt, int k, float radius, bool sorted) const
    {
        return m_prop->radius_search(query_pt, k, radius, sorted);
    }

    bin::unique_ptr<techlego::h_tree_3f> m_prop;
};

class tree_3f
{
public:
    static void init(py::module_& m);
};

