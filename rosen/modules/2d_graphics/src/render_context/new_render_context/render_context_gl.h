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

#ifndef RENDER_CONTEXT_GL_H
#define RENDER_CONTEXT_GL_H

#include <memory>
#include "../render_context.h"
#include "common/rs_rect.h"


#include "EGL/egl.h"
#include "EGL/eglext.h"
#include "GLES3/gl32.h"


#include "draw/surface.h"
#include "image/gpu_context.h"
#include "memory_handler.h"
#include "surface_type.h"
#include "effect/color_space.h"

#define GLES_VERSION 2

namespace OHOS {
namespace Rosen {
class RenderContextGL : public RenderContext {

public:
    RenderContextGL();
    ~RenderContextGL() override;

    void Init() override;
    bool SetUpGpuContext(std::shared_ptr<Drawing::GPUContext> context = nullptr) override;

    void* GetEGLDisplay() const override;
    void AbandonContext() override;
    
    std::shared_ptr<Drawing::GPUContext> GetGrContext() const override;
    bool IsValid() const override;
    EGLContext CreateShareContext() override;
    void DestroyEGLSurface(EGLSurface surface) override;
private:
    bool CreatePbufferSurface();
    void InitializeEglContext();


    EGLDisplay eglDisplay_ = EGL_NO_DISPLAY;
    EGLContext eglContext_ = EGL_NO_CONTEXT;
    EGLSurface eglSurface_ = EGL_NO_SURFACE;
    std::shared_ptr<Drawing::GPUContext> grContext_;
    bool isUniRender_ = false;

    void CreateCanvas(int width, int height);
    std::shared_ptr<Drawing::Surface> AcquireSurface(int width, int height);



    std::shared_ptr<Drawing::Surface> GetSurface() const
    {
        return surface_;
    }

    void AbandonContext();

    EGLSurface CreateEGLSurface(EGLNativeWindowType eglNativeWindow);
    void MakeCurrent(EGLSurface surface, EGLContext context = EGL_NO_CONTEXT);
    void SwapBuffers(EGLSurface surface) const;
    void RenderFrame();
    EGLint QueryEglBufferAge();
    void DamageFrame(int32_t left, int32_t top, int32_t width, int32_t height);
    void DamageFrame(const std::vector<RectI> &rects);
    void ClearRedundantResources();
    void ShareMakeCurrent(EGLContext shareContext);
    void ShareMakeCurrentNoSurface(EGLContext shareContext);
    void SetAndMakeCurrentShareContex(EGLContext shareContext);
    void MakeSelfCurrent();
    EGLSurface GetEGLSurface() const
    {
        return eglSurface_;
    }

    EGLContext GetEGLContext() const
    {
        return eglContext_;
    }

    EGLDisplay GetEGLDisplay() const
    {
        return eglDisplay_;
    }

    void SetColorSpace(GraphicColorGamut colorSpace)
    {
        colorSpace_ = colorSpace;
    }

    GraphicColorGamut GetColorSpace() const
    {
        return colorSpace_;
    }

#ifndef ROSEN_CROSS_PLATFORM
    void SetPixelFormat(int32_t pixelFormat)
    {
        pixelFormat_ = pixelFormat;
    }

    int32_t GetPixelFormat() const
    {
        return pixelFormat_;
    }
#endif

    bool IsEglContextReady() const
    {
        return eglContext_ != EGL_NO_DISPLAY;
    }

    void SetCacheDir(const std::string& filePath)
    {
        cacheDir_ = filePath;
    }

    static std::shared_ptr<Drawing::ColorSpace> ConvertColorGamutToColorSpace(GraphicColorGamut colorGamut);

protected:
    std::shared_ptr<Drawing::Surface> surface_ = nullptr;

    EGLNativeWindowType nativeWindow_;

    EGLDisplay eglDisplay_ = EGL_NO_DISPLAY;
    EGLContext eglContext_ = EGL_NO_CONTEXT;
    EGLSurface eglSurface_ = EGL_NO_SURFACE;
    EGLSurface pbufferSurface_= EGL_NO_SURFACE;

    EGLConfig config_;
    GraphicColorGamut colorSpace_ = GraphicColorGamut::GRAPHIC_COLOR_GAMUT_SRGB;
    int32_t pixelFormat_ = GraphicPixelFormat::GRAPHIC_PIXEL_FMT_RGBA_8888;

    bool isUniRenderMode_ = false;
    const std::string UNIRENDER_CACHE_DIR = "/data/service/el0/render_service";
    std::string cacheDir_;
    std::shared_ptr<MemoryHandler> mHandler_;
    std::mutex shareContextMutex_;

    void InitGrContextOptions(Drawing::GPUContextOptions &options);


};
} // namespace Rosen
} // namespace OHOS
#endif
