#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <iostream>
#include <Core/Config.hh>

enum class WindowMode {
    WINDOWED,
    FULLSCREEN,
    BORDERLESS_FULLSCREEN,
    BORDERLESS_HALFSCREEN
};

class Window {
public:
    Window(WindowMode mode, const char* title);
    ~Window();

    bool        shouldClose();
    void        clear();
    void        clear(const glm::vec4& color);
    void        swapBuffers();
    void        pollEvents();
    void        setWindowMode(WindowMode mode);
    void        setClearColor(const glm::vec4& color);
    void        setPosition(const glm::ivec2& pos);
    GLFWwindow* getGLWindow() const;
    glm::ivec2  getSize() const;
    glm::ivec2  getPosition() const;
    glm::vec4   getClearColor() const;

private:
    GLFWwindow* m_GLWindow;
    WindowMode  m_WindowMode;
    glm::vec4   m_ClearColor;
    glm::ivec2  m_Position;
    glm::ivec2  m_Size;
    glm::ivec2  m_MousePosition;
    const char* m_Title;

private:
    static void windowPositionCallback(GLFWwindow* window, int xpos, int ypos);
    static void windowSizeCallback(GLFWwindow* window, int width, int height);
    static void framebufferSizeCallback(GLFWwindow* window, int width,
                                        int height);
    static void mousePositionCallback(GLFWwindow* window, double xpos,
                                      double ypos);
};