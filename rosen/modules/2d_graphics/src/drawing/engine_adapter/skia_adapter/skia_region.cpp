/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "skia_region.h"

#include "include/core/SkRegion.h"
#include "include/core/SkRect.h"
#include "src/core/SkReadBuffer.h"
#include "src/core/SkWriteBuffer.h"

#include "utils/data.h"
#include "utils/performanceCaculate.h"
#include "utils/region.h"
#include "utils/log.h"
#include "skia_path.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {

SkiaRegion::SkiaRegion() noexcept : skRegion_(std::make_shared<SkRegion>()) {}

bool SkiaRegion::Equals(const Region& a, const Region& b) const
{
    auto r1 = a.GetImpl<SkiaRegion>()->GetSkRegion();
    auto r2 = b.GetImpl<SkiaRegion>()->GetSkRegion();
    if (r1 != nullptr && r2 != nullptr) {
        return (*r1 == *r2);
    }
    return false;
}

bool SkiaRegion::Contains(int32_t x, int32_t y) const
{
    return skRegion_->contains(x, y);
}

bool SkiaRegion::SetRect(const RectI& rectI)
{
    auto skIRect = SkIRect::MakeLTRB(rectI.GetLeft(), rectI.GetTop(), rectI.GetRight(), rectI.GetBottom());
    return skRegion_->setRect(skIRect);
}

bool SkiaRegion::SetRegion(const Region& region)
{
    auto skRegion = region.GetImpl<SkiaRegion>()->GetSkRegion();
    if (skRegion == nullptr) {
        LOGD("SkiaRegion::SetRegion, skRegion is nullptr");
        return false;
    }
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(false);
    return skRegion_->setRegion(*skRegion);
}

bool SkiaRegion::SetPath(const Path& path, const Region& clip)
{
    auto skPath = path.GetImpl<SkiaPath>()->GetPath();
    auto skRegion = clip.GetImpl<SkiaRegion>()->GetSkRegion();
    if (skRegion == nullptr) {
        LOGD("SkiaRegion::SetPath, skRegion is nullptr");
        return false;
    }

    return skRegion_->setPath(skPath, *skRegion);
}

RectI SkiaRegion::GetBounds() const
{
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(RectI(0, 0, 0, 0));
    auto iRect = skRegion_->getBounds();
    return RectI(iRect.fLeft, iRect.fTop, iRect.fRight, iRect.fBottom);
}

bool SkiaRegion::GetBoundaryPath(Path* path) const
{
    if (!path) {
        return skRegion_->getBoundaryPath(nullptr);
    }
    auto skiaPath = path->GetImpl<SkiaPath>();
    if (!skiaPath) {
        LOGD("SkiaRegion::GetBoundaryPath, skiaPath is nullptr");
        return skRegion_->getBoundaryPath(nullptr);
    }
    SkPath skPath = skiaPath->GetPath();
    bool res = skRegion_->getBoundaryPath(&skPath);
    skiaPath->SetPath(skPath);
    return res;
}

bool SkiaRegion::IsComplex() const
{
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(false);
    return skRegion_->isComplex();
}

bool SkiaRegion::IsIntersects(const Region& other) const
{
    auto skRegion = other.GetImpl<SkiaRegion>()->GetSkRegion();
    if (skRegion == nullptr) {
        LOGD("SkiaRegion::IsIntersects, skRegion is nullptr");
        return false;
    }

    return skRegion_->intersects(*skRegion);
}

bool SkiaRegion::IsEmpty() const
{
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(false);
    return skRegion_->isEmpty();
}

bool SkiaRegion::IsRect() const
{
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(false);
    return skRegion_->isRect();
}

bool SkiaRegion::IsRegionContained(const Region& other) const
{
    auto skRegion = other.GetImpl<SkiaRegion>()->GetSkRegion();
    if (skRegion == nullptr) {
        LOGD("SkiaRegion::IsRegionContained, skRegion is nullptr");
        return false;
    }

    return skRegion_->contains(*skRegion);
}

bool SkiaRegion::Op(const Region& region, RegionOp op)
{
    auto skRegion = region.GetImpl<SkiaRegion>()->GetSkRegion();
    if (skRegion == nullptr) {
        LOGD("SkiaRegion::Op, skRegion is nullptr");
        return false;
    }
    return skRegion_->op(*skRegion, static_cast<SkRegion::Op>(op));
}

bool SkiaRegion::Op(const RectI& rectI, const Region& region, RegionOp op)
{
    auto skIRect = SkIRect::MakeLTRB(rectI.GetLeft(), rectI.GetTop(), rectI.GetRight(), rectI.GetBottom());
    auto skRegion = region.GetImpl<SkiaRegion>()->GetSkRegion();
    if (skRegion == nullptr) {
        LOGD("SkiaRegion::Op, skRegion is nullptr");
        return false;
    }
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(false);
    return skRegion_->op(skIRect, *skRegion, static_cast<SkRegion::Op>(op));
}

bool SkiaRegion::QuickReject(const RectI& rectI) const
{
    auto skIRect = SkIRect::MakeLTRB(rectI.GetLeft(), rectI.GetTop(), rectI.GetRight(), rectI.GetBottom());
    return skRegion_->quickReject(skIRect);
}

bool SkiaRegion::QuickReject(const Region& region) const
{
    auto skRegion = region.GetImpl<SkiaRegion>()->GetSkRegion();
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(false);
    return skRegion_->quickReject(*skRegion.get());
}

bool SkiaRegion::QuickContains(const RectI& rectI) const
{
    auto skIRect = SkIRect::MakeLTRB(rectI.GetLeft(), rectI.GetTop(), rectI.GetRight(), rectI.GetBottom());
    DRAWING_PERFORMANCE_TEST_SKIA_RETURN(false);
    return skRegion_->quickContains(skIRect);
}

void SkiaRegion::Translate(int32_t x, int32_t y, Region& dst) const
{
    auto skRegion = dst.GetImpl<SkiaRegion>()->GetSkRegion();
    if (skRegion == nullptr) {
        LOGD("SkiaRegion::Translate, skRegion is nullptr");
        return;
    }
    DRAWING_PERFORMANCE_TEST_SKIA_NO_PARAM_RETURN;
    skRegion_->translate(x, y, skRegion.get());
}

void SkiaRegion::Clone(const Region& other)
{
    auto skRegion = other.GetImpl<SkiaRegion>()->GetSkRegion();
    if (skRegion == nullptr) {
        LOGD("SkiaRegion::Clone, skRegion is nullptr");
        return;
    }
    *skRegion_ = *skRegion;
}

std::shared_ptr<Data> SkiaRegion::Serialize() const
{
    SkBinaryWriteBuffer writer;
    writer.writeRegion(*skRegion_);
    size_t length = writer.bytesWritten();
    std::shared_ptr<Data> data = std::make_shared<Data>();
    data->BuildUninitialized(length);
    writer.writeToMemory(data->WritableData());
    return data;
}

bool SkiaRegion::Deserialize(std::shared_ptr<Data> data)
{
    if (data == nullptr) {
        LOGD("SkiaRegion::Deserialize, data is invalid!");
        return false;
    }
    SkReadBuffer reader(data->GetData(), data->GetSize());
    reader.readRegion(skRegion_.get());
    return true;
}

std::shared_ptr<SkRegion> SkiaRegion::GetSkRegion() const
{
    return skRegion_;
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
