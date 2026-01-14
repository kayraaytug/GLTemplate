#pragma once

#include <glad/glad.h>
#include <iostream>
#include <sstream>
#include <fstream>
#include <string>

class Shader {
public:
    GLuint ID;

    // Constructor reads and builds the shader
    Shader(const char* vertexPath, const char* fragmentPath);
    // Constructor for Compute Shaders
    Shader(const char* computePath);

    void use() { glUseProgram(ID); }

    // Utility uniform functions
    void setBool(const std::string& name, bool value) const {
        glUniform1i(glGetUniformLocation(ID, name.c_str()),
                    static_cast<int>(value));
    }
    void setInt(const std::string& name, int value) const {
        glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
    }
    void setFloat(const std::string& name, float value) const {
        glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
    }

private:
    void checkCompileErrors(GLuint shader, std::string type);
};