#ifndef COMPUTE_SHADER_H
#define COMPUTE_SHADER_H

#include <GLES3/gl32.h>
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include "effect_utils.h"

#ifdef __cplusplus
extern "C" {
#endif

namespace OHOS {
namespace Rosen {

class ComputeShader {
public:
    ComputeShader(const ComputeShader&) = delete;
    ComputeShader& operator=(const ComputeShader&) = delete;
    
    ComputeShader();
    ~ComputeShader();
    
    bool CreateFromSource(const std::string& source);
    bool CreateFromBinary(const std::vector<uint8_t>& binary, GLenum format);
    bool CreateFromFile(const std::string& filePath);
    bool CompileAndLink();
    void Use() const;
    static void Unuse();
    
    void SetUniform(const std::string& name, int value) const;
    void SetUniform(const std::string& name, float value) const;
    void SetUniform(const std::string& name, float x, float y) const;
    void SetUniform(const std::string& name, float x, float y, float z) const;
    void SetUniform(const std::string& name, float x, float y, float z, float w) const;
    void SetUniformMatrix2(const std::string& name, const float* matrix) const;
    void SetUniformMatrix3(const std::string& name, const float* matrix) const;
    void SetUniformMatrix4(const std::string& name, const float* matrix) const;
    
    void Dispatch(uint32_t numGroupsX, uint32_t numGroupsY, uint32_t numGroupsZ) const;
    
    GLuint GetProgramID() const { return m_programID; }
    bool IsValid() const { return m_programID != 0 && m_compiled; }
    std::string GetCompileErrors() const { return m_compileErrors; }
    std::string GetLinkErrors() const { return m_linkErrors; }

private:
    bool CompileShader();
    bool LinkProgram();
    void Cleanup();
    GLint GetUniformLocation(const std::string& name) const;

private:
    GLuint m_programID;
    GLuint m_shaderID;
    std::string m_sourceCode;
    bool m_compiled;
    bool m_linked;
    std::string m_compileErrors;
    std::string m_linkErrors;
    mutable std::unordered_map<std::string, GLint> m_uniformLocationCache;
};

} // namespace Rosen
} // namespace OHOS

#ifdef __cplusplus
}
#endif

#endif // COMPUTE_SHADER_H