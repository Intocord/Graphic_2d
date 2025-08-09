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

#ifndef RS_IMAGEDETAILENHANCER_THREAD_H
#define RS_IMAGEDETAILENHANCER_THREAD_H

#include "event_handler.h"
#include "common/rs_macros.h"
#include "pipeline/rs_draw_cmd.h"
#include <map>
#include <mutex>
namespace OHOS::Rosen {

class __attibute__((visibility("default"))) DetailEnhancerCallback {
public:
    virtual void MarkNodeImageDirty(uint64_t nodeId);

protected:
    DetailEnhancerCallback() = default;
    virtual ~DetailEnhancerCallback() = default;
    DetailEnhancerCallback(const DetailEnhancerCallback&) = delete;
    DetailEnhancerCallback& operator=(const DetailEnhancerCallback&) = delete;
    DetailEnhancerCallback(DetailEnhancerCallback&&) = delete;
    DetailEnhancerCallback& operator=(DetailEnhancerCallback&&) = delete;
};

class RSB_EXPORT RSImageDetailEnhancerThread final {
public:
    static RSImageDetailEnhancerThread& Instance();
    void PostTask(const std::function<void()>& task);
    int RegisterCallback(const std::shared_ptr<DetailEnhancerCallback>& callback);
    void ScaleImageAsync(std::shared_ptr<Media::PixelMap> pixelMap, Drawing::Rect dst, uint64_t nodeId,
        uint64_t imageId, std::shared_ptr<Drawing::Image> image);
    void SetOutImage(uint64_t imageId, std::shared_ptr<Drawing::Image> image);
    std::shared_ptr<Drawing::Image> GetOutImage(uint64_t imageId);
    void ReleaseOutImage(uint64_t imageId);
    void SetProcessReady(uint64_t imageId, bool flag);
    bool GetProcessReady(uint64_t imageId);

private:
    RSImageDetailEnhancerThread();
    ~RSImageDetailEnhancerThread() = default;
    RSImageDetailEnhancerThread(const RSImageDetailEnhancerThread&);
    RSImageDetailEnhancerThread(const RSImageDetailEnhancerThread&&);
    RSImageDetailEnhancerThread& operator=(const RSImageDetailEnhancerThread&);
    RSImageDetailEnhancerThread& operator=(const RSImageDetailEnhancerThread&&);

    void MarkDirty(uint64_t nodeId);
    void SetProcessStatus(uint64_t imageId, bool flag);
    bool GetProcessStatus(uint64_t imageId);
    bool IsSizeSupport(int srcWidth, int srcHeight, int dstWidth, int dstHeight);
    
    std::shared_ptr<AppExecFwk::EventRunner> runner_ = nullptr;
    std::shared_ptr<AppExecFwk::EventHandler> handler_ = nullptr;
    std::mutex outImageMapMutex_;
    std::map<uint64_t, std::shared_ptr<Drawing::Image>> outImageMap_;
    std::map<uint64_t, bool> processStatusMap_;
    std::map<uint64_t, bool> processReadyMap_;
    mutable std::mutex lock_{};
    std::shared_ptr<DetailEnhancerCallback> callback_{};
};
}
#endif