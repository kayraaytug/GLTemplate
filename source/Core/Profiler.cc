#include <Core/Profiler.hh>

void Profiler::startFrame() {
    GLint total_mem_kb     = 0;
    GLint cur_avail_mem_kb = 0;
    glGetIntegerv(GL_GPU_MEM_INFO_TOTAL_AVAILABLE_MEM_NVX, &total_mem_kb);
    glGetIntegerv(GL_GPU_MEM_INFO_CURRENT_AVAILABLE_MEM_NVX, &cur_avail_mem_kb);
    m_Data.VRAMTotalMB = total_mem_kb / 1024;
    m_Data.VRAMUsageMB = (total_mem_kb - cur_avail_mem_kb) / 1024;

    m_FrameStartTime = std::chrono::high_resolution_clock::now();
}

void Profiler::endFrame() {
    m_FrameEndTime = std::chrono::high_resolution_clock::now();
    m_FrameCount++;

    std::chrono::duration<float, std::milli> frameDuration =
        m_FrameEndTime - m_FrameStartTime;
    m_Data.frameTimeMs = frameDuration.count();

    auto now = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float> timeSinceLastFPS = now - m_LastFPSTime;

    if (timeSinceLastFPS.count() >= 1.0f) {
        m_Data.FPS    = m_FrameCount;
        m_FrameCount  = 0;
        m_LastFPSTime = now;
    }
}

void Profiler::draw() {
    std::string fpsText =
        "FPS: " + std::to_string(m_Data.FPS) +
        " | VRAM: " + std::to_string(m_Data.VRAMUsageMB) + " MB / " +
        std::to_string(m_Data.VRAMTotalMB) + " MB" +
        " | Frame Time: " + std::to_string(m_Data.frameTimeMs) + " ms";
    std::string keyText =
        "Press F1: Fullscreen | F2: Borderless Fullscreen | F3: Borderless "
        "Halfscreen | F4: Windowed";
    std::string moveText = "Press W/A/S/D to move the window position";

    TextRenderer::renderText(fpsText, 16.0f, 32.0f, m_FontScale, m_FontColor);
    TextRenderer::renderText(keyText, 16.0f, 64.0f, m_FontScale, m_FontColor);
    TextRenderer::renderText(moveText, 16.0f, 96.0f, m_FontScale, m_FontColor);
}