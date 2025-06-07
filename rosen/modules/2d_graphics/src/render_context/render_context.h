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
#include "memory_handler.h"
#ifdef ROSEN_IOS
#include "render_context_egl_defines.h"
#else
#include "EGL/egl.h"
#include "EGL/eglext.h"
#include "GLES3/gl32.h"
#endif

#include "draw/surface.h"
#include "image/gpu_context.h"
#include "memory_handler.h"
#include "surface_type.h"
#include "effect/color_space.h"

#include "render_service/core/feature/gpuComposition/rs_image_manager.h"

namespace OHOS {
namespace Rosen {
class RenderContext {
public:
    static std::shared_ptr<RenderContext> Create();
    virtual ~RenderContext() = default;
    virtual std::shared_ptr<RSImageManager> CreateImageManager() = 0;

    virtual void InitializeEglContext() { return; }
    virtual bool IsValid() const { return false; }
    virtual bool AbandonContext() { return false; }
    virtual bool SetUpGpuContext(std::shared_ptr<Drawing::GPUContext> drawingContext = nullptr) = 0;
    virtual std::string CleanAllShaderCache() const { return ""; }
    virtual std::string GetShaderCacheSize() const { return ""; }
    virtual bool IsEglContextReady() const { return false; }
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
#ifdef ROSEN_IOS
    std::shared_ptr<Drawing::ColorSpace> ColorSpace() const { return color_space_; }
    bool UpdateStorageSizeIfNecessary();
    bool ResourceMakeCurrent();
    static const EGLContext GetResourceContext();
#endif

protected:
    RenderContext() = default;
    std::shared_ptr<Drawing::GPUContext> drGPUContext_ = nullptr;
    std::shared_ptr<Drawing::Surface> surface_ = nullptr;
    bool isUniRender_ = false;
    bool isUniRenderMode_ = false;
    const std::string UNIRENDER_CACHE_DIR = "/data/service/el0/render_service";
    std::string cacheDir_;
    std::shared_ptr<MemoryHandler> mHandler_;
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

class RenderContextFactory {
public:
    static RenderContextFactory& GetInstance();

    ~RenderContextFactory()
    {
        context_ = nullptr;
    }

    std::shared_ptr<RenderContext> CreateEngine()
    {
        if (context_ == nullptr) {
            context_ = RenderContext::Create();
        }

        return context_;
    }

    std::shared_ptr<RenderContext> CreateNewEngine()
    {
        return context_;
    }

private:
    RenderContextFactory() : context_(nullptr) {}
    RenderContextFactory(const RenderContextFactory&) = delete;
    RenderContextFactory& operator=(const RenderContextFactory&) = delete;

    std::shared_ptr<RenderContext> context_;
};
} // namespace Rosen
} // namespace OHOS
#endif