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

namespace OHOS {
namespace Rosen {

#include <memory>
#include <mutex>
#include "common/rs_rect.h"

#ifdef ROSEN_IOS
#include "render_context_egl_defines.h"
#endif

namespace OHOS {
namespace Rosen {
class RenderContext {
public:
    static std::shared_ptr<RenderContext> Create();
    virtual ~RenderContext() = default;

    virtual void Init() = 0;
    virtual void SetUpGpuContext(std::shared_ptr<Drawing::GPUContext> drawingContext = nullptr) = 0;
    virtual void MakeCurrent() = 0;
    Drawing::GPUContext* GetDrGPUContext() const
    {
        return drGPUContext_.get();
    }

    std::shared_ptr<Drawing::GPUContext> GetSharedDrGPUContext() const
    {
        return drGPUContext_;
    }
    virtual void* GetEGLDisplay() const = 0;
    virtual void AbandonContext() = 0;
    void SetUniRenderMode(bool isUni)
    {
        isUniRender_ = isUni;
    }
    virtual EGLContext CreateShareContext()
    {
        return nullptr;
    }
    virtual std::shared_ptr<Drawing::GPUContext> GetGrContext() const = 0;
    virtual bool IsValid() const = 0;
    virtual std::string GetShaderCacheSize() const;

    virtual std::string CleanAllShaderCache() const;

#ifdef ROSEN_IOS
    std::shared_ptr<Drawing::ColorSpace> ColorSpace() const { return color_space_; }
    bool UpdateStorageSizeIfNecessary();
    bool ResourceMakeCurrent();
    static const EGLContext GetResourceContext();
#endif


protected:
    RenderContext() = default;
    std::shared_ptr<Drawing::GPUContext> drGPUContext_ = nullptr;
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
private:
    bool isUniRender_ = false;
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
            context_ = RenderContext::Create();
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
