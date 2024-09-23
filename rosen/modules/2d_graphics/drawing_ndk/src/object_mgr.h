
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

#ifndef DRAWING_NDK_OBJECT_MGR_H
#define DRAWING_NDK_OBJECT_MGR_H

#include <mutex>
#include <shared_mutex>
#include <unordered_map>

#include "skia_txt/run_impl.h"
#include "skia_txt/text_line_base.h"

namespace OHOS {
namespace Rosen {
typedef OHOS::Rosen::AdapterTxt::TextLineBaseImpl LineImpl;
typedef OHOS::Rosen::AdapterTxt::RunImpl RunImpl;

enum ObjectType {
    INVALID = -1,
    STRING = 0,
    TEXT_LINE = 1,
    TEXT_RUN = 2,
    DRAWING_RECT = 3,
};

struct ObjectArray {
    void* ptr = nullptr; // First address of one-dimensional array.
    size_t num = 0; // Size of the array.
    ObjectType type = ObjectType::INVALID;
};

template<typename T>
struct MemoryMgr {
    std::shared_mutex memoryMgrMutex;
    bool belongArray{ false };
    std::shared_ptr<T> obj{nullptr}; // 单独申请内存
    T* objPtr{nullptr}; // 成片申请内存，不需要释放内存空间
};

template<typename T>
struct ObjectMgr {
    void AddObject(std::shared_ptr<T> obj, bool isBelongArray = false, bool isChipMemory = false)
    {
        std::unique_lock<std::shared_mutex> lock(mutex);
        if (isChipMemory) {
            objectMap[static_cast<void *>(obj.get())].objPtr = obj.get();
        } else {
            objectMap[static_cast<void *>(obj.get())].obj = obj;
        }
        if (isBelongArray) {
            objectMap[static_cast<void *>(obj.get())].belongArray = isBelongArray;
        }
    }

    /**
     * The isBelongArray argument is false to indicate that a separate release interface
     * (like OH_Drawing_DestroyFontDescriptor) has been called and not processed.
     */
    bool RemoveObject(void* key, bool isBelongArray = false)
    {
        std::unique_lock<std::shared_mutex> lock(mutex);
        if (!objectMap.count(key)) {
            return false;
        }
        if (objectMap[key].belongArray != isBelongArray) {
            return false;
        }
        // By acquiring the lock, you can confirm that no other user is occupying the lock and erase safely.
        std::unique_lock<std::shared_mutex> writeLock(objectMap[key].memoryMgrMutex);
        writeLock.unlock();
        objectMap.erase(key);
        return true;
    }

    size_t GetObjectCount()
    {
        std::shared_lock<std::shared_mutex> lock(mutex);
        return objectMap.size();
    }

    std::unordered_map<void *, MemoryMgr<T>> objectMap;
    std::shared_mutex mutex;
};

/**
 * The macro is not enclosed in parentheses because the code snippets are inserted directly into the running place,
 * ensuring that the scope of the lock exists.
 */
#define OBJECTMGR_QUERY_OBJECT(objectMgr, obj, failHandle) \
    std::shared_lock<std::shared_mutex> sharedLock(objectMgr.mutex); \
    if (!objectMgr.objectMap.count(obj)) { \
        failHandle; \
    } \
    std::shared_lock<std::shared_mutex> readLock(objectMgr.objectMap[obj].memoryMgrMutex); \
    sharedLock.unlock();

/**
 * The macro is not enclosed in parentheses because the code snippets are inserted directly into the running place,
 * ensuring that the scope of the lock exists.
 */
#define OBJECTMGR_MODIFY_OBJECT(objectMgr, obj, failHandle) \
    std::unique_lock<std::shared_mutex> uniqueLock(objectMgr.mutex); \
    if (!objectMgr.objectMap.count(obj)) { \
        failHandle; \
    } \
    std::unique_lock<std::shared_mutex> writeLock(objectMgr.objectMap[obj].memoryMgrMutex); \
    uniqueLock.unlock();

ObjectMgr<LineImpl>& GetLineMgr();
ObjectMgr<RunImpl>& GetRunMgr();

} // namespace Rosen
} // namespace OHOS

#endif // DRAWING_NDK_OBJECT_MGR_H