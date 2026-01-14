#include <Core/Window.hh>

Window::Window(WindowMode mode, const char* title)
    : m_WindowMode(mode), m_Title(title) {

    if (!glfwInit()) {
        exit(EXIT_FAILURE);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, CONFIG_GLFW_WINDOW_MAJOR);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, CONFIG_GLFW_WINDOW_MINOR);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER, GLFW_TRUE);

    GLFWmonitor*       primaryMonitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* vidMode        = glfwGetVideoMode(primaryMonitor);
    m_Size = glm::ivec2(vidMode->width, vidMode->height);

    m_GLWindow = glfwCreateWindow(m_Size.x, m_Size.y, m_Title, NULL, NULL);
    if (!m_GLWindow) {
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    setWindowMode(m_WindowMode);
    glfwMakeContextCurrent(m_GLWindow);
    glfwSetWindowUserPointer(m_GLWindow, this);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    glfwSwapInterval(1);

    glfwSetWindowPosCallback(m_GLWindow, windowPositionCallback);
    glfwSetWindowSizeCallback(m_GLWindow, windowSizeCallback);
    glfwSetFramebufferSizeCallback(m_GLWindow, framebufferSizeCallback);
    glfwSetCursorPosCallback(m_GLWindow, mousePositionCallback);

    printf("GPU Vendor: %s\n", glGetString(GL_VENDOR));
    printf("GPU Renderer: %s\n", glGetString(GL_RENDERER));
}

Window::~Window() {
    glfwDestroyWindow(m_GLWindow);
    glfwTerminate();
}

void Window::setWindowMode(WindowMode mode) {
    GLFWmonitor*       monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* vidMode = glfwGetVideoMode(monitor);

    if (mode == WindowMode::FULLSCREEN) {
        glfwRestoreWindow(m_GLWindow);
        glfwSetWindowMonitor(m_GLWindow, monitor, 0, 0, vidMode->width,
                             vidMode->height, vidMode->refreshRate);
    }

    else if (mode == WindowMode::BORDERLESS_FULLSCREEN) {
        glfwRestoreWindow(m_GLWindow);
        glfwSetWindowAttrib(m_GLWindow, GLFW_DECORATED, GLFW_FALSE);
        glfwSetWindowAttrib(m_GLWindow, GLFW_FLOATING, GLFW_TRUE);

        glfwSetWindowMonitor(m_GLWindow, NULL, 0, 0, vidMode->width,
                             vidMode->height, vidMode->refreshRate);
    }

    else if (mode == WindowMode::BORDERLESS_HALFSCREEN) {
        glfwRestoreWindow(m_GLWindow);
        glfwSetWindowAttrib(m_GLWindow, GLFW_DECORATED, GLFW_FALSE);
        glfwSetWindowAttrib(m_GLWindow, GLFW_RESIZABLE, GLFW_FALSE);

        int winW = vidMode->width / 2;
        int winH = vidMode->height / 2;
        int xpos = (vidMode->width - winW) / 2;
        int ypos = (vidMode->height - winH) / 2;

        glfwSetWindowMonitor(m_GLWindow, NULL, xpos, ypos, winW, winH,
                             vidMode->refreshRate);
        glfwSetWindowPos(m_GLWindow, xpos, ypos);
    }

    // Default: WINDOWED
    else {
        glfwRestoreWindow(m_GLWindow);
        glfwSetWindowAttrib(m_GLWindow, GLFW_DECORATED, GLFW_TRUE);
        glfwSetWindowAttrib(m_GLWindow, GLFW_RESIZABLE, GLFW_FALSE);

        int winW = vidMode->width / 2;
        int winH = vidMode->height / 2;
        int xpos = (vidMode->width - winW) / 2;
        int ypos = (vidMode->height - winH) / 2;

        glfwSetWindowMonitor(m_GLWindow, NULL, xpos, ypos, winW, winH,
                             vidMode->refreshRate);
        glfwSetWindowPos(m_GLWindow, xpos, ypos);
    }

    m_WindowMode = mode;
}

void Window::clear() {
    glClearColor(m_ClearColor.r, m_ClearColor.g, m_ClearColor.b,
                 m_ClearColor.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Window::clear(const glm::vec4& color) {
    glClearColor(color.r, color.g, color.b, color.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

// Static Callbacks //
void Window::windowPositionCallback(GLFWwindow* window, int xpos, int ypos) {
    Window* self     = static_cast<Window*>(glfwGetWindowUserPointer(window));
    self->m_Position = glm::ivec2(xpos, ypos);
    std::cout << "Window Top-Left Update: (" << self->m_Position.x << ", "
              << self->m_Position.y << ")\n";
}

void Window::windowSizeCallback(GLFWwindow* window, int width, int height) {
    Window* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    self->m_Size = glm::ivec2(width, height);
    std::cout << "Window Size Update: (" << self->m_Size.x << ", "
              << self->m_Size.y << ")\n";
}

void Window::framebufferSizeCallback(GLFWwindow* window, int width,
                                     int height) {
    std::cout << "Framebuffer Size Update: (" << width << ", " << height
              << ")\n";
    glViewport(0, 0, width, height);
}

void Window::mousePositionCallback(GLFWwindow* window, double xpos,
                                   double ypos) {
    Window* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    std::cout << "Mouse Position Update: (" << xpos << ", " << ypos << ")\n";
    self->m_MousePosition =
        glm::ivec2(static_cast<int>(xpos), static_cast<int>(ypos));
}

bool        Window::shouldClose() { return glfwWindowShouldClose(m_GLWindow); }
void        Window::swapBuffers() { glfwSwapBuffers(m_GLWindow); }
void        Window::pollEvents() { glfwPollEvents(); }
GLFWwindow* Window::getGLWindow() const { return m_GLWindow; }
glm::vec4   Window::getClearColor() const { return m_ClearColor; }
glm::ivec2  Window::getPosition() const { return m_Position; }
glm::ivec2  Window::getSize() const { return m_Size; }
void Window::setClearColor(const glm::vec4& color) { m_ClearColor = color; }
void Window::setPosition(const glm::ivec2& pos) {
    glfwSetWindowPos(m_GLWindow, pos.x, pos.y);
}