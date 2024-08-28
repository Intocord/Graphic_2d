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

#include "record_fuzzer.h"

#include <cstddef>
#include <cstdint>

#include "get_object.h"

#include "drawing_bitmap.h"
#include "drawing_brush.h"
#include "drawing_canvas.h"
#include "drawing_font.h"
#include "drawing_image.h"
#include "drawing_matrix.h"
#include "drawing_path.h"
#include "drawing_pen.h"
#include "drawing_pixel_map.h"
#include "drawing_point.h"
#include "drawing_record_cmd.h"
#include "drawing_rect.h"
#include "drawing_region.h"
#include "drawing_round_rect.h"
#include "drawing_record_cmd.h"
#include "drawing_sampling_options.h"
#include "drawing_types.h"
#include "drawing_text_blob.h"
#include "image/pixelmap_native.h"

constexpr size_t DATA_MIN_SIZE = 2;
namespace OHOS {
namespace Rosen {
namespace Drawing {
void RecordFuzzTest001(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    OH_Drawing_RecordCmdUtils* recordCmdUtils = OH_Drawing_RecordCmdUtilsCreate();
    OH_Drawing_ErrorCode code = OH_Drawing_RecordCmdUtilsDestroy(recordCmdUtils);
    code = OH_Drawing_RecordCmdUtilsDestroy(nullptr);
}

void RecordFuzzTest002(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    int32_t width = 10; // canvas width is 10
    int32_t height = 20; // canvas height is 20
    OH_Drawing_RecordCmdUtils* recordCmdUtils = OH_Drawing_RecordCmdUtilsCreate();
    OH_Drawing_Canvas* canvas = nullptr;
    OH_Drawing_ErrorCode code = OH_Drawing_RecordCmdUtilsBeginRecording(recordCmdUtils, width, height, &canvas);
    code = OH_Drawing_RecordCmdUtilsBeginRecording(nullptr, width, height, &canvas);
    code = OH_Drawing_RecordCmdUtilsBeginRecording(recordCmdUtils, width, height, nullptr);
    code = OH_Drawing_RecordCmdUtilsBeginRecording(nullptr, width, height, nullptr);
    code = OH_Drawing_RecordCmdUtilsDestroy(recordCmdUtils);
}

void RecordFuzzTest003(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    int32_t width = -1; // canvas width is -1
    int32_t height = 20; // canvas height is 20
    OH_Drawing_RecordCmdUtils* recordCmdUtils = OH_Drawing_RecordCmdUtilsCreate();
    OH_Drawing_Canvas* canvas = nullptr;
    OH_Drawing_ErrorCode code = OH_Drawing_RecordCmdUtilsBeginRecording(recordCmdUtils, width, height, &canvas);
    width = 10; // canvas width is 10
    height = -1; // canvas height is -1
    code = OH_Drawing_RecordCmdUtilsBeginRecording(recordCmdUtils, width, height, &canvas);
    width = -1; // canvas width is -1
    height = -2; // canvas height is -2
    canvas = nullptr;
    code = OH_Drawing_RecordCmdUtilsBeginRecording(recordCmdUtils, width, height, &canvas);
    code = OH_Drawing_RecordCmdUtilsDestroy(recordCmdUtils);
}

void RecordFuzzTest004(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    int32_t width = 0; // canvas width is 0
    int32_t height = 20; // canvas height is 20
    OH_Drawing_RecordCmdUtils* recordCmdUtils = OH_Drawing_RecordCmdUtilsCreate();
    OH_Drawing_Canvas* canvas = nullptr;
    OH_Drawing_ErrorCode code = OH_Drawing_RecordCmdUtilsBeginRecording(recordCmdUtils, width, height, &canvas);

    width = 10; // canvas width is 10
    height = 0; // canvas width is 0
    code = OH_Drawing_RecordCmdUtilsBeginRecording(recordCmdUtils, width, height, &canvas);

    width = -1; // canvas width is -1
    height = 0; // canvas width is 0
    code = OH_Drawing_RecordCmdUtilsBeginRecording(recordCmdUtils, width, height, &canvas);

    width = 0; // canvas width is 0
    height = -1; // canvas width is -1
    code = OH_Drawing_RecordCmdUtilsBeginRecording(recordCmdUtils, width, height, &canvas);

    width = 0; // canvas width is 0
    height = 0; // canvas width is -1
    code = OH_Drawing_RecordCmdUtilsBeginRecording(recordCmdUtils, width, height, &canvas);
    code = OH_Drawing_RecordCmdUtilsDestroy(recordCmdUtils);
}

void RecordFuzzTest005(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    int32_t width = 10;
    int32_t height = 20;
    OH_Drawing_RecordCmd* recordCmd = nullptr;
    OH_Drawing_Canvas* canvas = nullptr;
    OH_Drawing_RecordCmdUtils* recordCmdUtils = OH_Drawing_RecordCmdUtilsCreate();
    OH_Drawing_ErrorCode code = OH_Drawing_RecordCmdUtilsFinishRecording(recordCmdUtils, &recordCmd);
    code = OH_Drawing_RecordCmdUtilsBeginRecording(recordCmdUtils, width, height, &canvas);
    code = OH_Drawing_RecordCmdUtilsFinishRecording(recordCmdUtils, &recordCmd);
    code = OH_Drawing_RecordCmdDestroy(recordCmd);
    code = OH_Drawing_RecordCmdUtilsFinishRecording(recordCmdUtils, nullptr);
    code = OH_Drawing_RecordCmdUtilsFinishRecording(nullptr, &recordCmd);
    code = OH_Drawing_RecordCmdUtilsDestroy(recordCmdUtils);
}

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::Drawing::RecordFuzzTest001(data, size);
    OHOS::Rosen::Drawing::RecordFuzzTest002(data, size);
    OHOS::Rosen::Drawing::RecordFuzzTest003(data, size);
    OHOS::Rosen::Drawing::RecordFuzzTest004(data, size);
    OHOS::Rosen::Drawing::RecordFuzzTest005(data, size);
    return 0;
}
