#include "Image.h"

#include <glm/glm.hpp>

template <>
void Image<glm::vec4>::ExportAsPPM(const std::string& filename) const
{
    std::ofstream file(filename);

    std::println(file, "P3");
    std::println(file, "{} {}", m_Width, m_Height);
    std::println(file, "255");

    for (size_t y = 1; y <= m_Height; ++y) {
        for (size_t x = 0; x < m_Width; ++x) {
            glm::vec4 pixel = GetPixel(x, m_Height - y) * 255.0f;
            const uint8_t r = static_cast<const uint8_t>(glm::clamp(pixel.r, 0.0f, 255.0f));
            const uint8_t g = static_cast<const uint8_t>(glm::clamp(pixel.g, 0.0f, 255.0f));
            const uint8_t b = static_cast<const uint8_t>(glm::clamp(pixel.b, 0.0f, 255.0f));
            std::print(file, "{} {} {} ", r, g, b);
        }
        std::println(file, "");
    }
    file.close();
}