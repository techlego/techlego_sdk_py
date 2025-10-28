#pragma once
#include "pch.h"

template<typename T>
class h_python_wrap
{
public:
    h_python_wrap()
    {
        m_ins = T::make_shared();
    }

    h_python_wrap(std::shared_ptr<T> ins) : m_ins(ins) {}

    T& value()
    {
        return (*m_ins);
    }

    std::shared_ptr<T> ptr()
    {
        return m_ins;
    }

    std::shared_ptr<T> m_ins;
};


#define U8STR(str) (const char*)u8#str

PYBIND11_MAKE_OPAQUE(std::vector<int>);

inline std::wstring str2wstr(const std::string& utf8str)
{
    return boost::locale::conv::utf_to_utf<wchar_t>(utf8str);
}

inline std::string wstr2str(const std::wstring& str)
{
    return boost::locale::conv::utf_to_utf<char>(str);
}


inline bool pos6d_eq(const techlego::pos6d& p1, const techlego::pos6d& p2)
{
    const double dlim = 1e-6;
    auto b1 = std::abs(p1.m_x - p2.m_x) < dlim;
    auto b2 = std::abs(p1.m_y - p2.m_y) < dlim;
    auto b3 = std::abs(p1.m_z - p2.m_z) < dlim;
    auto b4 = std::abs(p1.m_nx - p2.m_nx) < dlim;
    auto b5 = std::abs(p1.m_ny - p2.m_ny) < dlim;
    auto b6 = std::abs(p1.m_nz - p2.m_nz) < dlim;
    return (b1 && b2 && b3 && b4 && b5 && b6);
}

inline bool pos3d_eq(const techlego::pos3d& p1, const techlego::pos3d& p2)
{
    const double dlim = 1e-6;
    auto b1 = std::abs(p1.m_x - p2.m_x) < dlim;
    auto b2 = std::abs(p1.m_y - p2.m_y) < dlim;
    auto b3 = std::abs(p1.m_z - p2.m_z) < dlim;
    return (b1 && b2 && b3);
}

inline bool pos6f_eq(const techlego::pos6f& p1, const techlego::pos6f& p2) noexcept
{
    const float dlim = 1e-6f;
    auto b1 = std::abs(p1.m_x - p2.m_x) < dlim;
    auto b2 = std::abs(p1.m_y - p2.m_y) < dlim;
    auto b3 = std::abs(p1.m_z - p2.m_z) < dlim;
    auto b4 = std::abs(p1.m_nx - p2.m_nx) < dlim;
    auto b5 = std::abs(p1.m_ny - p2.m_ny) < dlim;
    auto b6 = std::abs(p1.m_nz - p2.m_nz) < dlim;
    return (b1 && b2 && b3 && b4 && b5 && b6);
}


inline bool pos3f_eq(const techlego::pos3f& p1, const techlego::pos3f& p2) noexcept
{
    const float dlim = 1e-6f;
    auto b1 = std::abs(p1.m_x - p2.m_x) < dlim;
    auto b2 = std::abs(p1.m_y - p2.m_y) < dlim;
    auto b3 = std::abs(p1.m_z - p2.m_z) < dlim;

    return (b1 && b2 && b3);
}

inline void  copy(const techlego::rotate_3d& from, Eigen::Matrix3d& to) noexcept
{
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            to(i, j) = from.m_r[i][j];
        }
    }
}





