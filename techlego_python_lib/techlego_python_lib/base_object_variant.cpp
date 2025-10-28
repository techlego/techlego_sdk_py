#include "pch.h"
#include "base_object_variant.h"

void base_object_variant::init(py::module_& m)
{
    py::class_<base_object_variant>(m, "base_object_variant")
        .def(py::init());
}
