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

#include "ndkpathiterator_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <securec.h>

#include "get_object.h"
#include "drawing_path.h"
#include "drawing_path_iterator.h"

namespace OHOS {
namespace Rosen {
namespace {
constexpr uint32_t MIN_ARRAY_SIZE = 4;
} // namespace
namespace Drawing {
bool NativeDrawingPathIteratorTest001(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathIterator* iter = OH_Drawing_PathIteratorCreate();
    OH_Drawing_PathIterator* iter2 = OH_Drawing_PathIteratorCreateWithPath(path);
    uint32_t count = GetObject<uint32_t>() % MIN_ARRAY_SIZE + MIN_ARRAY_SIZE;
    OH_Drawing_Point2D points[count];
    OH_Drawing_PathIteratorVerb verb;
    OH_Drawing_PathIteratorNext(iter2, points, count, &verb, 0);
    OH_Drawing_PathIteratorVerb verb2;
    OH_Drawing_PathIteratorPeek(iter2, &verb2);
    bool hasNext = GetObject<bool>();
    OH_Drawing_PathIteratorHasNext(iter2, &hasNext);
    OH_Drawing_PathIteratorDestroy(iter);
    OH_Drawing_PathIteratorDestroy(iter2);
    OH_Drawing_PathDestroy(path);
    return (verb == verb2);
}
} // namespace Drawing
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::Drawing::NativeDrawingPathIteratorTest001(data, size);
    return 0;
}