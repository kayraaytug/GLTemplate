#pragma once
#include <chrono>
#include <Core/Text.hh>
#define GL_GPU_MEM_INFO_TOTAL_AVAILABLE_MEM_NVX 0x9048
#define GL_GPU_MEM_INFO_CURRENT_AVAILABLE_MEM_NVX 0x9049
#define GL_GPU_MEM_INFO_DEDICATED_VIDMEM_NVX 0x9047

using TimePoint = std::chrono::high_resolution_clock::time_point;

struct ProfilerData {
    GLint   FPS;
    GLfloat frameTimeMs;
    GLint   VRAMUsageMB;
    GLint   VRAMTotalMB;
};

class Profiler {
public:
    void startFrame();
    void endFrame();
    void draw();

private:
    ProfilerData m_Data;
    TimePoint    m_FrameStartTime;
    TimePoint    m_FrameEndTime;
    TimePoint    m_LastFPSTime;
    int          m_FrameCount = 0;
    float        m_FontScale  = 1.0f;
    glm::vec4    m_FontColor  = glm::vec4(0.9f, 0.9f, 0.9f, 1.0f);
};