#pragma once

#include "rtpch.h"

#include "Ref.h"
#include "Image.h"
#include "Table.h"
#include "Camera.h"
#include "Scene.h"

class Renderer
{
public:
    Renderer() = delete;
    ~Renderer() = default;

    Renderer(size_t width, size_t height);

    void Render();
    void Render(const Ref<Scene>& scene, const Ref<Camera>& camera);
    void Resize(size_t width, size_t height);

    inline void BindScene(const Ref<Scene>& scene) { m_Scene = scene; }
    inline void BindCamera(const Ref<Camera>& camera) { m_Camera = camera; }

    inline size_t GetViewportWidth() const { return m_ViewportWidth; }
    inline size_t GetViewportHeight() const { return m_ViewportHeight; }

    inline void SaveImage() { m_Image.SetPixels(m_ImageData.GetData()); }
    inline const Image<glm::vec4>& GetImage() const { return m_Image; }

    void Clear();
private:
    glm::vec4 PerPixel(size_t x, size_t y);

    RayCastHit TraceRay(const Ray& ray);
    RayCastHit ClosestHit(const Ray& ray, float hitDistance, size_t objectIndex);
    constexpr RayCastHit Miss(const Ray& ray);
private:
    size_t m_ViewportWidth;
    size_t m_ViewportHeight;

    Ref<Camera> m_Camera = nullptr;
    Ref<Scene> m_Scene = nullptr;

    Table<glm::vec4> m_ImageData;
    Table<glm::vec4> m_AccumulationData;
    Image<glm::vec4> m_Image;
    size_t m_FrameIndex = 1;
};
