#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader_m.h"
#include "camera.h"
#include "model.h"
#include "mouse_picker.h"

#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
void processInput(GLFWwindow* window, const ImGuiIO& io);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

struct AppState
{
    Camera camera{ glm::vec3(0.0f, 0.0f, 13.0f) };

    Model* model = nullptr;
    MousePicker picker;

    // Matrices of the last rendered frame, used for picking
    glm::mat4 modelMatrix{ 1.0f };
    glm::mat4 viewMatrix{ 1.0f };
    glm::mat4 projectionMatrix{ 1.0f };

    // Mouse look
    float lastX = SCR_WIDTH / 2.0f;
    float lastY = SCR_HEIGHT / 2.0f;
    bool firstMouse = true;

    // Timing
    float deltaTime = 0.0f;
    float lastFrame = 0.0f;
};

int main()
{
    // GLFW init
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Samustorm OpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Application state attached to the window: callbacks retrieve it
    // with glfwGetWindowUserPointer, no more global.
    AppState state;
    glfwSetWindowUserPointer(window, &state);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwTerminate();
        return -1;
    }

    // OpenGL configuration
    stbi_set_flip_vertically_on_load(true);
    glEnable(GL_DEPTH_TEST);

    Shader ourShader("model_loading.vs", "model_loading.fs");
    Model ourModel("resources/objects/backpack/backpack.obj");
    state.model = &ourModel;

    // ImGui init
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    // FPS counter
    double prevTime = 0.0;
    double crntTime = 0.0;
    unsigned int counter = 0;

    // UI variables
    bool wireframeEnabled = false;
    bool faceCullingEnabled = false;
    glm::vec4 backgroundColor{ 0.2f, 0.4f, 0.2f, 1.0f };
    
    // VSync off
    glfwSwapInterval(0); 

    while (!glfwWindowShouldClose(window))
    {
        // FPS
        crntTime = glfwGetTime();
        double timeDiff = crntTime - prevTime;
        counter++;

        if (timeDiff >= 1.0 / 30.0)
        {
            std::string FPS = std::to_string((1.0 / timeDiff) * counter);
            std::string ms = std::to_string((timeDiff / counter) * 1000);
            std::string newTitle = "Samustorm OpenGL - " + FPS + "FPS / " + ms + "ms";
            glfwSetWindowTitle(window, newTitle.c_str());
            prevTime = crntTime;
            counter = 0;
        }

        glPolygonMode(GL_FRONT_AND_BACK, 
            wireframeEnabled ? GL_LINE : GL_FILL);

        if (faceCullingEnabled)
        {
            glEnable(GL_CULL_FACE);
            glCullFace(GL_BACK);
            glFrontFace(GL_CCW);
        }
        else
        {
            glDisable(GL_CULL_FACE);
        }

        // per-frame time logic
        float currentFrame = static_cast<float>(glfwGetTime());
        state.deltaTime = currentFrame - state.lastFrame;
        state.lastFrame = currentFrame;

        processInput(window, io);

        int framebufferWidth, framebufferHeight;
        glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);

        glClearColor(backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // don't forget to enable shader before setting uniforms
        ourShader.use();

        // view/projection transformations
        glm::mat4 projection = glm::perspective(
            glm::radians(state.camera.Zoom),
            static_cast<float>(framebufferWidth) / static_cast<float>(framebufferHeight),
            0.1f, 100.0f);

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f)); // translate it down so it's at the center of the scene
        model = glm::scale(model, glm::vec3(1.0f, 1.0f, 1.0f));	// it's a bit too big for our scene, so scale it down
        glm::mat4 view = state.camera.GetViewMatrix();

        // Saves the matrices from the last frame: they are used for picking when the mouse click occurs.
        state.modelMatrix = model;
        state.viewMatrix = view;
        state.projectionMatrix = projection;

        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", view);
        ourShader.setMat4("model", model);
        ourShader.setBool("selected", state.picker.isSelected());

        ourModel.Draw(ourShader);

        // ImGui
        ImGui::Begin("ImGUI window, nothing of thrilled");
        ImGui::Text("Hello, welcome to Samustorm Open GL");
        ImGui::Checkbox("Wireframe", &wireframeEnabled);
        ImGui::Checkbox("Face culling", &faceCullingEnabled);
        ImGui::ColorEdit4("Background color", &backgroundColor.r, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_PickerHueWheel);

        ImGui::Separator();

        if (state.picker.isSelected())
        {
            glm::vec3 hit = state.picker.getHitPosition();
            ImGui::Text("Model: SELECTED");
            ImGui::Text("Mesh: %d  Triangle: %d", state.picker.getSelectedMesh(), state.picker.getSelectedTriangle());
            ImGui::Text("Hit position: %.2f %.2f %.2f", hit.x, hit.y, hit.z);
            ImGui::Text("Distance: %.2f", state.picker.getHitDistance());
        }
        else
        {
            ImGui::Text("Model: NOT SELECTED");
        }

        ImGui::End();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Shutdown ImGUI
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    // glfw: terminate, clearing all previously allocated GLFW resources.
    glfwTerminate();
    return 0;
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
void processInput(GLFWwindow* window, const ImGuiIO& io)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (io.WantCaptureKeyboard)
        return;

    AppState* state = static_cast<AppState*>(glfwGetWindowUserPointer(window));

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        state->camera.ProcessKeyboard(FORWARD, state->deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        state->camera.ProcessKeyboard(BACKWARD, state->deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        state->camera.ProcessKeyboard(LEFT, state->deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        state->camera.ProcessKeyboard(RIGHT, state->deltaTime);
}

// glfw: whenever the mouse moves, this callback is called
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    if (button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS)
        return;

    ImGuiIO& io = ImGui::GetIO();
    if (io.WantCaptureMouse)
        return;

    AppState* state = static_cast<AppState*>(glfwGetWindowUserPointer(window));

    double mouseX, mouseY;
    glfwGetCursorPos(window, &mouseX, &mouseY);

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);

    bool hit = state->picker.pick(
        *state->model,
        state->modelMatrix,
        state->viewMatrix,
        state->projectionMatrix,
        mouseX, mouseY,
        width, height
    );

    if (hit)
    {
        glm::vec3 pos = state->picker.getHitPosition();
    }
}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

// glfw: whenever the mouse moves, this callback is called
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    AppState* state = static_cast<AppState*>(glfwGetWindowUserPointer(window));

    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (state->firstMouse)
    {
        state->lastX = xpos;
        state->lastY = ypos;
        state->firstMouse = false;
        return;
    }

    float xoffset = xpos - state->lastX;
    float yoffset = state->lastY - ypos;

    state->lastX = xpos;
    state->lastY = ypos;

    ImGuiIO& io = ImGui::GetIO();

    // Camera movement: SHIFT + mouse
    if (!io.WantCaptureMouse && glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
    {
        state->camera.ProcessMouseMovement(xoffset, yoffset);
    }
}

// glfw: whenever the mouse scroll wheel scrolls, this callback is called
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    ImGuiIO& io = ImGui::GetIO();
    if (io.WantCaptureMouse)
        return;

    AppState* state = static_cast<AppState*>(glfwGetWindowUserPointer(window));
    state->camera.ProcessMouseScroll(static_cast<float>(yoffset));
}