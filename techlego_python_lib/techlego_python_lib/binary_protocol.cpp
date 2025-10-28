#include "pch.h"
#include "binary_protocol.h"

void binary_protocol::init(py::module_& m)
{

    py::class_<h_python_wrap<techlego::h_binary_protocol>>(m, "binary_protocol")
        .def(py::init([](const std::string& ip, int port) {
        auto proto = techlego::create_binary_protocol(str2wstr(ip).c_str(), port);
        h_python_wrap<techlego::h_binary_protocol> res{ proto };
        return res;
    }), "ip"_a, "port"_a);

}
