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

#include "rstypefacecache_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <securec.h>

#include "render/rs_blur_filter.h"
#include "render/rs_typeface_cache.h"


namespace OHOS {
namespace Rosen {
namespace {
constexpr size_t MAX_SIZE = 5000;
const uint8_t* g_data = nullptr;
size_t g_size = 0;
size_t g_pos;
} // namespace

/*
 * describe: get data from outside untrusted data(g_data) which size is according to sizeof(T)
 * tips: only support basic type
 */
template<class T>
T GetData()
{
    T object {};
    size_t objectSize = sizeof(object);
    if (g_data == nullptr || objectSize > g_size - g_pos) {
        return object;
    }
    errno_t ret = memcpy_s(&object, objectSize, g_data + g_pos, objectSize);
    if (ret != EOK) {
        return {};
    }
    g_pos += objectSize;
    return object;
}

/*
 * get a string from g_data
 */
std::string GetStringFromData(int strlen)
{
    if (strlen <= 0) {
        return "fuzz";
    }
    char cstr[strlen];
    cstr[strlen - 1] = '\0';
    for (int i = 0; i < strlen - 1; i++) {
        char tmp = GetData<char>();
        if (tmp == '\0') {
            tmp = '1';
        }
        cstr[i] = tmp;
    }
    std::string str(cstr);
    return str;
}

bool RSTypefaceCacheFuzzTest(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    RSTypefaceCache rsTypefaceCache;
    int globalUniqueId = GetData<uint64_t>();
    int typefaceId = GetData<uint32_t>();
    pid_t pid = GetData<pid_t>();
    Rosen::RSTypefaceCache::GetTypefacePid(globalUniqueId);
    Rosen::RSTypefaceCache::Instance();
    Rosen::RSTypefaceCache::GetTypefaceId(globalUniqueId);
    Rosen::RSTypefaceCache::GenGlobalUniqueId(typefaceId);
    size_t length = GetData<size_t>() % MAX_SIZE + 1;
    char* path = new char[length];
    for (size_t i = 0; i < length; i++) {
        path[i] = GetData<char>();
    }
    path[length - 1] = '\0';
    std::shared_ptr<Drawing::Typeface> typeface = Drawing::Typeface::MakeFromFile(path, length);
    rsTypefaceCache.CacheDrawingTypeface(globalUniqueId, typeface);
    rsTypefaceCache.GetDrawingTypefaceCache(globalUniqueId);
    rsTypefaceCache.RemoveDrawingTypefaceByGlobalUniqueId(globalUniqueId);
    rsTypefaceCache.RemoveDrawingTypefacesByPid(pid);
    rsTypefaceCache.AddDelayDestroyQueue(globalUniqueId);
    rsTypefaceCache.HandleDelayDestroyQueue();
    rsTypefaceCache.Dump();

    if (path != nullptr) {
        delete [] path;
        path = nullptr;
    }
    return true;
}

} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::RSTypefaceCacheFuzzTest(data, size);
    return 0;
}
