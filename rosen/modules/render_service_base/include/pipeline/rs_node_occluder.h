/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#ifndef ROSEN_RENDER_SERVICE_BASE_PIPELINE_RS_NODE_OCCLUDER_H
#define ROSEN_RENDER_SERVICE_BASE_PIPELINE_RS_NODE_OCCLUDER_H

#include <cstdint>
#include <vector>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <string.h>
#include <algorithm>
#include <unordered_map>
#include "common/rs_macros.h"
#include <mutex>
#include "rs_trace.h"
#include <list>
//1260 pixels in X dimension 1261?
#define XSIZE 1080
//2720 pixels in Y dimension
#define YSIZE 2504
#define MASK64 0xffffffffffffffff
namespace OHOS {
namespace Rosen {

const uint64_t SEGMENT_SHIFT = 6;
inline uint64_t SEGID(uint64_t x)
{
    return (x >> SEGMENT_SHIFT);
}

struct SweepLine {
    uint64_t segCoverMasks[64];  // cover 64*64=4096 pixels
    uint64_t fullSegsMask;       // i-th bit set if i-th segment is fully covered
    uint16_t y;
    uint64_t usedSegsMask;       // for profiling: i-th bit set if i-th segment aligned with any rect
};

struct SweepSegs {
    uint16_t leftSeg;
    uint16_t rightSeg;
    uint64_t leftMask;
    uint64_t rightMask;
    uint64_t midMask;
};
class NodeOCInfo {
public:
    float PBoundsPositionX, PBoundsPositionY, PBoundsWidth, PBoundsHeight, PScaleX, PScaleY;
    float PTranslateX, PClipRRectLeft, PTranslateY, PClipRRectTop;
    bool PClipToBounds;

    float fx, fy, fw, fh, scaleX, scaleY;
    float clipx = 0, clipy = 0, clipw = XSIZE, cliph = YSIZE;
    int16_t x, y, w, h;

    uint64_t id;
    uint64_t parentId;
    int16_t myZ;
    int16_t visible;   //添加visible成员变量
    bool cached = false;   //是否已经被缓存
    bool offScreen = false;
    bool opaque = false;
    bool inVec0 = false;   // 是否是nodeVec0的一个元素

    void FloatToUint()
    {
        float x1 = fx, x2 = fx + fw, y1 = fy, y2 = fy + fh;
        // 先确定x1，y1的位置
        x1 = x1 > clipx ? x1 : clipx;
        y1 = y1 > clipy ? y1 : clipy;
        // 根据clip确定x2，y2的位置
        x2 = clipx + clipw < x2 ? clipx + clipw : x2;
        y2 = clipy + cliph < y2 ? clipy + cliph : y2;
        // 根据裁剪后的值得到w和h
        float w_ = x2 - x1 < 0 ? 0 : x2-x1;
        float h_ = y2 - y1 < 0 ? 0 : y2-y1;
        // 整形赋值
        x = x1;
        y = y1;
        w = w_;
        h = h_;
        if (PClipToBounds) {
            clipx = x1;
            clipy = y1;
            clipw = w_;
            cliph = h_;
        }
    }
};

class NodeOCId {
public:
    uint64_t id;
};

class RSB_EXPORT RSNodeOccluder : public std::enable_shared_from_this<RSNodeOccluder> {
public:
    static RSNodeOccluder* Instance();

    std::vector<NodeOCInfo> nodeVec0;  // 用于清空或者更新节点的信息 主线程
    std::vector<NodeOCInfo> nodeVec1;  // 用于清空或者更新节点的信息 render线程
    std::unordered_map<uint64_t, NodeOCInfo> nodeVecMap1;  // 用于存放ondraw节点
    std::unordered_map<uint64_t, NodeOCInfo> nodeVecMap0;  // 用于存放prepare节点
    std::unordered_map<uint64_t, uint64_t> nodeMap1;  // 用于存放下树节点
    std::unordered_map<uint64_t, NodeOCInfo> nodeMap2;  // 用于存放需要被剔除的节点及其info
    static bool isHDOpened;
    static bool isFocusOnInstanceRoot;
    static void HiddenDetectBase(std::vector<NodeOCInfo>& uiNodes,
        std::unordered_map<uint64_t, NodeOCInfo>& hiddenNodes);
    static void HiddenDetectSweep(std::vector<NodeOCInfo>& uiNodes,
        std::unordered_map<uint64_t, NodeOCInfo>& hiddenNodes);

private:
    RSNodeOccluder() = default;
    ~RSNodeOccluder() = default;
    RSNodeOccluder(const RSNodeOccluder&) = delete;
    RSNodeOccluder(const RSNodeOccluder&&) = delete;
    RSNodeOccluder& operator=(const RSNodeOccluder&) = delete;
    RSNodeOccluder& operator=(const RSNodeOccluder&&) = delete;
};
} // namespace Rosen
} // namespace OHOS
#endif // ROSEN_RENDER_SERVICE_BASE_PIPELINE_RS_NODE_OCCLUDER_H