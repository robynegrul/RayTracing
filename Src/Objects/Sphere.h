#pragma once

#include "HittableObject.h"

class Sphere : public HittableObject
{
public:
    Sphere(const glm::vec3& position = { 0.0f, 0.0f, 0.0f }, float radius = 0.5f, size_t materialIndex = 0)
        : m_Center(position), m_Radius(radius), m_MaterialIndex(materialIndex)
    {}

    size_t GetMaterialIndex() const override { return m_MaterialIndex; }
    float HitDistance(const Ray& ray) const override;
    glm::vec3 Normal(const glm::vec3& worldPosition) const override;
private:
    glm::vec3 m_Center { 0.0f };
    float m_Radius = 0.5f;
    size_t m_MaterialIndex = 0;
};
