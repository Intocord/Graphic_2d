#include "compute_shader.h"
#include <vector>

namespace OHOS {
namespace Rosen {

ComputeShader::ComputeShader() 
    : m_programID(0)
    , m_shaderID(0)
    , m_compiled(false)
    , m_linked(false) {
}

ComputeShader::~ComputeShader() {
    Cleanup();
}

bool ComputeShader::CreateFromSource(const std::string& source) {
    Cleanup();
    m_sourceCode = source;
    return true;
}

bool ComputeShader::CreateFromBinary(const std::vector<uint8_t>& binary, GLenum format) {
    Cleanup();
    
    m_programID = glCreateProgram();
    if (m_programID == 0) {
        EFFECT_LOG_E("Failed to create shader program");
        return false;
    }
    
    glProgramBinary(m_programID, format, binary.data(), static_cast<GLsizei>(binary.size()));
    
    GLint success;
    glGetProgramiv(m_programID, GL_LINK_STATUS, &success);
    
    if (!success) {
        GLint infoLogLength;
        glGetProgramiv(m_programID, GL_INFO_LOG_LENGTH, &infoLogLength);
        m_linkErrors.resize(infoLogLength);
        glGetProgramInfoLog(m_programID, infoLogLength, nullptr, &m_linkErrors[0]);
        
        EFFECT_LOG_E("Failed to load shader from binary: %{public}s", m_linkErrors.c_str());
        Cleanup();
        return false;
    }
    
    m_linked = true;
    return true;
}

bool ComputeShader::CreateFromFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        EFFECT_LOG_E("Failed to open shader file: %{public}s", filePath.c_str());
        return false;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    
    return CreateFromSource(buffer.str());
}

bool ComputeShader::CompileAndLink() {
    if (m_sourceCode.empty()) {
        EFFECT_LOG_E("No shader source code to compile");
        return false;
    }
    
    if (!CompileShader()) {
        return false;
    }
    
    if (!LinkProgram()) {
        return false;
    }
    
    if (m_shaderID != 0) {
        glDeleteShader(m_shaderID);
        m_shaderID = 0;
    }
    
    return true;
}

void ComputeShader::Use() const {
    if (m_programID != 0 && m_linked) {
        glUseProgram(m_programID);
    }
}

void ComputeShader::Unuse() {
    glUseProgram(0);
}

void ComputeShader::SetUniform(const std::string& name, int value) const {
    GLint location = GetUniformLocation(name);
    if (location != -1) {
        glUniform1i(location, value);
    }
}

void ComputeShader::SetUniform(const std::string& name, float value) const {
    GLint location = GetUniformLocation(name);
    if (location != -1) {
        glUniform1f(location, value);
    }
}

void ComputeShader::SetUniform(const std::string& name, float x, float y) const {
    GLint location = GetUniformLocation(name);
    if (location != -1) {
        glUniform2f(location, x, y);
    }
}

void ComputeShader::SetUniform(const std::string& name, float x, float y, float z) const {
    GLint location = GetUniformLocation(name);
    if (location != -1) {
        glUniform3f(location, x, y, z);
    }
}

void ComputeShader::SetUniform(const std::string& name, float x, float y, float z, float w) const {
    GLint location = GetUniformLocation(name);
    if (location != -1) {
        glUniform4f(location, x, y, z, w);
    }
}

void ComputeShader::SetUniformMatrix2(const std::string& name, const float* matrix) const {
    GLint location = GetUniformLocation(name);
    if (location != -1) {
        glUniformMatrix2fv(location, 1, GL_FALSE, matrix);
    }
}

void ComputeShader::SetUniformMatrix3(const std::string& name, const float* matrix) const {
    GLint location = GetUniformLocation(name);
    if (location != -1) {
        glUniformMatrix3fv(location, 1, GL_FALSE, matrix);
    }
}

void ComputeShader::SetUniformMatrix4(const std::string& name, const float* matrix) const {
    GLint location = GetUniformLocation(name);
    if (location != -1) {
        glUniformMatrix4fv(location, 1, GL_FALSE, matrix);
    }
}

void ComputeShader::Dispatch(uint32_t numGroupsX, uint32_t numGroupsY, uint32_t numGroupsZ) const {
    if (m_programID != 0 && m_linked) {
        glDispatchCompute(numGroupsX, numGroupsY, numGroupsZ);
    }
}

bool ComputeShader::CompileShader() {
    m_shaderID = glCreateShader(GL_COMPUTE_SHADER);
    if (m_shaderID == 0) {
        EFFECT_LOG_E("Failed to create compute shader");
        return false;
    }
    
    const char* sourcePtr = m_sourceCode.c_str();
    glShaderSource(m_shaderID, 1, &sourcePtr, nullptr);
    glCompileShader(m_shaderID);
    
    GLint success;
    glGetShaderiv(m_shaderID, GL_COMPILE_STATUS, &success);
    
    if (!success) {
        GLint infoLogLength;
        glGetShaderiv(m_shaderID, GL_INFO_LOG_LENGTH, &infoLogLength);
        m_compileErrors.resize(infoLogLength);
        glGetShaderInfoLog(m_shaderID, infoLogLength, nullptr, &m_compileErrors[0]);
        
        EFFECT_LOG_E("Compute shader compilation failed: %{public}s", m_compileErrors.c_str());
        glDeleteShader(m_shaderID);
        m_shaderID = 0;
        return false;
    }
    
    m_compiled = true;
    return true;
}

bool ComputeShader::LinkProgram() {
    if (!m_compiled) {
        EFFECT_LOG_E("Shader not compiled, cannot link program");
        return false;
    }
    
    m_programID = glCreateProgram();
    if (m_programID == 0) {
        EFFECT_LOG_E("Failed to create shader program");
        return false;
    }
    
    glAttachShader(m_programID, m_shaderID);
    glLinkProgram(m_programID);
    
    GLint success;
    glGetProgramiv(m_programID, GL_LINK_STATUS, &success);
    
    if (!success) {
        GLint infoLogLength;
        glGetProgramiv(m_programID, GL_INFO_LOG_LENGTH, &infoLogLength);
        m_linkErrors.resize(infoLogLength);
        glGetProgramInfoLog(m_programID, infoLogLength, nullptr, &m_linkErrors[0]);
        
        EFFECT_LOG_E("Shader program linking failed: %{public}s", m_linkErrors.c_str());
        Cleanup();
        return false;
    }
    
    m_linked = true;
    return true;
}

void ComputeShader::Cleanup() {
    if (m_shaderID != 0) {
        glDeleteShader(m_shaderID);
        m_shaderID = 0;
    }
    
    if (m_programID != 0) {
        glDeleteProgram(m_programID);
        m_programID = 0;
    }
    
    m_compiled = false;
    m_linked = false;
    m_compileErrors.clear();
    m_linkErrors.clear();
    m_uniformLocationCache.clear();
}

GLint ComputeShader::GetUniformLocation(const std::string& name) const {
    auto it = m_uniformLocationCache.find(name);
    if (it != m_uniformLocationCache.end()) {
        return it->second;
    }
    
    GLint location = glGetUniformLocation(m_programID, name.c_str());
    if (location == -1) {
        EFFECT_LOG_E("Uniform '%{public}s' not found in shader program", name.c_str());
    }
    
    m_uniformLocationCache[name] = location;
    return location;
}

} // namespace Rosen
} // namespace OHOS