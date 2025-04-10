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

#ifndef PAINTER_INCLUDE_DATA_STREAM_STREAM_H
#define PAINTER_INCLUDE_DATA_STREAM_STREAM_H

#include <string.h>
#include "data_stream/DataRef.h"

// just declaration, need to be improved.
class Stream {
public:
    Stream() = default;
    virtual ~Stream() = default;

    virtual size_t Read(void* buffer, size_t size) = 0;

    /**
     * @brief Reads uint8_t.
     * @param buffer Copy uint8_t into buffer
     * @return Is it correctly read an uint8_t
     * @version 1.0
     */
    bool ReadU8(uint8_t* buffer)
    {
        return this->Read(buffer, sizeof(*buffer)) == sizeof(int8_t);
    };

    /**
     * @brief Reads uint32_t.
     * @param buffer Copy uint32_t into buffer
     * @return Is it correctly read an uint32_t
     * @version 1.0
     */
    bool ReadU32(uint32_t* buffer)
    {
        return this->Read(buffer, sizeof(*buffer)) == sizeof(uint32_t);
    };

    virtual bool HasLength() const = 0;
    virtual bool HasPosition() const = 0;
    virtual size_t GetLength() const = 0;
    virtual size_t GetPosition() const = 0;
}; // Stream

class MemoryStream : public Stream {
public:
    MemoryStream() = default;
    explicit MemoryStream(std::shared_ptr<DataRef> data);
    ~MemoryStream() override = default;

    /**
     * @brief size number of bytes.
     * @param buffer Copy size bytes into buffer
     * @param size The number of bytes to copy
     * @return The number of bytes actually read
     * @version 1.0
     */
    size_t Read(void* buffer, size_t size) override;

    bool HasLength() const override { return true; }
    bool HasPosition() const override { return true; }
    size_t GetLength() const override { return mData->Size(); }
    size_t GetPosition() const override { return mOffset; }

private:
    std::shared_ptr<DataRef>    mData;
    size_t                      mOffset;
};

class WStream {
public:
    virtual ~WStream() = default;
    WStream() {}

    virtual bool Write(const void* buffer, size_t size) = 0;

    virtual size_t BytesWritten() const = 0;

    bool Write8(uint8_t value)
    {
        return this->Write(&value, 1);
    }
    bool Write32(uint32_t value)
    {
        return this->Write(&value, 4);
    }

    virtual void* GetStream() = 0;

private:
    WStream(const WStream&) = delete;
    WStream& operator=(const WStream&) = delete;
}; // WStream

#endif // PAINTER_INCLUDE_DATA_STREAM_STREAM_H
