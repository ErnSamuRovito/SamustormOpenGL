#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "camera.h"

class Window
{
public:
    Window(int width, int height, const char* title);
    ~Window();

    bool shouldClose() const;
    void swapBuffers();
    void pollEvents();
    void setCamera(Camera camera);
    void countStats();
    float getDeltaTime();
    GLFWwindow* getNativeWindow() const;

    int getWidth() const;
    int getHeight() const;

    static Camera camera;

private:
    GLFWwindow* m_window = nullptr;
    int m_width;
    int m_height;
    // FPS counter
    double prevTime = 0.0;
    double crntTime = 0.0;
    unsigned int counter = 0;
    // timing
    float deltaTime = 0.0f;
    float lastFrame = 0.0f;

    static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
    static void mouse_callback(GLFWwindow* window, double xpos, double ypos);
    static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
    static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
};