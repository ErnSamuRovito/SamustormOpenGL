#pragma once

#include <glm/glm.hpp>

struct Ray;
class Model;

// Picks a triangle of a Model under the mouse cursor, using Raycast
// for the actual ray math (construction, transform, intersection).
class MousePicker
{
public:
    MousePicker();

    bool pick (
        const Model& model,
        const glm::mat4& modelMatrix,
        const glm::mat4& viewMatrix,
        const glm::mat4& projectionMatrix,
        double mouseX,
        double mouseY,
        int screenWidth,
        int screenHeight
    );

    // Casts an arbitrary world-space ray against the model, instead of
    // building one from the mouse cursor. Use this to pick from any
    // point in the scene: Raycast::FromPoints(origin, target), or
    // Raycast::FromPointDirection(origin, direction).
    bool pick(
        const Model& model,
        const glm::mat4& modelMatrix,
        const Ray& worldRay
    );

    void clear();
    bool isSelected() const;
    int getSelectedMesh() const;
    int getSelectedTriangle() const;
    glm::vec3 getHitPosition() const;
    float getHitDistance() const;

private:

    bool selected;
    int selectedMesh;
    int selectedTriangle;
    glm::vec3 hitPosition;
    float hitDistance;
};