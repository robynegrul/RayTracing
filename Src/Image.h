#pragma once

#include "rtpch.h"
#include "Table.h"

template <typename T>
class Image
{
public:
    Image() = delete;
    ~Image() = default;

    Image(size_t width, size_t height)
        : m_Width(width)
        , m_Height(height)
    {
        m_Pixels.resize(m_Width * m_Height);
        RecalculateIterators();
    }

    inline void Resize(size_t width, size_t height)
    {
        if (width == m_Width && height == m_Height) {
            return;
        }

        m_Width = width;
        m_Height = height;
        m_Pixels.resize(m_Width * m_Height);
        RecalculateIterators();
    }

    void ExportAsPPM(const std::string& filename) const;

    inline void SetPixels(const std::vector<T>& pixels) {
        m_Pixels.assign(pixels.begin(), pixels.end());
    }

    void Clear() {
        std::fill(m_Pixels.begin(), m_Pixels.end(), T{});
    }

    inline size_t GetWidth() const { return m_Width; }
    inline size_t GetHeight() const { return m_Height; }

    inline const T& GetPixel(size_t x, size_t y) const { return m_Pixels[x + y * m_Width]; }
    inline const std::vector<T>& GetPixels() const { return m_Pixels; }

    inline const std::vector<size_t>& GetHorizontalIterator() const { return m_HorizontalIterator; }
    inline const std::vector<size_t>& GetVerticalIterator() const { return m_VerticalIterator; }

    T& operator[](const std::pair<size_t, size_t>& xy) { return m_Pixels[xy.first + xy.second * m_Width]; }
private:
    inline void RecalculateIterators()
    {
        m_HorizontalIterator.resize(m_Width);
        for (size_t i = 0; i < m_Width; ++i) {
            m_HorizontalIterator[i] = i;
        }
        m_VerticalIterator.resize(m_Height);
        for (size_t i = 0; i < m_Height; ++i) {
            m_VerticalIterator[i] = i;
        }
    }
private:
    size_t m_Width;
    size_t m_Height;
    std::vector<T> m_Pixels;

    std::vector<size_t> m_HorizontalIterator;
    std::vector<size_t> m_VerticalIterator;
};
