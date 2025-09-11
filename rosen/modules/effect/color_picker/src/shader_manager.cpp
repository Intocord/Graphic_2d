#include "shader_manager.h"
#include <vector>

namespace OHOS {
namespace Rosen {

namespace {
static const std::string REDUCE_SUM_SHADER_SOURCE = R"(
#version 320 es
precision highp float;
precision highp int;
precision highp image2D;

layout(local_size_x = 32, local_size_y = 32) in;

layout(binding = 0, r32f) uniform readonly highp image2D u_inputTexture;

layout(std430, binding = 1) buffer PartialSumBuffer {
    float partialSums[];
};

// 32x32 = 1024
shared float sharedData[1024]; 

void main() {
    ivec2 texelCoord = ivec2(gl_GlobalInvocationID.xy);
    ivec2 textureSize = imageSize(u_inputTexture);
    
    uint localIndex = gl_LocalInvocationID.y * gl_WorkGroupSize.x + gl_LocalInvocationID.x;
    
    if (texelCoord.x < textureSize.x && texelCoord.y < textureSize.y) {
        sharedData[localIndex] = imageLoad(u_inputTexture, texelCoord).r;
    } else {
        sharedData[localIndex] = 0.0;
    }
    
    barrier();
    
    for (uint offset = gl_WorkGroupSize.x * gl_WorkGroupSize.y / 2u; offset > 0u; offset >>= 1u) {
        if (localIndex < offset) {
            sharedData[localIndex] += sharedData[localIndex + offset];
        }
        barrier();
    }
    
    if (localIndex == 0u) {
        uint groupIndex = gl_WorkGroupID.y * gl_NumWorkGroups.x + gl_WorkGroupID.x;
        partialSums[groupIndex] = sharedData[0];
    }
}
)";

static const std::string RGB_TO_GRAY_SHADER_SOURCE = R"(
#version 320 es
precision highp float;
precision highp int;
precision highp image2D;

layout(local_size_x = 32, local_size_y = 32) in;

uniform sampler2D u_texture;

layout(binding = 1, r32f) uniform writeonly image2D u_outputTexture;

const float RED_GRAY_RATIO = 0.299;
const float GREEN_GRAY_RATIO = 0.587;
const float BLUE_GRAY_RATIO = 0.114;

float rgbToGray(vec3 rgb) {
    return dot(rgb, vec3(RED_GRAY_RATIO, GREEN_GRAY_RATIO, BLUE_GRAY_RATIO));
}

void main() {
    ivec2 texelCoord = ivec2(gl_GlobalInvocationID.xy);
    
    vec4 color = texelFetch(u_texture, texelCoord, 0);
    
    float gray = rgbToGray(color.rgb);
    
    imageStore(u_outputTexture, texelCoord, vec4(gray, 0, 0, 1.0f));
}
)";

static const std::string GRAY_VARIANCE_SUM_SHADER_SOURCE = R"(
#version 320 es
precision highp float;
precision highp int;
precision highp image2D;

layout(local_size_x = 32, local_size_y = 32) in;

layout(binding = 0, r32f) uniform readonly highp image2D u_inputTexture;

uniform float average;

layout(std430, binding = 1) buffer PartialSumBuffer {
    float partialSums[];
};

// 32x32 = 1024
shared float sharedData[1024];

void main() {
    ivec2 texelCoord = ivec2(gl_GlobalInvocationID.xy);
    ivec2 textureSize = imageSize(u_inputTexture);
    
    uint localIndex = gl_LocalInvocationID.y * gl_WorkGroupSize.x + gl_LocalInvocationID.x;
    
    if (texelCoord.x < textureSize.x && texelCoord.y < textureSize.y) {
        float diff = abs(imageLoad(u_inputTexture, texelCoord).r - average);
        sharedData[localIndex] = diff * diff;
    } else {
        sharedData[localIndex] = 0.0;
    }
    
    barrier();
    
    for (uint offset = gl_WorkGroupSize.x * gl_WorkGroupSize.y / 2u; offset > 0u; offset >>= 1u) {
        if (localIndex < offset) {
            sharedData[localIndex] += sharedData[localIndex + offset];
        }
        barrier();
    }
    
    if (localIndex == 0u) {
        uint groupIndex = gl_WorkGroupID.y * gl_NumWorkGroups.x + gl_WorkGroupID.x;
        partialSums[groupIndex] = sharedData[0];
    }
}
)";

static const std::string CALCULATE_LUMINANCE_SHADER_SOURCE = R"(
#version 320 es
precision highp float;
precision highp int;
precision highp image2D;

layout(local_size_x = 32, local_size_y = 32) in;

uniform sampler2D u_texture;

layout(binding = 1, r32f) uniform writeonly image2D u_outputTexture;

float calcRelativeLum8888(vec4 color) {
    float r = color.r <= 0.03928 ? color.r / 12.92 : pow((color.r + 0.055) / 1.055, 2.4);
    float g = color.g <= 0.03928 ? color.g / 12.92 : pow((color.g + 0.055) / 1.055, 2.4);
    float b = color.b <= 0.03928 ? color.b / 12.92 : pow((color.b + 0.055) / 1.055, 2.4);
    return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}

void main() {
    ivec2 texelCoord = ivec2(gl_GlobalInvocationID.xy);
    
    vec4 color = texelFetch(u_texture, texelCoord, 0);
    
    float luminance = calcRelativeLum8888(color);
    
    imageStore(u_outputTexture, texelCoord, vec4(luminance, 0, 0, 1.0f));
}
)";
} // namespace

ShaderManager& ShaderManager::GetInstance() {
    static ShaderManager instance;
    return instance;
}

ShaderManager::ShaderManager() 
    : m_initialized(false) {
}

ShaderManager::~ShaderManager() {
    Cleanup();
}

bool ShaderManager::Initialize() {
    if (m_initialized) {
        return true;
    }
    
    if (!LoadShaderSources()) {
        EFFECT_LOG_E("Failed to load shader sources");
        return false;
    }
    
    for (int i = 0; i < static_cast<int>(ShaderType::SHADER_TYPE_COUNT); ++i) {
        ShaderType type = static_cast<ShaderType>(i);
        if (!CompileShader(type, m_shaderSources[type])) {
            EFFECT_LOG_E("Failed to compile shader type: %{public}d", i);
            Cleanup();
            return false;
        }
    }
    
    m_initialized = true;
    EFFECT_LOG_I("Shader manager initialized successfully");
    return true;
}

void ShaderManager::Cleanup() {
    // for (auto& pair : m_shaders) {

    // }
    m_shaders.clear();
    m_shaderSources.clear();
    m_initialized = false;
}

bool ShaderManager::LoadShaderSources() {
    m_shaderSources[ShaderType::SHADER_REDUCE_SUM] = REDUCE_SUM_SHADER_SOURCE;
    m_shaderSources[ShaderType::SHADER_RGB_TO_GRAY] = RGB_TO_GRAY_SHADER_SOURCE;
    m_shaderSources[ShaderType::SHADER_GRAY_VARIANCE_SUM] = GRAY_VARIANCE_SUM_SHADER_SOURCE;
    m_shaderSources[ShaderType::SHADER_CALCULATE_LUMINANCE] = CALCULATE_LUMINANCE_SHADER_SOURCE;
    
    return true;
}

bool ShaderManager::CompileShader(ShaderType type, const std::string& source) {
    auto shader = std::make_shared<ComputeShader>();
    
    if (!shader->CreateFromSource(source)) {
        EFFECT_LOG_E("Failed to create shader from source for type: %{public}d", type);
        return false;
    }
    
    if (!shader->CompileAndLink()) {
        EFFECT_LOG_E("Failed to compile/link shader for type: %{public}d", type);
        EFFECT_LOG_E("Compile errors: %{public}s", shader->GetCompileErrors().c_str());
        EFFECT_LOG_E("Link errors: %{public}s", shader->GetLinkErrors().c_str());
        return false;
    }
    
    m_shaders[type] = shader;
    return true;
}

std::shared_ptr<ComputeShader> ShaderManager::GetShader(ShaderType type) {
    auto it = m_shaders.find(type);
    if (it != m_shaders.end()) {
        return it->second;
    }
    
    EFFECT_LOG_E("Shader type not found: %{public}d", type);
    return nullptr;
}

bool ShaderManager::ReloadShader(ShaderType type) {
    auto it = m_shaderSources.find(type);
    if (it == m_shaderSources.end()) {
        EFFECT_LOG_E("Shader source not found for type: %{public}d", type);
        return false;
    }
    
    return CompileShader(type, it->second);
}

} // namespace Rosen
} // namespace OHOS