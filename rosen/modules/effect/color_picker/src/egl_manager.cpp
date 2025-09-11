#include "egl_manager.h"
#include "effect_utils.h"
#include <sstream>
#include <iostream>
#include <cassert>

#ifdef __cplusplus
extern "C" {
#endif

namespace OHOS {
namespace Rosen {
    
EglManager& EglManager::GetInstance() {
    static EglManager instance;
    return instance;
}

EglManager::EglManager() 
    : m_eglDisplay(EGL_NO_DISPLAY)
    , m_eglContext(EGL_NO_CONTEXT)
    , m_eglSurface(EGL_NO_SURFACE)
    , m_eglConfig(nullptr)
    , m_width(0)
    , m_height(0)
    , m_initialized(false) {
}

EglManager::~EglManager() {
    Terminate();
}

bool EglManager::Initialize(uint32_t width, uint32_t height) {
    if (m_initialized) {
        EFFECT_LOG_E("EGL already initialized");
        return true;
    }
    
    if (width == 0 || height == 0) {
        EFFECT_LOG_I("Invalid surface dimensions: %{public}d x %{public}d", width, height);
        return false;
    }
    
    m_width = width;
    m_height = height;
    
    m_eglDisplay = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (m_eglDisplay == EGL_NO_DISPLAY) {
        EFFECT_LOG_E("Failed to get EGL display");
        return false;
    }
    
    EGLint major, minor;
    if (!eglInitialize(m_eglDisplay, &major, &minor)) {
        EFFECT_LOG_E("Failed to initialize EGL");
        return false;
    }
    
    EFFECT_LOG_I("Initialized EGL %{public}d.%{public}d", major, minor);
    
    const char* eglExtensions = eglQueryString(m_eglDisplay, EGL_EXTENSIONS);
    if (!eglExtensions || strstr(eglExtensions, "EGL_KHR_create_context") == nullptr) {
        EFFECT_LOG_E("EGL does not support EGL_KHR_create_context extension");
        Terminate();
        return false;
    }
    
    if (!ChooseConfig()) {
        EFFECT_LOG_E("Failed to choose EGL config");
        Terminate();
        return false;
    }
    
    if (!CreateSurface(width, height)) {
        EFFECT_LOG_E("Failed to create EGL surface");
        Terminate();
        return false;
    }
    
    if (!CreateContext()) {
        EFFECT_LOG_E("Failed to create EGL context");
        Terminate();
        return false;
    }
    
    if (!MakeCurrent()) {
        EFFECT_LOG_E("Failed to make EGL context current");
        Terminate();
        return false;
    }
    
    m_initialized = true;
    EFFECT_LOG_I("EGL initialized successfully for offscreen rendering: %{public}d.%{public}d", width, height);
    return true;
}

void EglManager::Terminate() {
    if (m_eglDisplay != EGL_NO_DISPLAY) {
        ReleaseCurrent();
        
        if (m_eglContext != EGL_NO_CONTEXT) {
            eglDestroyContext(m_eglDisplay, m_eglContext);
            m_eglContext = EGL_NO_CONTEXT;
        }
        
        if (m_eglSurface != EGL_NO_SURFACE) {
            eglDestroySurface(m_eglDisplay, m_eglSurface);
            m_eglSurface = EGL_NO_SURFACE;
        }
        
        eglTerminate(m_eglDisplay);
        m_eglDisplay = EGL_NO_DISPLAY;
    }
    
    m_width = 0;
    m_height = 0;
    m_initialized = false;
    EFFECT_LOG_I("EGL terminated");
}

bool EglManager::MakeCurrent() const {
    if (!m_initialized) {
        EFFECT_LOG_E("EGL not initialized");
        return false;
    }
    
    return eglMakeCurrent(m_eglDisplay, m_eglSurface, m_eglSurface, m_eglContext);
}

bool EglManager::ReleaseCurrent() {
    if (m_eglDisplay == EGL_NO_DISPLAY) {
        return true;
    }
    
    return eglMakeCurrent(m_eglDisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
}

bool EglManager::SwapBuffers() {
    if (!m_initialized) {
        EFFECT_LOG_E("EGL not initialized");
        return false;
    }
    
    return eglSwapBuffers(m_eglDisplay, m_eglSurface);
}

bool EglManager::IsValid() const {
    return m_initialized && 
           m_eglDisplay != EGL_NO_DISPLAY &&
           m_eglContext != EGL_NO_CONTEXT &&
           m_eglSurface != EGL_NO_SURFACE;
}

std::string EglManager::GetErrorString() const {
    EGLint error = eglGetError();
    switch (error) {
        case EGL_SUCCESS: return "EGL_SUCCESS: No error";
        case EGL_NOT_INITIALIZED: return "EGL_NOT_INITIALIZED: EGL is not initialized";
        case EGL_BAD_ACCESS: return "EGL_BAD_ACCESS: EGL cannot access a requested resource";
        case EGL_BAD_ALLOC: return "EGL_BAD_ALLOC: EGL failed to allocate resources";
        case EGL_BAD_ATTRIBUTE: return "EGL_BAD_ATTRIBUTE: An unrecognized attribute or attribute value was passed";
        case EGL_BAD_CONTEXT: return "EGL_BAD_CONTEXT: An EGLContext argument does not name a valid EGL context";
        case EGL_BAD_CONFIG: return "EGL_BAD_CONFIG: An EGLConfig argument does not name a valid EGL config";
        case EGL_BAD_CURRENT_SURFACE: return "EGL_BAD_CURRENT_SURFACE: The current surface of the calling thread is no longer valid";
        case EGL_BAD_DISPLAY: return "EGL_BAD_DISPLAY: An EGLDisplay argument does not name a valid EGL display";
        case EGL_BAD_SURFACE: return "EGL_BAD_SURFACE: An EGLSurface argument does not name a valid EGL surface";
        case EGL_BAD_MATCH: return "EGL_BAD_MATCH: Arguments are inconsistent";
        case EGL_BAD_PARAMETER: return "EGL_BAD_PARAMETER: One or more argument values are invalid";
        case EGL_BAD_NATIVE_PIXMAP: return "EGL_BAD_NATIVE_PIXMAP: A NativePixmapType argument does not refer to a valid native pixmap";
        case EGL_BAD_NATIVE_WINDOW: return "EGL_BAD_NATIVE_WINDOW: A NativeWindowType argument does not refer to a valid native window";
        case EGL_CONTEXT_LOST: return "EGL_CONTEXT_LOST: A power management event has occurred";
        default: {
            std::stringstream ss;
            ss << "Unknown EGL error: 0x" << std::hex << error;
            return ss.str();
        }
    }
}

std::string EglManager::GetGLVersion() const {
    if (!m_initialized) {
        return "Not initialized";
    }
    
    MakeCurrent();
    
    const GLubyte* version = glGetString(GL_VERSION);
    if (version) {
        return reinterpret_cast<const char*>(version);
    }
    
    return "Unknown";
}

bool EglManager::ChooseConfig() {
    const EGLint configAttribs[] = {
        EGL_SURFACE_TYPE, EGL_PBUFFER_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
        EGL_RED_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8,
        EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 24,
        EGL_STENCIL_SIZE, 8,
        EGL_NONE
    };
    
    EGLint numConfigs;
    if (!eglChooseConfig(m_eglDisplay, configAttribs, nullptr, 0, &numConfigs) || numConfigs == 0) {
        EFFECT_LOG_E("No matching EGL configs found");
        return false;
    }
    
    EGLConfig* configs = new EGLConfig[numConfigs];
    if (!eglChooseConfig(m_eglDisplay, configAttribs, configs, numConfigs, &numConfigs)) {
        EFFECT_LOG_E("Failed to choose EGL config");
        delete[] configs;
        return false;
    }
    
    if (numConfigs > 0) {
        m_eglConfig = configs[0];
        
        EGLint red, green, blue, alpha, depth, stencil;
        eglGetConfigAttrib(m_eglDisplay, m_eglConfig, EGL_RED_SIZE, &red);
        eglGetConfigAttrib(m_eglDisplay, m_eglConfig, EGL_GREEN_SIZE, &green);
        eglGetConfigAttrib(m_eglDisplay, m_eglConfig, EGL_BLUE_SIZE, &blue);
        eglGetConfigAttrib(m_eglDisplay, m_eglConfig, EGL_ALPHA_SIZE, &alpha);
        eglGetConfigAttrib(m_eglDisplay, m_eglConfig, EGL_DEPTH_SIZE, &depth);
        eglGetConfigAttrib(m_eglDisplay, m_eglConfig, EGL_STENCIL_SIZE, &stencil);
        
        std::cout << "Selected EGL config: R" << red << "G" << green << "B" << blue 
                  << "A" << alpha << " D" << depth << "S" << stencil << std::endl;
        
        delete[] configs;
        return true;
    }
    
    EFFECT_LOG_E("No suitable EGL config found");
    delete[] configs;
    return false;
}

bool EglManager::CreateContext() {
    const EGLint contextAttribs32[] = {
        EGL_CONTEXT_MAJOR_VERSION, 3,
        EGL_CONTEXT_MINOR_VERSION, 2,
        EGL_NONE
    };
    
    m_eglContext = eglCreateContext(m_eglDisplay, m_eglConfig, EGL_NO_CONTEXT, contextAttribs32);
    
    if (m_eglContext == EGL_NO_CONTEXT) {
        std::cerr << "Failed to create OpenGL ES 3.2 context: " << GetErrorString() << std::endl;
        
        const EGLint contextAttribs31[] = {
            EGL_CONTEXT_MAJOR_VERSION, 3,
            EGL_CONTEXT_MINOR_VERSION, 1,
            EGL_NONE
        };
        
        m_eglContext = eglCreateContext(m_eglDisplay, m_eglConfig, EGL_NO_CONTEXT, contextAttribs31);
        
        if (m_eglContext == EGL_NO_CONTEXT) {
            std::cerr << "Failed to create OpenGL ES 3.1 context: " << GetErrorString() << std::endl;
            return false;
        } else {
            EFFECT_LOG_I("Created OpenGL ES 3.1 context");
        }
    } else {
        EFFECT_LOG_I("Created OpenGL ES 3.2 context");
    }
    
    return true;
}


bool EglManager::CreateSurface(uint32_t width, uint32_t height) {
    const EGLint surfaceAttribs[] = {
        EGL_WIDTH, static_cast<EGLint>(width),
        EGL_HEIGHT, static_cast<EGLint>(height),
        EGL_NONE
    };
    
    m_eglSurface = eglCreatePbufferSurface(m_eglDisplay, m_eglConfig, surfaceAttribs);
    
    if (m_eglSurface == EGL_NO_SURFACE) {
        std::cerr << "Failed to create EGL surface: " << GetErrorString() << std::endl;
        return false;
    }
    
    std::cout << "EGL Pbuffer surface created: " << width << "x" << height << std::endl;
    return true;
}

bool EglManager::CheckEGLError(const std::string& msg) const {
    EGLint error = eglGetError();
    if (error != EGL_SUCCESS) {
        std::cerr << msg << ": " << GetErrorString() << std::endl;
        return true;
    }
    return false;
}

} // namespace Rosen
} // namespace OHOS

#ifdef __cplusplus
}
#endif