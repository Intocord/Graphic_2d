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

#ifndef RENDER_CONTEXT_OLD_H
#define RENDER_CONTEXT_OLD_H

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
#include "image/gpu_context.h"
#include "render_context/memory_handler.h"
#include "surface_type.h"
#include "effect/color_space.h"

#include "render_context/render_context.h"

#define GLES_VERSION 2
namespace OHOS {
namespace Rosen {
class RenderContextOld : public RenderContext {
public:
    bool IsValid() const override { return false; }

    RenderContextOld();
    virtual ~RenderContextOld();
    std::shared_ptr<Drawing::Surface> AcquireSurface(int width, int height) override;

    void InitializeEglContext() override;

    bool SetUpGpuContext(std::shared_ptr<Drawing::GPUContext> drawingContext = nullptr) override;

    bool AbandonContext() override;

    EGLSurface CreateEGLSurface(EGLNativeWindowType eglNativeWindow) override;
    void DestroyEGLSurface(EGLSurface surface) override;
    void MakeCurrent(EGLSurface surface, EGLContext context = EGL_NO_CONTEXT) override;
    void SwapBuffers(EGLSurface surface) const override;
    void RenderFrame() override;
    EGLint QueryEglBufferAge() override;
    void DamageFrame(const std::vector<RectI> &rects) override;
    void ClearRedundantResources() override;
    void CreatePbufferSurface() override;
    void MakeSelfCurrent() override;
    EGLSurface GetEGLSurface() const override
    {
        return eglSurface_;
    }

    EGLContext GetEGLContext() const override
    {
        return eglContext_;
    }

    EGLDisplay GetEGLDisplay() const override
    {
        return eglDisplay_;
    }

    void SetColorSpace(GraphicColorGamut colorSpace) override
    {
        colorSpace_ = colorSpace;
    }

    GraphicColorGamut GetColorSpace() const override
    {
        return colorSpace_;
    }

#ifndef ROSEN_CROSS_PLATFORM
    void SetPixelFormat(int32_t pixelFormat) override
    {
        pixelFormat_ = pixelFormat;
    }

    int32_t GetPixelFormat() const override
    {
        return pixelFormat_;
    }
#endif

    bool IsEglContextReady() const override
    {
        return eglContext_ != EGL_NO_DISPLAY;
    }

#if defined(RS_ENABLE_VK)
    bool CheckShaderCacheOverSoftLimit() const override;
#endif
#if defined(RS_ENABLE_GL) || defined(RS_ENABLE_VK)
    std::string GetShaderCacheSize() const override;

    std::string CleanAllShaderCache() const override;
#endif
    EGLContext CreateShareContext() override;
#ifdef ROSEN_IOS
    std::shared_ptr<Drawing::ColorSpace> ColorSpace() const { return color_space_; }
#endif

protected:

    EGLNativeWindowType nativeWindow_;

    EGLDisplay eglDisplay_ = EGL_NO_DISPLAY;
    EGLContext eglContext_ = EGL_NO_CONTEXT;
    EGLSurface eglSurface_ = EGL_NO_SURFACE;
    EGLSurface pbufferSurface_= EGL_NO_SURFACE;

    EGLConfig config_;
    GraphicColorGamut colorSpace_ = GraphicColorGamut::GRAPHIC_COLOR_GAMUT_SRGB;
    int32_t pixelFormat_ = GraphicPixelFormat::GRAPHIC_PIXEL_FMT_RGBA_8888;

    const std::string UNIRENDER_CACHE_DIR = "/data/service/el0/render_service";
    std::mutex shareContextMutex_;
};

class RenderContextFactory {
public:
    static RenderContextFactory& GetInstance();

    ~RenderContextFactory()
    {
        if (context_ != nullptr) {
            delete context_;
        }
        context_ = nullptr;
    }

    RenderContext* CreateEngine()
    {
        if (context_ == nullptr) {
            context_ = new RenderContextOld();
        }

        return context_;
    }

    RenderContext* CreateNewEngine()
    {
        return context_;
    }

private:
    RenderContextFactory() : context_(nullptr) {}
    RenderContextFactory(const RenderContextFactory&) = delete;
    RenderContextFactory& operator=(const RenderContextFactory&) = delete;

    RenderContext* context_;
};
} // namespace Rosen
} // namespace OHOS
#endif
