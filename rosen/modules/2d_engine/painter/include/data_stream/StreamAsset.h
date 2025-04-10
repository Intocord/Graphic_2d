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

#ifndef PAINTER_INCLUDE_DATA_STREAM_STREAMASSET_H
#define PAINTER_INCLUDE_DATA_STREAM_STREAMASSET_H

#include "Stream.h"

class StreamAssetImpl;

class StreamAsset {
public:
    ~StreamAsset() = default;
    static std::unique_ptr<StreamAsset> MakeEmpty();
    static std::unique_ptr<StreamAsset> MakeFromFile(const std::string& path);
    static std::unique_ptr<StreamAsset> MakeFromStream(const void* data, size_t length, bool copyData);

    std::shared_ptr<StreamAssetImpl> Direct()
    {
        return mStreamAssetImpl;
    }

private:
    explicit StreamAsset(std::shared_ptr<StreamAssetImpl> streamAssetImpl) : mStreamAssetImpl(streamAssetImpl) {}
    std::shared_ptr<StreamAssetImpl> mStreamAssetImpl;
};

#endif // PAINTER_INCLUDE_DATA_STREAM_STREAMASSET_H
