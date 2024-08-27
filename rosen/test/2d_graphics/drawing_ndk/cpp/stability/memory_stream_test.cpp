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

#include "memory_stream_test.h"

#include <native_drawing/drawing_memory_stream.h>

#include "test_common.h"

#include "common/log_common.h"

// MemoryStreamCreate-MemoryStreamDestroy循环调用
void MemoryStreamCreateStability::OnTestStability(OH_Drawing_Canvas* canvas)
{
    unsigned char data[] = { 0x01, 0x02, 0x03, 0x04, 0x05 };
    size_t length = sizeof(data);
    bool isCopy = false;
    for (int i = 0; i < testCount_; i++) {
        OH_Drawing_MemoryStream* memoryStream = OH_Drawing_MemoryStreamCreate(data, length, isCopy);
        OH_Drawing_MemoryStreamDestroy(memoryStream);
        DRAWING_LOGI("MemoryStreamCreateStability OnTestStability %{public}d", i);
    }
}