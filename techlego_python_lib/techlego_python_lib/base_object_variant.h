#pragma once
#include "common.hpp"

class base_object_variant
{
public:
    static void init(py::module_& m);
    std::variant<techlego::h_base_object*, techlego::h_coordinate*, techlego::h_pt_cloud*> m_ptr{  };
};

