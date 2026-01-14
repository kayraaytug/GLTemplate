#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <Core/Window.hh>

class InputSystem {
public:
    InputSystem(Window& window);
    static void keyCallback(GLFWwindow* window, int key, int scancode,
                            int action, int mods);

private:
    Window&     m_Window;
    GLFWwindow* m_GLWindow;
};