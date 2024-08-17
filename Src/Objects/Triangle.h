#pragma once

#include "HittableObject.h"

struct Triangle : public HittableObject
{
public:
    Triangle(const glm::vec3& position, const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, size_t materialIndex = 0);

    size_t GetMaterialIndex() const override { return m_MaterialIndex; }
    float HitDistance(const Ray& ray) const override;
    glm::vec3 Normal(const glm::vec3& worldPosition) const override;
private:
    glm::vec3 m_Position { 0.0f };
    glm::vec3 m_A { 0.0f };
    glm::vec3 m_AB { 0.0f };
    glm::vec3 m_AC { 0.0f };
    size_t m_MaterialIndex = 0;
};