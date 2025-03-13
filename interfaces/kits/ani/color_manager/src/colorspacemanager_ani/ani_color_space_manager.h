/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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

#ifndef OHOS_ANI_COLOR_SPACE_MANAGER_H
#define OHOS_ANI_COLOR_SPACE_MANAGER_H

#include "color_space.h"
#include "ani.h"

namespace OHOS {
namespace ColorManager {
// class AniColorSpace final {
//     public:
//         explicit AniColorSpace(const std::shared_ptr<ColorSpace>& colorSpace) : colorSpaceToken_(colorSpace) {};
//         ~AniColorSpace() {};
//         static void Finalizer(napi_env env, void* data, void* hint);
//         static napi_value GetColorSpaceName(napi_env env, napi_callback_info info);
//         static napi_value GetWhitePoint(napi_env env, napi_callback_info info);
//         static napi_value GetGamma(napi_env env, napi_callback_info info);
//         static napi_value GetSendableColorSpaceName(napi_env env, napi_callback_info info);
//         static napi_value GetSendableWhitePoint(napi_env env, napi_callback_info info);
//         static napi_value GetSendableGamma(napi_env env, napi_callback_info info);
//     private:
//         napi_value OnGetColorSpaceName(napi_env env, napi_callback_info info);
//         napi_value OnGetWhitePoint(napi_env env, napi_callback_info info);
//         napi_value OnGetGamma(napi_env env, napi_callback_info info);
//         napi_value OnGetSendableColorSpaceName(napi_env env, napi_callback_info info);
//         napi_value OnGetSendableWhitePoint(napi_env env, napi_callback_info info);
//         napi_value OnGetSendableGamma(napi_env env, napi_callback_info info);
//         std::shared_ptr<ColorSpace> colorSpaceToken_;
// };
class AniColorSpaceManager {
public:
    explicit AniColorSpaceManager(const std::shared_ptr<ColorSpace>& colorSpace) : colorSpaceToken_(colorSpace) {};
    ~AniColorSpaceManager() {};
    
    // static ani_int sum(ani_int a, ani_int b);
//   export native function create(colorSpaceName: ColorSpace): ColorSpaceManager;
//   export native function create(primaries: ColorSpacePrimaries, gamma: number): ColorSpaceManager;
    static ani_status AniColorSpaceManagerInit(ani_env *env);
    static ani_object CreateColorSpace([[maybe_unused]] ani_env *env, [[maybe_unused]] ani_class clazz,
        ani_int enumIndex);
    static ani_object CreateColorSpaceByGamma([[maybe_unused]] ani_env *env, [[maybe_unused]] ani_class clazz,
        ani_object primaries, ani_int gamma);
        
    // native function getColorSpaceName(): ColorSpace
    // native function getWhitePoint(): Array<number>
    // native function getGamma(): number
    static ani_enum GetColorSpaceName([[maybe_unused]] ani_env *env, [[maybe_unused]] ani_object obj);
    static ani_object GetWhitePoint([[maybe_unused]] ani_env *env, [[maybe_unused]] ani_object obj);
    static ani_int GetGamma([[maybe_unused]] ani_env *env, [[maybe_unused]] ani_object obj);
    // static void Finalizer(napi_env env, void* data, void* hint);
    // static bool ParseColorSpacePrimaries(napi_env env, napi_value jsObject, ColorSpacePrimaries& primaries);
    inline const std::shared_ptr<ColorSpace>& GetColorSpaceToken() const
    {
        return colorSpaceToken_;
    }
private:
    // napi_value OnCreateColorSpace(napi_env env, napi_callback_info info);
    std::shared_ptr<ColorSpace> colorSpaceToken_;
};
} // namespace ColorManager
} // namespace OHOS

#endif // OHOS_ANI_COLOR_SPACE_MANAGER_H
