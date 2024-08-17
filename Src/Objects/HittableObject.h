#pragma once

#include "Ray.h"

class HittableObject
{
public:
    virtual ~HittableObject() = default;

    virtual size_t GetMaterialIndex() const = 0;
    virtual float HitDistance(const Ray& ray) const = 0;
    virtual glm::vec3 Normal(const glm::vec3& worldPosition) const = 0;

    RayCastHit ClosestHit(this auto&& self, const Ray& ray, float hitDistance, size_t objectIndex)
    {
        RayCastHit hit;
        hit.Distance = hitDistance;
        hit.ObjectIndex = objectIndex;
        hit.WorldPosition = ray.At(hitDistance);
        hit.WorldNormal = self.Normal(hit.WorldPosition);
        return hit;
    }
};