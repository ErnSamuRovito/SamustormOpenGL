#include "raycast.h"

#include <limits>
#include <cmath>
#include <algorithm>

Ray Raycast::FromScreen (
    const glm::mat4& viewMatrix,
    const glm::mat4& projectionMatrix,
    double mouseX,
    double mouseY,
    int screenWidth,
    int screenHeight
)
{
    if (screenWidth <= 0 || screenHeight <= 0)
        return Ray{};

    // Mouse -> Normalized Device Coordinates
    float x = 2.0f * static_cast<float>(mouseX) / static_cast<float>(screenWidth) - 1.0f;
    float y = 1.0f - 2.0f * static_cast<float>(mouseY) / static_cast<float>(screenHeight);

    // NDC -> Clip
    glm::vec4 rayClip(x, y, -1.0f, 1.0f);

    // Clip -> View
    glm::vec4 rayView = glm::inverse(projectionMatrix) * rayClip;
    rayView = glm::vec4(rayView.x, rayView.y, -1.0f, 0.0f);

    // View -> World
    glm::mat4 inverseView = glm::inverse(viewMatrix);

    Ray ray;
    ray.direction = glm::normalize(glm::vec3(inverseView * rayView));
    ray.origin = glm::vec3(inverseView * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));

    return ray;
}

Ray Raycast::FromPoints (const glm::vec3& origin, const glm::vec3& target)
{
    return FromPointDirection(origin, target - origin);
}

Ray Raycast::FromPointDirection (const glm::vec3& origin, const glm::vec3& direction)
{
    Ray ray;
    ray.origin = origin;
    ray.direction = glm::normalize(direction);
    return ray;
}

Ray Raycast::Transform (const Ray& ray, const glm::mat4& matrix)
{
    Ray result;
    result.origin = glm::vec3(matrix * glm::vec4(ray.origin, 1.0f));
    result.direction = glm::normalize(glm::vec3(matrix * glm::vec4(ray.direction, 0.0f)));
    return result;
}

bool Raycast::IntersectsTriangle (
    const Ray& ray,
    const glm::vec3& v0,
    const glm::vec3& v1,
    const glm::vec3& v2,
    float& outDistance)
{
    const float EPSILON = 0.000001f;

    glm::vec3 edge1 = v1 - v0;
    glm::vec3 edge2 = v2 - v0;

    glm::vec3 h = glm::cross(ray.direction, edge2);
    float a = glm::dot(edge1, h);

    if (std::abs(a) < EPSILON)
        return false; // ray parallel to the triangle

    float f = 1.0f / a;
    glm::vec3 s = ray.origin - v0;
    float u = f * glm::dot(s, h);

    if (u < 0.0f || u > 1.0f)
        return false;

    glm::vec3 q = glm::cross(s, edge1);
    float v = f * glm::dot(ray.direction, q);

    if (v < 0.0f || u + v > 1.0f)
        return false;

    float t = f * glm::dot(edge2, q);

    if (t > EPSILON)
    {
        outDistance = t;
        return true;
    }

    return false;
}