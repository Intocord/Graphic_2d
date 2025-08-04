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

#include "composer_connection.h"


namespace OHOS {
namespace Rosen {


CompositorError ComposerConnection::AddConnection(const sptr<ComposerConnection>& connection)
{
    if (connection == nullptr) {
        return COMPOSITOR_ERROR_NULLPTR;
    }
    std::lock_guard<std::mutex> locker(mutex_);
    connMap_[connection->id_] = connection;
    return COMPOSITOR_ERROR_OK;
}

CompositorError ComposerConnection::RemoveConnection(const sptr<ComposerConnection>& connection)
{
    if (connection == nullptr) {
        return COMPOSITOR_ERROR_NULLPTR;
    }
    std::lock_guard<std::mutex> locker(mutex_);
    connMap_.erase(connection->id_);
    return COMPOSITOR_ERROR_OK;
}

CompositorError ComposerConnection::RSLayerCreate()
{
    static const std::string DEFAULT_REQUEST = "unknown";
    return RequestNextVSync(this, DEFAULT_REQUEST);
}

CompositorError ComposerConnection::RSLayerCreate(const sptr<ComposerConnection>& connection, const std::string &fromWhom)
{
    if (connection == nullptr) {
        VLOGE("connection is nullptr");
        return COMPOSITOR_ERROR_NULLPTR;
    }
    RS_TRACE_NAME_FMT("%s_RSLayerCreate", connection->info_.name_.c_str());
    return VSYNC_ERROR_OK;
}

CompositorError ComposerConnection::RSLayerDestroy()
{
    return COMPOSITOR_ERROR_OK;
}

CompositorError ComposerConnection::RSLayerUpdate()
{
    return COMPOSITOR_ERROR_OK;
}


} // namespace Rosen
} // namespace OHOS
