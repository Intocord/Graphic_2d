/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#include "effect/mask_filter.h"

#include "impl_factory.h"

#include "impl_interface/mask_filter_impl.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
MaskFilter::MaskFilter(FilterType t, BlurType blurType, scalar sigma, bool respectCTM) noexcept : MaskFilter()
{
    type_ = t;
    impl_->InitWithBlur(blurType, sigma, respectCTM);
}

MaskFilter::MaskFilter(FilterType t, const uint8_t table[256]) noexcept : MaskFilter()
{
    type_ = t;
    impl_->InitWithTable(table);
}

MaskFilter::MaskFilter(FilterType t, uint8_t min, uint8_t max) noexcept : MaskFilter()
{
    type_ = t;
    impl_->InitWithClipTable(min, max);
}

MaskFilter::MaskFilter(FilterType t, scalar gamma) noexcept : MaskFilter()
{
    type_ = t;
    impl_->InitWithGammaTable(gamma);
}

MaskFilter::MaskFilter() noexcept : type_(MaskFilter::FilterType::NO_TYPE), impl_(ImplFactory::CreateMaskFilterImpl())
{}

MaskFilter::MaskFilter(FilterType t) noexcept : type_(t), impl_(ImplFactory::CreateMaskFilterImpl())
{}

MaskFilter::FilterType MaskFilter::GetType() const
{
    return type_;
}

std::shared_ptr<MaskFilter> MaskFilter::CreateBlurMaskFilter(BlurType blurType, scalar sigma, bool respectCTM)
{
    return std::make_shared<MaskFilter>(MaskFilter::FilterType::BLUR, blurType, sigma, respectCTM);
}

std::shared_ptr<MaskFilter> MaskFilter::CreateTableMaskFilter(const uint8_t table[256])
{
    return std::make_shared<MaskFilter>(MaskFilter::FilterType::TABLE, table);
}

std::shared_ptr<MaskFilter> MaskFilter::CreateClipTableMaskFilter(uint8_t min, uint8_t max)
{
    return std::make_shared<MaskFilter>(MaskFilter::FilterType::TABLE, min, max);
}

std::shared_ptr<MaskFilter> MaskFilter::CreateGammaTableMaskFilter(scalar gamma)
{
    return std::make_shared<MaskFilter>(MaskFilter::FilterType::TABLE, gamma);
}

std::shared_ptr<Data> MaskFilter::Serialize() const
{
    return impl_->Serialize();
}

bool MaskFilter::Deserialize(std::shared_ptr<Data> data)
{
    return impl_->Deserialize(data);
}

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS