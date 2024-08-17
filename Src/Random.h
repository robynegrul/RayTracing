#pragma once

#include "rtpch.h"

#include <glm/glm.hpp>

namespace Hash
{
    inline static constexpr uint32_t PCG(const uint32_t input) noexcept
    {
        const uint32_t state = input * 747796405u + 2891336453u;
        const uint32_t word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
        return (word >> 22u) ^ word;
    }
} // namespace Hash

namespace Random
{
    inline static constexpr float Float(uint32_t& seed) noexcept
    {
        seed = Hash::PCG(seed);
        return (float)seed / (float)std::numeric_limits<uint32_t>::max();
    }

    inline static constexpr glm::vec2 Vec2(uint32_t& seed) noexcept {
        return { Float(seed), Float(seed) };
    }

    inline static constexpr glm::vec3 Vec3(uint32_t& seed) noexcept {
        return { Float(seed), Float(seed), Float(seed) };
    }

    inline static constexpr glm::vec4 Vec4(uint32_t& seed) noexcept {
        return { Float(seed), Float(seed), Float(seed), Float(seed) };
    }

    inline static glm::vec2 InUnitCircle(uint32_t& seed) noexcept {
        return glm::normalize(Random::Vec2(seed) * 2.0f - 1.0f);
    }

    inline static glm::vec3 InUnitSphere(uint32_t& seed) noexcept {
        return glm::normalize(Random::Vec3(seed) * 2.0f - 1.0f);
    }
} // namespace Random

class RandomGenerator
{
public:
    inline static constexpr float Float() noexcept { return Random::Float(s_RandomSeed); }

    inline static constexpr glm::vec2 Vec2() noexcept { return Random::Vec2(s_RandomSeed); }
    inline static constexpr glm::vec3 Vec3() noexcept { return Random::Vec3(s_RandomSeed); }
    inline static constexpr glm::vec4 Vec4() noexcept { return Random::Vec4(s_RandomSeed); }

    inline static glm::vec2 InUnitCircle() noexcept { return Random::InUnitCircle(s_RandomSeed); }
    inline static glm::vec3 InUnitSphere() noexcept { return Random::InUnitSphere(s_RandomSeed); }
private:
    inline static thread_local uint32_t s_RandomSeed = (uint32_t)std::chrono::system_clock::now().time_since_epoch().count();
};