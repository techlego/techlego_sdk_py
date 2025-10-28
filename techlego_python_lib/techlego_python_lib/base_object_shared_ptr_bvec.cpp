#include "pch.h"
#include "base_object_shared_ptr_bvec.h"
#include "base_object_variant.h"
#include "base_object.h"
#include "coordinate.h"
#include "pt_cloud.h"

template<typename It>
struct bin_vector_base_object_shared_ptr_py_it
{
    using iterator = bin_vector_base_object_shared_ptr_py_it;
    bin_vector_base_object_shared_ptr_py_it(It it) : m_it(it) {};

    h_python_wrap<techlego::h_base_object> operator*() noexcept
    {
        auto& ref_val = *m_it;
        h_python_wrap<techlego::h_base_object> res{};
        res.m_ins = ref_val;
        return res;
    }



    h_python_wrap<techlego::h_base_object> operator[](const size_t index) noexcept
    {
        auto& ref_val = *m_it;
        h_python_wrap<techlego::h_base_object> res{};
        res.m_ins = ref_val;
        return res;
    }

    iterator& operator++() noexcept
    {
        ++m_it;
        return *this;
    }

    iterator operator++(int) noexcept
    {
        auto tmp = *this;
        ++tmp.m_it;
        return tmp;
    }

    //iterator& operator+=(const size_t count) noexcept
    //{
    //    m_ptr = pointer_offset(m_ptr, count * m_object_size);
    //    assert(m_ptr <= m_end && "out of range");
    //    return *this;
    //}

    iterator operator+(const size_t count) noexcept
    {
        iterator tmp = *this;
        tmp.m_it = tmp.m_it + count;
        return tmp;
    }

    //friend修饰的是全局函数,如何参数中出现"自己",同时起到全局声明的作用
    friend iterator operator+(const size_t count, iterator next) noexcept
    {
        iterator next = *this;
        next.m_it = next.m_it + count;
        return next;
    }

    //iterator& operator--() noexcept
    //{
    //    m_ptr = pointer_offset(m_ptr, -m_object_size);
    //    assert(m_ptr >= m_first && "out of range");
    //    return *this;
    //}

    //iterator operator--(int) noexcept
    //{
    //    iterator tmp = *this;
    //    --(*this);
    //    return tmp;
    //}

    //iterator& operator-=(const difference_type count) noexcept
    //{
    //    m_ptr = pointer_offset(m_ptr, -1 * count * m_object_size);
    //    assert(m_ptr >= m_first && "out of range");
    //    return *this;
    //}

    //iterator operator-(const difference_type count) noexcept
    //{
    //    auto tmp = *this;
    //    tmp -= (count);
    //    return tmp;
    //}

    friend bool operator== (const iterator& a, const iterator& b) noexcept
    {
        return a.m_it == b.m_it;
    };

    friend bool operator!= (const iterator& a, const iterator& b) noexcept
    {
        return a.m_it != b.m_it;
    };
    It m_it;
};


void base_object_shared_ptr_bvec::init(py::module_& m)
{
    py::class_<bin::vector<std::shared_ptr<techlego::h_base_object>>>(m, "base_object_shared_ptr_bvec")
        .def(py::init<>())
        .def("clear", &bin::vector<std::shared_ptr<techlego::h_base_object>>::clear)
        .def("pop_back", &bin::vector<std::shared_ptr<techlego::h_base_object>>::pop_back)
        .def("emplace_back", [](bin::vector<std::shared_ptr<techlego::h_base_object>>& v, const h_python_wrap<techlego::h_coordinate>& coordinate, const base_object_variant& p) {
        auto* ptr = std::get<techlego::h_base_object*>(p.m_ptr);
        std::shared_ptr<techlego::h_base_object> tmp(coordinate.m_ins, ptr);
        v.emplace_back(tmp);
    }, "coordinate"_a, "p"_a)
        .def("__add__", [](bin::vector<std::shared_ptr<techlego::h_base_object>>& v, const h_python_wrap<techlego::h_coordinate>& coordinate, const base_object_variant& p) {
        auto* ptr = std::get<techlego::h_base_object*>(p.m_ptr);
        std::shared_ptr<techlego::h_base_object> tmp(coordinate.m_ins, ptr);
        v.emplace_back(tmp);
    }, "coordinate"_a, "p"_a)
        .def("__setitem__", [](bin::vector<std::shared_ptr<techlego::h_base_object>>& v, size_t key, const h_python_wrap<techlego::h_coordinate>& coordinate, const base_object_variant& p) {
        auto* ptr = std::get<techlego::h_base_object*>(p.m_ptr);
        std::shared_ptr<techlego::h_base_object> tmp(coordinate.m_ins, ptr);
        v[key] = tmp;
    })
        // pt_cloud
        .def("emplace_back", [](bin::vector<std::shared_ptr<techlego::h_base_object>>& v, const h_python_wrap<techlego::h_pt_cloud>& pt_cloud, const base_object_variant& p) {
        auto* ptr = std::get<techlego::h_base_object*>(p.m_ptr);
        std::shared_ptr<techlego::h_base_object> tmp(pt_cloud.m_ins, ptr);
        v.emplace_back(tmp);
    }, "pt_cloud"_a, "p"_a)
        .def("__add__", [](bin::vector<std::shared_ptr<techlego::h_base_object>>& v, const h_python_wrap<techlego::h_pt_cloud>& pt_cloud, const base_object_variant& p) {
        auto* ptr = std::get<techlego::h_base_object*>(p.m_ptr);
        std::shared_ptr<techlego::h_base_object> tmp(pt_cloud.m_ins, ptr);
        v.emplace_back(tmp);
    }, "pt_cloud"_a, "p"_a)
        .def("__setitem__", [](bin::vector<std::shared_ptr<techlego::h_base_object>>& v, size_t key, const h_python_wrap<techlego::h_pt_cloud>& pt_cloud, const base_object_variant& p) {
        auto* ptr = std::get<techlego::h_base_object*>(p.m_ptr);
        std::shared_ptr<techlego::h_base_object> tmp(pt_cloud.m_ins, ptr);
        v[key] = tmp;
    })
        
        .def("__getitem__", [](const bin::vector<std::shared_ptr<techlego::h_base_object>>& v, size_t key) {
        h_python_wrap<techlego::h_base_object> tmp;
        tmp.m_ins = v[key];
        return tmp;
    })
        .def("__len__", [](const bin::vector<std::shared_ptr<techlego::h_base_object>>& v) { return v.m_size; })
        .def("__iter__", [](bin::vector<std::shared_ptr<techlego::h_base_object>>& v) {
        auto it_begin = v.begin();
        auto it_end = v.end();
        bin_vector_base_object_shared_ptr_py_it<decltype(it_begin)> be(it_begin);
        bin_vector_base_object_shared_ptr_py_it<decltype(it_end)> en(it_end);
        return py::make_iterator(be, en);
    }, py::keep_alive<0, 1>());
}
