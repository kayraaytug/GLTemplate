#include <Core/InputSystem.hh>

InputSystem::InputSystem(Window& window)
    : m_Window(window), m_GLWindow(window.getGLWindow()) {
    glfwSetKeyCallback(m_GLWindow, keyCallback);
}

void InputSystem::keyCallback(GLFWwindow* window, int key, int scancode,
                              int action, int mods) {
    Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (!win)
        return;

    if (action != GLFW_PRESS)
        return;

    switch (key) {
    case GLFW_KEY_ESCAPE:
        glfwSetWindowShouldClose(window, true);
        break;

    case GLFW_KEY_F1:
        std::cout << "F1 key pressed.\n";
        win->setWindowMode(WindowMode::FULLSCREEN);
        break;

    case GLFW_KEY_F2:
        std::cout << "F2 key pressed.\n";
        win->setWindowMode(WindowMode::BORDERLESS_FULLSCREEN);
        break;

    case GLFW_KEY_F3:
        std::cout << "F3 key pressed.\n";
        win->setWindowMode(WindowMode::BORDERLESS_HALFSCREEN);
        break;

    case GLFW_KEY_F4:
        std::cout << "F4 key pressed.\n";
        win->setWindowMode(WindowMode::WINDOWED);
        break;

    case GLFW_KEY_W: {
        auto pos = win->getPosition();
        win->setPosition(glm::ivec2(pos.x, pos.y - 10));
        break;
    }

    case GLFW_KEY_A: {
        auto pos = win->getPosition();
        win->setPosition(glm::ivec2(pos.x - 10, pos.y));
        break;
    }

    case GLFW_KEY_S: {
        auto pos = win->getPosition();
        win->setPosition(glm::ivec2(pos.x, pos.y + 10));
        break;
    }

    case GLFW_KEY_D: {
        auto pos = win->getPosition();
        win->setPosition(glm::ivec2(pos.x + 10, pos.y));
        break;
    }
    }
}
