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
#include "drawing_rect.h"
#include "drawing_region.h"
#include "drawing_round_rect.h"
#include "drawing_record_cmd.h"
#include "drawing_sampling_options.h"
#include "drawing_types.h"
#include "drawing_text_blob.h"
#include "image/pixelmap_native.h"

constexpr uint32_t MAX_ARRAY_MAX = 5000;
constexpr uint32_t ENUM_RANGE_ONE = 1;
constexpr uint32_t ENUM_RANGE_TWO = 2;
constexpr uint32_t ENUM_RANGE_THREE = 3;
constexpr uint32_t ENUM_RANGE_FIVE = 5;
constexpr uint32_t ENUM_RANGE_TWENTY_EIGHT = 28;
constexpr uint32_t WIDTH_FACTOR = 4;
constexpr size_t DATA_MIN_SIZE = 2;

namespace OHOS {
namespace Rosen {
namespace Drawing {
void CanvasFuzzTest001(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    OH_Drawing_Canvas* canvas = OH_Drawing_CanvasCreate();
    OH_Drawing_RecordCmdUtils* cRecordCmdUtils;
    OH_Drawing_RecordCmdUtilsCreate(cRecordCmdUtils);
}

void CanvasFuzzTest002(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    OH_Drawing_Canvas* canvas = OH_Drawing_CanvasCreate();
}

void CanvasFuzzTest003(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    OH_Drawing_Canvas* canvas = OH_Drawing_CanvasCreate();
}

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::Drawing::CanvasFuzzTest001(data, size);
    OHOS::Rosen::Drawing::CanvasFuzzTest002(data, size);
    OHOS::Rosen::Drawing::CanvasFuzzTest003(data, size);
    return 0;
}
