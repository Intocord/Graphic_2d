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

    bool Init() override;
    bool AbandonContext() override;
    std::string GetShaderCacheSize() const override;
    std::string CleanAllShaderCache() const override;
    bool SetUpGpuContext(std::shared_ptr<Drawing::GPUContext> context = nullptr) override;

    // move over form drawing_surface_utils.h
    std::shared_ptr<Drawing::Surface> CreateFromWindow(Drawing::GPUContext* gpuContext,
        const Drawing::ImageInfo& imageInfo, void* window,
        std::shared_ptr<Drawing::GPUContext> context = nullptr) override;
    bool FlushSurface(Drawing::Surface* surface) override;
    void InsertSurface(std::shared_ptr<Drawing::Surface> surface, Drawing::GPUContext* gpuContext) override;
    void RemoveSurface(Drawing::Surface* surface) override;
    // end of move

    std::shared_ptr<Drawing::Surface> AcquireSurface(int width, int height) override;
    void RenderFrame() override;
    void DamageFrame(const std::vector<RectI> &rects) override;
    void ClearRedundantResources() override;
    void CreateShareContext() override;
    void DestroyShareContext() override;
    int32_t QueryEglBufferAge() override;

    EGLContext CreateEGLShareContext();
    void DestroyEGLSurface(EGLSurface surface);
    EGLSurface CreateEGLSurface(EGLNativeWindowType eglNativeWindow);
    void MakeCurrent(EGLSurface surface, EGLContext context = EGL_NO_CONTEXT);
    void SwapBuffers(EGLSurface surface) const;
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

private:
    bool IsEglContextReady() const
    {
        return eglContext_ != EGL_NO_CONTEXT;
    }

    void InitializeEglContext();
    void CreatePbufferSurface();

    EGLConfig config_;
    EGLNativeWindowType nativeWindow_;
    EGLDisplay eglDisplay_ = EGL_NO_DISPLAY;
    EGLContext eglContext_ = EGL_NO_CONTEXT;
    EGLSurface eglSurface_ = EGL_NO_SURFACE;
    EGLSurface pbufferSurface_ = EGL_NO_SURFACE;
    EGLContext eglShareContext_ = EGL_NO_CONTEXT;

    const std::string UNIRENDER_CACHE_DIR = "/data/service/el0/render_service";
};
} // namespace Rosen
} // namespace OHOS
#endif
