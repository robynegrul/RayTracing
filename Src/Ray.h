#pragma once

#include <glm/glm.hpp>

struct Ray
{
    glm::vec3 Origin;
    glm::vec3 Direction;

    constexpr glm::vec3 At(float t) const { return Origin + t * Direction; }
};

struct RayCastHit
{
    constexpr RayCastHit() = default;
    ~RayCastHit() = default;

    glm::vec3 WorldPosition { 0.0f };
    glm::vec3 WorldNormal { 0.0f };

    float Distance = std::numeric_limits<float>::infinity();
    size_t ObjectIndex = 0;
};
