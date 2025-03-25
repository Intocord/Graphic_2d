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

#include <native_engine/native_engine.h>

#include "js_drawing_init.h"
#include "js_drawing_utils.h"
// static napi_module g_drawingModule = {
//     .nm_filename = "libdrawing_napi_register.so/drawing.js",
//     .nm_register_func = OHOS::Rosen::Drawing::DrawingInit,
//     .nm_modname = "graphics.drawing",
// };
static napi_value Export(napi_env env, napi_value exports)
{
    ROSEN_LOGE("DrawingInit Export");
    OHOS::Rosen::Drawing::DrawingInit(env, exports);
    return exports;
}
static napi_module drawingModule = {
    // .nm_filename = "libdrawing_napi_register.so/drawing.js",
    // .nm_register_func = OHOS::Rosen::Drawing::DrawingInit,
    // .nm_modname = "graphics.drawing",
    // .nm_version = 1,
.nm_flags = 0,
.nm_filename = nullptr,
.nm_register_func =  Export,
.nm_modname = "graphics.drawing",
.nm_priv = ((void*)0),
.reserved = {0}
};


// extern "C" __attribute__((constructor)) void NAPI_drawing_AutoRegister()
// {
//     ROSEN_LOGE("Failed to DrawingInit1111");
//     napi_module_register(&g_drawingModule);
// }

// /*
//  * Module register function
//  */
extern "C" __attribute__((constructor)) void RegisterModule(void)
{
        ROSEN_LOGE("RegisterModule DrawingInit");
    napi_module_register(&drawingModule);
    ROSEN_LOGE("RegisterModule DrawingInit end");
}