#ifndef EGL_MANAGER_H
#define EGL_MANAGER_H

#include <GLES3/gl32.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <cstdint>
#include <string>

#ifdef __cplusplus
extern "C" {
#endif

namespace OHOS {
namespace Rosen {

class EglManager {
public:
    EglManager(const EglManager&) = delete;
    EglManager& operator=(const EglManager&) = delete;
    
    static EglManager& GetInstance();

    
    bool Initialize(uint32_t width, uint32_t height);
    void Terminate();
    bool MakeCurrent() const;
    bool ReleaseCurrent();
    bool SwapBuffers();

    EGLDisplay GetDisplay() const { return m_eglDisplay; }
    EGLContext GetContext() const { return m_eglContext; }
    EGLSurface GetSurface() const { return m_eglSurface; }
    bool IsValid() const;
    std::string GetErrorString() const;
    uint32_t GetWidth() const { return m_width; } 
    uint32_t GetHeight() const { return m_height; }
    std::string GetGLVersion() const;
private:
    bool ChooseConfig();
    bool CreateContext();
    bool CreateSurface(uint32_t width, uint32_t height);
    bool CheckEGLError(const std::string& msg) const;

private:
    EglManager();
    ~EglManager();

    EGLDisplay m_eglDisplay;
    EGLContext m_eglContext;
    EGLSurface m_eglSurface;
    EGLConfig  m_eglConfig;
    
    uint32_t m_width;
    uint32_t m_height;
    
    bool m_initialized;
};
}  // namespace Rosen
}  // namespace OHOS

#ifdef __cplusplus
}
#endif

#endif // EGL_MANAGER_H