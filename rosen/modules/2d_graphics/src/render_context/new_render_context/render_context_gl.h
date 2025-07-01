/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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
#include "render_context/render_context.h"
#include "common/rs_rect.h"

#include "EGL/egl.h"
#include "EGL/eglext.h"
#include "GLES3/gl32.h"

namespace OHOS {
namespace Rosen {
class RenderContextGL : public RenderContext {

public:
    RenderContextGL();
    ~RenderContextGL() override;

    bool IsValid() const override;
    bool AbandonContext() override;
    std::string GetShaderCacheSize() const override;
    std::string CleanAllShaderCache() const override;
    bool SetUpGpuContext(std::shared_ptr<Drawing::GPUContext> context = nullptr) override;

    void InitializeEglContext() override;
    EGLContext CreateShareContext() override;
    void DestroyEGLSurface(EGLSurface surface) override;
    void CreatePbufferSurface() override;

    std::shared_ptr<Drawing::Surface> AcquireSurface(int width, int height) override;
    EGLSurface CreateEGLSurface(EGLNativeWindowType eglNativeWindow) override;
    void MakeCurrent(EGLSurface surface, EGLContext context = EGL_NO_CONTEXT) override;
    void SwapBuffers(EGLSurface surface) const override;
    void RenderFrame() override;
    EGLint QueryEglBufferAge() override;
    void DamageFrame(const std::vector<RectI> &rects) override;
    void ClearRedundantResources() override;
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
        return eglContext_ != EGL_NO_CONTEXT;
    }

    EGLDisplay eglDisplay_ = EGL_NO_DISPLAY;
    EGLContext eglContext_ = EGL_NO_CONTEXT;
    EGLSurface eglSurface_ = EGL_NO_SURFACE;
    EGLSurface pbufferSurface_ = EGL_NO_SURFACE;
    const std::string UNIRENDER_CACHE_DIR = "/data/service/el0/render_service";
private:
    std::mutex shareContextMutex_;

    EGLConfig config_;
    EGLNativeWindowType nativeWindow_;

    int32_t pixelFormat_ = GraphicPixelFormat::GRAPHIC_PIXEL_FMT_RGBA_8888;
    GraphicColorGamut colorSpace_ = GraphicColorGamut::GRAPHIC_COLOR_GAMUT_SRGB;
};
} // namespace Rosen
} // namespace OHOS
#endif
