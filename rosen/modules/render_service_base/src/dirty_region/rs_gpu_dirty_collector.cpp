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

#include "dirty_region/rs_gpu_dirty_collector.h"

namespace OHOS {
namespace Rosen {
BufferSelfDrawingData* RSGpuDirtyCollector::GpuDirtyRegionCompute(const sptr<SurfaceBuffer> &buffer) {
    BlobDataType* data = nullptr;
    BufferSelfDrawingData* src = nullptr;
    std::vector<uint8_t> rec;
    int32_t ret = buffer->GetMetadata(ATTRKEY_GPU_DIRTY_REGION, rec);
    if (ret == GSERROR_OK && rec.size() == sizeof(BlobDataType)) {
        data = reinterpret_cast<BlobDataType*>(rec.data());
        src = reinterpret_cast<BufferSelfDrawingData*>(data->vaddr);
        src->gpuDirtyEnbale = true;
    }
    return src;
}
} // namespace Rosen
} // namespace OHOS
