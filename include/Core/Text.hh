#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>

namespace TextRenderer {

struct Character {
    unsigned int TextureID;
    glm::ivec2   Size;
    glm::ivec2   Bearing;
    unsigned int Advance;
};

void initialize(int screenWidth, int screenHeight, const char* fontPath,
                unsigned int fontSize = 48);
void renderText(const std::string& text, float x, float y, float scale,
                const glm::vec3& color);
void updateProjection(int screenWidth, int screenHeight);
void shutdown();

} // namespace TextRenderer