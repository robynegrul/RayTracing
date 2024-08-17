#include "Renderer.h"
#include "Random.h"

#include <glm/gtc/constants.hpp>

Renderer::Renderer(size_t width, size_t height)
    : m_ViewportWidth(width)
    , m_ViewportHeight(height)
    , m_ImageData(width, height)
    , m_AccumulationData(width, height)
    , m_Image(width, height)
{}

void Renderer::Render(const Ref<Scene>& scene, const Ref<Camera>& camera)
{
    m_Scene = scene;
    m_Camera = camera;
    Render();
}

void Renderer::Render()
{
    if (m_FrameIndex == 1) {
        Clear();
    }

    std::for_each(std::execution::par, m_Image.GetVerticalIterator().begin(), m_Image.GetVerticalIterator().end(),
    [this](size_t y) {
        std::for_each(std::execution::par, m_Image.GetHorizontalIterator().begin(), m_Image.GetHorizontalIterator().end(),
        [this, y](size_t x) {
            const glm::vec4 color = PerPixel(x, y);
            m_AccumulationData[{x, y}] += color;
            const glm::vec4 accumulatedColor = glm::clamp(
                m_AccumulationData.At(x, y) / (float)m_FrameIndex,
                { 0.0f }, { 1.0f }
            );
            m_ImageData[{x, y}] = accumulatedColor;
        });
    });

    ++m_FrameIndex;
}

void Renderer::Clear()
{
    m_FrameIndex = 1;
    m_ImageData.Clear();
    m_AccumulationData.Clear();
}

glm::vec4 Renderer::PerPixel(size_t x, size_t y)
{
    Ray ray = {
        .Origin = m_Camera->GetPosition(),
        .Direction = m_Camera->GetRayDirection(x, y)
    };

    static constexpr glm::vec3 skyColor { 0.0f, 0.0f, 0.1f };
    // static constexpr glm::vec3 skyColor { 0.5f, 0.7f, 1.0f };
    glm::vec3 light { 0.0f };
    glm::vec3 contribution { 1.0f };

    static constexpr uint32_t maxBounces = 4;
    for (size_t i = 0; i < maxBounces; ++i)
    {
        const RayCastHit hit = TraceRay(ray);
        if (glm::isinf(hit.Distance))
        {
            light += skyColor * contribution;
            break;
        }

        auto&& object = m_Scene->GetObjects()[hit.ObjectIndex];
        const Material& material = m_Scene->GetMaterials()[object->GetMaterialIndex()];

        contribution *= material.Albedo;
        light += contribution * material.GetEmission();

        ray.Origin = hit.WorldPosition + hit.WorldNormal * glm::epsilon<float>();
        ray.Direction = glm::normalize(hit.WorldNormal + RandomGenerator::InUnitSphere() * material.Roughness);
    }

    return glm::vec4{ light, 1.0f };
}

RayCastHit Renderer::TraceRay(const Ray& ray)
{
    std::optional<size_t> closestObject {};
    float hitDistance = std::numeric_limits<float>::infinity();

    for (size_t i = 0; i < m_Scene->GetObjects().size(); ++i)
    {
        auto&& object = m_Scene->GetObjects()[i];
        const float closestT = object->HitDistance(ray);
        if (closestT > 0.0f && closestT < hitDistance)
        {
            hitDistance = closestT;
            closestObject = i;
        }
    }

    if (!closestObject.has_value()) {
        return Miss(ray);
    }

    return ClosestHit(ray, hitDistance, closestObject.value());
}

RayCastHit Renderer::ClosestHit(const Ray& ray, float hitDistance, size_t objectIndex)
{
    auto&& object = m_Scene->GetObjects()[objectIndex];
    return object->ClosestHit(ray, hitDistance, objectIndex);
}

constexpr RayCastHit Renderer::Miss(const Ray& ray)
{
    return {};
}

void Renderer::Resize(size_t width, size_t height)
{
    if (width == m_ViewportWidth && height == m_ViewportHeight)
        return;

    m_ViewportWidth = width;
    m_ViewportHeight = height;

    m_ImageData.Resize(width, height);
    m_AccumulationData.Resize(width, height);
    m_Image.Resize(width, height);
    m_Camera->Resize(width, height);
}