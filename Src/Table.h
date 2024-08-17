#pragma once

#include "rtpch.h"

template <typename T>
class Table
{
public:
    Table(size_t width, size_t height)
        : m_Width(width)
        , m_Height(height)
        , m_Data(width * height)
    {}

    const T& At(size_t x, size_t y) const { return m_Data[x + y * m_Width]; }
    const std::vector<T>& GetData() const { return m_Data; }

    size_t GetWidth() const { return m_Width; }
    size_t GetHeight() const { return m_Height; }

    void Resize(size_t width, size_t height);
    void Clear() { std::fill(m_Data.begin(), m_Data.end(), T{}); }

    T& operator[](std::pair<size_t, size_t>&& pos) { return m_Data[pos.first + pos.second * m_Width]; }
private:
    size_t m_Width;
    size_t m_Height;
    std::vector<T> m_Data;
};

template <typename T>
inline void Table<T>::Resize(size_t width, size_t height)
{
    if (width == m_Width && height == m_Height) {
        return;
    }

    m_Width = width;
    m_Height = height;
    m_Data.resize(width * height);
}
