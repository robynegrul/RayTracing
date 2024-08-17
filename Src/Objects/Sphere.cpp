#include "Sphere.h"

float Sphere::HitDistance(const Ray& ray) const
{
    const glm::vec3 origin = ray.Origin - m_Center;

    const float a = glm::dot(ray.Direction, ray.Direction);
    const float b = glm::dot(origin, ray.Direction);
    const float c = glm::dot(origin, origin) - m_Radius * m_Radius;

    float discriminant = b * b - a * c;
    if (discriminant < 0.0f) {
        return std::numeric_limits<float>::infinity();
    }

    return (-b - sqrt(discriminant)) / a;
}

glm::vec3 Sphere::Normal(const glm::vec3& worldPosition) const
{
    return glm::normalize(worldPosition - m_Center);
}
