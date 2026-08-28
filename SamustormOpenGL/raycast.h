#pragma once

#include <glm/glm.hpp>

// A ray expressed as an origin point and a (expected normalized) direction.
struct Ray
{
    glm::vec3 origin{ 0.0f };
    glm::vec3 direction{ 0.0f, 0.0f, -1.0f };
};

class Raycast
{
public:
    // Builds a world-space ray from a mouse position.
    // Screen -> NDC -> clip -> view -> world.
    static Ray FromScreen(
        const glm::mat4& viewMatrix,
        const glm::mat4& projectionMatrix,
        double mouseX,
        double mouseY,
        int screenWidth,
        int screenHeight
    );

    static Ray FromPoints(const glm::vec3& origin, const glm::vec3& target);
    static Ray FromPointDirection(const glm::vec3& origin, const glm::vec3& direction);

    // Transforms a ray into another coordinate space (e.g. world -> model space)
    // using the given matrix. The origin is treated as a point (w = 1),
    // the direction as a vector (w = 0); the resulting direction is re-normalized.
    static Ray Transform(const Ray& ray, const glm::mat4& matrix);

    // Möller-Trumbore ray/triangle intersection test.
    // On success, outDistance is the ray parameter t (hit = origin + direction * t).
    static bool IntersectsTriangle(
        const Ray& ray,
        const glm::vec3& v0,
        const glm::vec3& v1,
        const glm::vec3& v2,
        float& outDistance
    );
};