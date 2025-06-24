/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef RENDER_CONTEXT_H
#define RENDER_CONTEXT_H

#include <memory>
#include <mutex>
#include "common/rs_rect.h"

#ifdef ROSEN_IOS
#include "render_context_egl_defines.h"
#else
#include "EGL/egl.h"
#include "EGL/eglext.h"
#include "GLES3/gl32.h"
#endif

#include "draw/surface.h"

// #include "image/gpu_context.h"
#include "memory_handler.h"
#include "surface_type.h"
// #include "effect/color_space.h"
#include "shader_cache.h"

namespace OHOS {
namespace Rosen {
class RenderContext {
public:
    static std::shared_ptr<RenderContext> Create();
    virtual ~RenderContext() = default;

    virtual bool IsValid() const = 0;
    virtual bool AbandonContext() = 0;
    virtual std::string GetShaderCacheSize() const = 0;
    virtual std::string CleanAllShaderCache() const = 0;
    virtual bool SetUpGpuContext(std::shared_ptr<Drawing::GPUContext> drawingContext = nullptr) = 0;

    void SetUniRenderMode(bool isUni)
    {
        isUniRender_ = isUni;
    }

    void SetCacheDir(const std::string& filePath)
    {
        cacheDir_ = filePath;
    }

    void SetDrGPUContext(std::shared_ptr<Drawing::GPUContext> drawingContext)
    {
        drGPUContext_ = drawingContext;
    }

    Drawing::GPUContext* GetDrGPUContext() const
    {
        return drGPUContext_.get();
    }

    std::shared_ptr<Drawing::GPUContext> GetSharedDrGPUContext() const
    {
        return drGPUContext_;
    }

    std::shared_ptr<Drawing::Surface> GetSurface() const
    {
        return surface_;
    }

    static std::shared_ptr<Drawing::ColorSpace> ConvertColorGamutToColorSpace(GraphicColorGamut colorGamut);
#ifdef ROSEN_IOS
    std::shared_ptr<Drawing::ColorSpace> ColorSpace() const { return color_space_; }
    bool UpdateStorageSizeIfNecessary();
    bool ResourceMakeCurrent();
    static const EGLContext GetResourceContext();
#endif

    // EGL special function
    virtual EGLSurface GetEGLSurface() const { return EGL_NO_SURFACE; }
    virtual EGLContext GetEGLContext() const { return EGL_NO_CONTEXT; }
    virtual EGLDisplay GetEGLDisplay() const { return EGL_NO_DISPLAY; }
    virtual void InitializeEglContext() { return; }
    virtual EGLContext CreateShareContext() { return EGL_NO_CONTEXT; }
    virtual void DestroyEGLSurface(EGLSurface surface) { return; }
    virtual void CreatePbufferSurface() { return; }
    virtual std::shared_ptr<Drawing::Surface> AcquireSurface(int width, int height) { return nullptr; }
    virtual EGLSurface CreateEGLSurface(EGLNativeWindowType eglNativeWindow) { return EGL_NO_SURFACE; }
    virtual void MakeCurrent(EGLSurface surface, EGLContext context = EGL_NO_CONTEXT) { return; }
    virtual void SwapBuffers(EGLSurface surface) const { return; }
    virtual void RenderFrame() { return; }
    virtual EGLint QueryEglBufferAge() { return 0; }
    virtual void DamageFrame(const std::vector<RectI> &rects) { return; }
    virtual void ClearRedundantResources() { return; }
    virtual void MakeSelfCurrent() { return; }
    virtual void SetColorSpace(GraphicColorGamut colorSpace) { return; }
    virtual GraphicColorGamut GetColorSpace() const { return GraphicColorGamut::GRAPHIC_COLOR_GAMUT_INVALID; }
    virtual bool IsEglContextReady() const { return false; }
#ifndef ROSEN_CROSS_PLATFORM
    virtual void SetPixelFormat(int32_t pixelFormat) { return; }
    virtual int32_t GetPixelFormat() const { return 0; }
#endif

    // vulkan special function
    virtual bool CheckShaderCacheOverSoftLimit() const { return false; }

protected:
    RenderContext() = default;
    std::shared_ptr<Drawing::GPUContext> drGPUContext_ = nullptr;
    std::shared_ptr<Drawing::Surface> surface_ = nullptr;
    bool isUniRender_ = false;
    bool isUniRenderMode_ = false;
    std::string cacheDir_ = "";
    std::shared_ptr<MemoryHandler> mHandler_ = nullptr;

#ifdef ROSEN_IOS
    std::shared_ptr<Drawing::ColorSpace> color_space_ = nullptr;
    void *layer_ = nullptr;
    static EGLContext resourceContext;
    static std::mutex resourceContextMutex;

    uint32_t framebuffer_ = 0;
    uint32_t colorbuffer_ = 0;
    int32_t storage_width_ = 0;
    int32_t storage_height_ = 0;
    bool valid_ = false;
#endif
};
} // namespace Rosen
} // namespace OHOS
#endif