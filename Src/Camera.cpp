#include "Camera.h"

#include <glm/gtc/matrix_transform.hpp>

Camera::Camera(size_t width, size_t height, float verticalFOV)
    : m_ViewportWidth(width)
    , m_ViewportHeight(height)
    , m_VerticalFOV(verticalFOV)
    , m_AspectRatio((float)width / (float)height)
{
    RecalculateProjection();
    RecalculateView();
    RecalculateRayDirections();
}

void Camera::Resize(size_t width, size_t height)
{
    if (width == m_ViewportWidth && height == m_ViewportHeight)
        return;

    m_ViewportWidth = width;
    m_ViewportHeight = height;
    m_AspectRatio = (float)width / (float)height;

    RecalculateProjection();
    RecalculateRayDirections();
}

void Camera::RecalculateProjection()
{
    m_Projection = glm::perspective(m_VerticalFOV, m_AspectRatio, 0.1f, 100.0f);
    m_InverseProjection = glm::inverse(m_Projection);
}

void Camera::RecalculateView()
{
    m_View = glm::lookAt(m_Position, m_Position + m_Forward, m_Up);
    m_InverseView = glm::inverse(m_View);
}

void Camera::SetPosition(const glm::vec3& position)
{
    m_Position = position;
    RecalculateView();
}

void Camera::LookAt(const glm::vec3& position, const glm::vec3 &up)
{
    m_Forward = glm::normalize(position - m_Position);
    m_Right = glm::normalize(glm::cross(m_Forward, up));
    m_Up = glm::normalize(glm::cross(m_Right, m_Forward));
    RecalculateView();
    RecalculateRayDirections();
}

void Camera::SetVerticalFOV(float verticalFOV)
{
    m_VerticalFOV = verticalFOV;
    // RecalculateProjection();
}

void Camera::RecalculateRayDirections()
{
    m_RayDirections.resize(m_ViewportWidth * m_ViewportHeight);

    for (size_t y = 0; y < m_ViewportHeight; ++y)
    {
        for (size_t x = 0; x < m_ViewportWidth; ++x)
        {
            const glm::vec2 coord = glm::vec2(
                (float)x / (float)m_ViewportWidth,
                (float)y / (float)m_ViewportHeight
            ) * 2.0f - 1.0f;

            const glm::vec4 target = m_InverseProjection * glm::vec4(coord, 1.0f, 1.0f);
            const glm::vec3 direction = glm::vec3(m_InverseView * glm::vec4(glm::normalize(glm::vec3(target) / target.w), 0));
            m_RayDirections[x + y * m_ViewportWidth] = direction;
        }
    }
}
