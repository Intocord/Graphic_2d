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

#ifndef PAINTER_INCLUDE_DATA_STREAM_DATAREF_H
#define PAINTER_INCLUDE_DATA_STREAM_DATAREF_H

#include <functional>
#include <memory>
#include <string>

// This class is not thread-safe, users should guarantee thread safety theirselves.
class DataRef {
public:
    size_t Size() const
    {
        return mSize;
    }

    bool IsEmpty()
    {
        // mSize != 0 && mData == nullptr should not happen
        return mSize == 0;
    }

    const void* Data() const
    {
        return mData;
    }

    const std::byte* Bytes() const
    {
        return reinterpret_cast<const std::byte*>(mData);
    }

    // CAUTION: Thread safety is NOT guaranteed.
    void* WritableData()
    {
        return const_cast<void*>(mData);
    }

    virtual ~DataRef() noexcept;

protected:
    enum class Ownership {
        // Control the lifetime of data, responsible to free the memory.
        OWN = 0,

        // Borrowed from external, does not take the ownership.
        BORROW = 1,
    };

    // Constructor to create a DataRef Object
    // An Optional callback function that is called when the DataRef object no longer needs the data
    // typicslly used for data release.
    DataRef(const void* data, size_t size, Ownership ownership, std::function<void()> callback = nullptr);
    explicit DataRef(size_t size, Ownership ownership, bool initWithZero = false);

private:
    size_t mSize { 0 };
    const void* mData { nullptr };

    Ownership mOwnership { Ownership::OWN };
    std::function<void()> mCallback = nullptr;
};
#endif // PAINTER_INCLUDE_DATA_STREAM_DATAREF_H