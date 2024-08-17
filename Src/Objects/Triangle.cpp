#include "Triangle.h"
#include <glm/gtc/constants.hpp>

Triangle::Triangle(const glm::vec3& position, const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, size_t materialIndex)
    : m_Position(position)
    , m_A(a + position), m_AB(b - a), m_AC(c - a)
    , m_MaterialIndex(materialIndex)
{
}

float Triangle::HitDistance(const Ray &ray) const
{
    const glm::vec3 origin = ray.Origin - m_A;
    const glm::vec3 q = glm::cross(origin, m_AB);
    const glm::vec3 h = glm::cross(ray.Direction, m_AC);

    const float a = 1.0f / glm::dot(m_AB, h);
    const float b = a * glm::dot(origin, h);

    if (b < 0.0f || b > 1.0f) {
        return std::numeric_limits<float>::infinity();
    }

    const float c = a * glm::dot(ray.Direction, q);
    if (c < 0.0f || b + c > 1.0f) {
        return std::numeric_limits<float>::infinity();
    }

    const float t = a * glm::dot(m_AC, q);
    if (t < glm::epsilon<float>()) {
        return std::numeric_limits<float>::infinity();
    }
    return t;
}

glm::vec3 Triangle::Normal(const glm::vec3& worldPosition) const {
    return glm::normalize(glm::cross(m_AB, m_AC));
}