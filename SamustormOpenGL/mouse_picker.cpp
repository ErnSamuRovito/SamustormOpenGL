#include "mouse_picker.h"
#include "raycast.h"

#include "model.h"

#include <limits>

MousePicker::MousePicker()
    : selected(false)
    , selectedMesh(-1)
    , selectedTriangle(-1)
    , hitPosition(0.0f)
    , hitDistance(0.0f)
{}

bool MousePicker::pick(
    const Model& model,
    const glm::mat4& modelMatrix,
    const glm::mat4& viewMatrix,
    const glm::mat4& projectionMatrix,
    double mouseX,
    double mouseY,
    int screenWidth,
    int screenHeight)
{
    if (screenWidth <= 0 || screenHeight <= 0)
    {
        clear();
        return false;
    }

    // Screen picking is just a ray built from the mouse cursor;
    // the actual intersection work lives in the ray-based overload.
    Ray worldRay = Raycast::FromScreen(
        viewMatrix, projectionMatrix, mouseX, mouseY, screenWidth, screenHeight);

    return pick(model, modelMatrix, worldRay);
}

bool MousePicker::pick(
    const Model& model,
    const glm::mat4& modelMatrix,
    const Ray& worldRay)
{
    clear();

    // Bring the ray into model space so it can be tested directly
    // against the mesh's local vertices.
    glm::mat4 inverseModel = glm::inverse(modelMatrix);
    Ray localRay = Raycast::Transform(worldRay, inverseModel);

    // Find closest triangle
    float closestDistance = std::numeric_limits<float>::max();
    bool found = false;

    for (size_t meshIndex = 0; meshIndex < model.meshes.size(); ++meshIndex)
    {
        const auto& mesh = model.meshes[meshIndex];

        for (size_t i = 0; i + 2 < mesh.indices.size(); i += 3)
        {
            const glm::vec3& v0 = mesh.vertices[mesh.indices[i]].Position;
            const glm::vec3& v1 = mesh.vertices[mesh.indices[i + 1]].Position;
            const glm::vec3& v2 = mesh.vertices[mesh.indices[i + 2]].Position;

            float distance;

            if (Raycast::IntersectsTriangle(localRay, v0, v1, v2, distance))
            {
                if (distance < closestDistance)
                {
                    closestDistance = distance;

                    selectedMesh = static_cast<int>(meshIndex);
                    selectedTriangle = static_cast<int>(i / 3);

                    glm::vec3 localHit = localRay.origin + localRay.direction * distance;

                    hitPosition = glm::vec3(modelMatrix * glm::vec4(localHit, 1.0f));
                    hitDistance = glm::length(hitPosition - worldRay.origin);

                    found = true;
                }
            }
        }
    }

    selected = found;

    return found;
}

void MousePicker::clear()
{
    selected = false;
    selectedMesh = -1;
    selectedTriangle = -1;
    hitPosition = glm::vec3(0.0f);
    hitDistance = 0.0f;
}

bool MousePicker::isSelected() const
{
    return selected;
}

int MousePicker::getSelectedMesh() const
{
    return selectedMesh;
}

int MousePicker::getSelectedTriangle() const
{
    return selectedTriangle;
}

glm::vec3 MousePicker::getHitPosition() const
{
    return hitPosition;
}

float MousePicker::getHitDistance() const
{
    return hitDistance;
}