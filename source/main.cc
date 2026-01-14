#include <Core/Window.hh>
#include <Core/InputSystem.hh>
#include <Core/Text.hh>
#include <Core/Profiler.hh>

int main() {
    Window      window(WindowMode::BORDERLESS_HALFSCREEN, "GL");
    Profiler    profiler;
    InputSystem inputSystem(window);
    glm::ivec2  windowSize = window.getSize();
    TextRenderer::initialize(windowSize.x, windowSize.y,
                             "../resources/font/Inter.ttf", 24);

    while (!window.shouldClose()) {
        profiler.startFrame();
        window.pollEvents();
        window.clear(glm::vec4(0.1f, 0.1f, 0.3f, 0.9f));
        profiler.draw();
        window.swapBuffers();
        profiler.endFrame();
    }

    TextRenderer::shutdown();
    return 0;
}