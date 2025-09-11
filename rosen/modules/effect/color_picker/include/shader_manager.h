#ifndef SHADER_MANAGER_H
#define SHADER_MANAGER_H

#include <GLES3/gl32.h>
#include <string>
#include <unordered_map>
#include <memory>
#include "compute_shader.h"
#include "effect_utils.h"

#ifdef __cplusplus
extern "C" {
#endif

namespace OHOS {
namespace Rosen {

class ShaderManager {
public:
    enum class ShaderType : int32_t {
        SHADER_REDUCE_SUM = 0,
        SHADER_RGB_TO_GRAY = 1,
        SHADER_GRAY_VARIANCE_SUM = 2,
        SHADER_CALCULATE_LUMINANCE = 3,
        SHADER_TYPE_COUNT = 4
    };
    
    ShaderManager(const ShaderManager&) = delete;
    ShaderManager& operator=(const ShaderManager&) = delete;
    
    static ShaderManager& GetInstance();
    
    bool Initialize();
    void Cleanup();
    
    std::shared_ptr<ComputeShader> GetShader(ShaderType type);
    bool ReloadShader(ShaderType type);
    bool IsInitialized() const { return m_initialized; }

private:
    ShaderManager();
    ~ShaderManager();
    
    bool LoadShaderSources();
    bool CompileShader(ShaderType type, const std::string& source);
    
    std::unordered_map<ShaderType, std::shared_ptr<ComputeShader>> m_shaders;
    std::unordered_map<ShaderType, std::string> m_shaderSources;
    bool m_initialized;
};

} // namespace Rosen
} // namespace OHOS

#ifdef __cplusplus
}
#endif

#endif // SHADER_MANAGER_H