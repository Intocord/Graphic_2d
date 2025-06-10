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

#ifndef PAINTER_INCLUDE_PAINTER_CONTEXT_GRCONTEXT_H
#define PAINTER_INCLUDE_PAINTER_CONTEXT_GRCONTEXT_H

// META_BEGIN
// FIELD: BASIC_PIPELINE
// META_END

#include <memory>
#include <set>

#include "painter/context/ContextOptions.h"
#include "painter/Types.h"
#include "utils/NonCopyable.h"

class GrContextImpl;
class Image;
using MemoryOverflowCalllback = std::function<void(int, uint64_t, bool)>;
class GrContext : public std::enable_shared_from_this<GrContext>, private NonCopyable {
public:
    /**
     * @brief Create a GrContext with a new self-managed Vulkan context.
     * @return                   Pointer to created GrContext.
     */
    static std::shared_ptr<GrContext> Make();
    ~GrContext() = default;

    bool IsValid() const;

#ifdef PAINTER_SUPPORT_BATCHSUBMIT
    /**
     * @brief Flush commands of one context for PAINTER parallel scenario.
     * @version 1.0
     */
    void FlushCommands();

    /**
     * @brief Genetate submit info of one context for PAINTER parallel scenario.
     * @param seq   Submit info sequence no.
     * @version 1.0
     */
    void GenerateSubmitInfo(int seq);
#endif

    /**
    * @brief Write Pipeline Cache to disk.
    * The interface will trigger an asynchronous storage operation.
    * @version 1.0
    */
    void StorePipelineCache();

    GrContextImpl* Direct() // tmp to access ctx
    {
        return mGrContextImpl.get();
    }

    bool operator==(const GrContext& that) const
    {
        return mGrContextImpl == that.mGrContextImpl;
    }
private:
    GrContext();

    std::shared_ptr<GrContextImpl> mGrContextImpl;
};

#endif // PAINTER_INCLUDE_PAINTER_CONTEXT_GRCONTEXT_H
