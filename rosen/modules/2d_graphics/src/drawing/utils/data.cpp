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

#include "utils/data.h"

#include "impl_factory.h"
#include "static_factory.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
Data::Data() noexcept : impl_(ImplFactory::CreateDataImpl()) {}

bool Data::BuildFromMalloc(const void* data, size_t length)
{
    return impl_->BuildFromMalloc(data, length);
}

bool Data::BuildFromOHNativeBuffer(OH_NativeBuffer *nativeBuffer, size_t length)
{
    return impl_->BuildFromOHNativeBuffer(nativeBuffer, length);
}

bool Data::BuildWithCopy(const void* data, size_t length)
{
    return impl_->BuildWithCopy(data, length);
}

bool Data::BuildWithProc(const void* ptr, size_t length, DataReleaseProc proc, void* ctx)
{
    return impl_->BuildWithProc(ptr, length, proc, ctx);
}

bool Data::BuildWithoutCopy(const void* data, size_t length)
{
    return impl_->BuildWithoutCopy(data, length);
}

bool Data::BuildUninitialized(size_t length)
{
    return impl_->BuildUninitialized(length);
}

bool Data::BuildEmpty()
{
    return impl_->BuildEmpty();
}

size_t Data::GetSize() const
{
    return impl_->GetSize();
}

const void* Data::GetData() const
{
    return impl_->GetData();
}

std::shared_ptr<Data> Data::MakeFromFileName(const char path[])
{
    return StaticFactory::MakeDataFromFileName(path);
}

std::shared_ptr<Data> Data::MakeWithCopy(const void* data, size_t length)
{
    auto result = std::make_shared<Data>();
    if (result && result->BuildWithCopy(data, length)) {
        return result;
    }
    return nullptr;
}

void* Data::WritableData()
{
    return impl_->WritableData();
}

std::shared_ptr<Data> Data::Serialize() const
{
    return impl_->Serialize();
}

#ifdef ROSEN_OHOS
bool Data::Marshalling(Parcel& parcel) const
{
    if (!GetData() || GetSize() == 0) {
        parcel.WriteUint32(0);
        return true;
    }
    
    parcel.WriteUint32(static_cast<uint32_t>(GetSize()));
    return parcel.WriteBuffer(GetData(), GetSize());
}

bool Data::Unmarshalling(Parcel& parcel)
{
    uint32_t dataSize = parcel.ReadUint32();
    if (dataSize == 0) {
        return BuildEmpty();
    }
    
    const void* dataPtr = parcel.ReadBuffer(dataSize);
    if (!dataPtr) {
        return false;
    }
    
    return BuildWithCopy(dataPtr, static_cast<size_t>(dataSize));
}

std::shared_ptr<Data> Data::CreateFromParcel(Parcel& parcel)
{
    auto data = std::make_shared<Data>();
    if (data && data->Unmarshalling(parcel)) {
        return data;
    }
    return nullptr;
}
#endif

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS
