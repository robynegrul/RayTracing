#pragma once

#include "rtpch.h"
#include <glm/glm.hpp>

class Camera
{
public:
    Camera() = delete;
    ~Camera() = default;

    Camera(size_t width, size_t height, float verticalFOV = glm::radians(60.0f));

    void Resize(size_t width, size_t height);
    
    void SetPosition(const glm::vec3& position);
    void LookAt(const glm::vec3& position, const glm::vec3& up = glm::vec3(0.0f, 1.0f, 0.0f));
    void SetVerticalFOV(float verticalFOV);

    float GetVerticalFOV() const noexcept { return m_VerticalFOV; }

    size_t GetViewportWidth() const noexcept { return m_ViewportWidth; }
    size_t GetViewportHeight() const noexcept { return m_ViewportHeight; }
    float GetAspectRatio() const noexcept { return m_AspectRatio; }

    const glm::vec3& GetPosition() const noexcept { return m_Position; }
    const glm::vec3& GetForward() const noexcept { return m_Forward; }

    const glm::mat4& GetProjection() const noexcept { return m_Projection; }
    const glm::mat4& GetInverseProjection() const noexcept { return m_InverseProjection; }

    const glm::mat4& GetView() const noexcept { return m_View; }
    const glm::mat4& GetInverseView() const noexcept { return m_InverseView; }

    const std::vector<glm::vec3>& GetRayDirections() const noexcept { return m_RayDirections; }
    const glm::vec3& GetRayDirection(size_t x, size_t y) const { return m_RayDirections[x + y * m_ViewportWidth]; }
private:
    void RecalculateProjection();
    void RecalculateView();
    void RecalculateRayDirections();
private:
    size_t m_ViewportWidth;
    size_t m_ViewportHeight;
    float m_VerticalFOV;
    float m_AspectRatio;

    glm::vec3 m_Position { 0.0f, 0.0f, 0.0f };
    glm::vec3 m_Forward { 0.0f, 0.0f, -1.0f };
    glm::vec3 m_Right { 1.0f, 0.0f, 0.0f };
    glm::vec3 m_Up  { 0.0f, 1.0f, 0.0f };

    glm::mat4 m_Projection { 1.0f };
    glm::mat4 m_InverseProjection { 1.0f };

    glm::mat4 m_View { 1.0f };
    glm::mat4 m_InverseView { 1.0f };

    std::vector<glm::vec3> m_RayDirections;
};
