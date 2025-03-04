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
#ifndef RENDER_SERVICE_BASE_CORE_COMMON_RS_RECTANGLES_MERGER_H
#define RENDER_SERVICE_BASE_CORE_COMMON_RS_RECTANGLES_MERGER_H

#include <algorithm>
#include <utility>
#include "common/rs_occlusion_region.h"

namespace OHOS {
namespace Rosen {

class RSB_EXPORT RectsMerger {
public:
    RectsMerger() = default;
    ~RectsMerger() = default;
    // set parameters
    RectsMerger(int thresholdMergingAll, int thresholdMergingByLevel)
    {
        thresholdMergingAll_ = std::max(thresholdMergingAll, 1);
        thresholdMergingByLevel_ = std::max(thresholdMergingByLevel, 1);
    }

    std::vector<Occlusion::Rect> MergeAllRects(const std::vector<Occlusion::Rect>& rectangles,
        int expectedOutputNum, int maxTolerableCost);

private:
    Occlusion::Rect MergeSomeRects(const std::vector<Occlusion::Rect>& rectangles,
        int idx1, int idx2)
    {
        if (idx1 == idx2) {
            return Occlusion::Rect(0, 0, 0, 0);
        }
        Occlusion::Rect resultingRect = rectangles[idx1];
        for (int i = idx1 + 1; i < idx2; ++i) {
            resultingRect = MergeTwoRects(resultingRect, rectangles[i]);
        }
        return resultingRect;
    }

    // return the rectangle with minimal area, which encloses two rectangles
    Occlusion::Rect MergeTwoRects(const Occlusion::Rect& a, const Occlusion::Rect& b)
    {
        return Occlusion::Rect(
            std::min(a.left_, b.left_), std::min(a.top_, b.top_),
            std::max(a.right_, b.right_), std::max(a.bottom_, b.bottom_));
    }

    // check if one rectangles is enclosed by another rectangle
    bool IsEnclosedBy(const Occlusion::Rect& a, const Occlusion::Rect& b) const
    {
        return (b.left_ <= a.left_) && (b.top_ <= a.top_) && (b.right_ >= a.right_) && (b.bottom_ >= a.bottom_);
    }

    // calculate the explicit rectangles
    // sort by area, and then check
    void CalcExplicitRects(std::vector<Occlusion::Rect> rectangles)
    {
        std::sort(rectangles.begin(), rectangles.end(),
            [](const Occlusion::Rect& a, const Occlusion::Rect& b) { return a.Area() > b.Area();});
        explicitRects.clear();
        int numOfExplicitRects = 0;
        for (size_t i = 0; i < rectangles.size(); ++i) {
            bool isEnclosed = false;
            for (int j = 0; j < numOfExplicitRects; ++j) {
                if (IsEnclosedBy(rectangles[i], explicitRects[j])) {
                    isEnclosed = true;
                    break;
                }
            }
            if (!isEnclosed) {
                explicitRects.push_back(rectangles[i]);
                numOfExplicitRects++;
            }
        }
    }

    // all rectangles are merged into one
    std::vector<Occlusion::Rect> NaiveMerging(const std::vector<Occlusion::Rect>& rects)
    {
        std::vector<Occlusion::Rect> results = {};
        if (rects.size() == 0) {
            return results;
        }
        results.emplace_back(MergeSomeRects(rects, 0, static_cast<int>(rects.size())));
        return results;
    }

    // sort the rectangles by height, equally divide them into some groups and then merge
    std::vector<Occlusion::Rect> MergeRectsByLevel(int inputNumOfRects, int outputNumOfRects);
    // two thresholds for different cases
    int thresholdMergingAll_, thresholdMergingByLevel_;
    std::vector<Occlusion::Rect> explicitRects;
};

} // namespace Rosen
} // namespace OHOS
#endif //RENDER_SERVICE_BASE_CORE_COMMON_RS_RECTANGLES_MERGER_H