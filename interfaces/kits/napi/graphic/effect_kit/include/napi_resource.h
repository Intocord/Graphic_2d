/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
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
 
#ifndef NAPIRESOURCE_H
#define NAPIRESOURCE_H

#include <memory>
#include <mutex>
#include <vector>
#include <unordered_map>

namespace OHOS {
namespace Rosen {
class FilterNapi;
class ColorPickerNapi;
class NapiResource {
public:
    NapiResource(const NapiResource &) = delete;
    NapiResource &operator=(const NapiResource &) = delete;

    static NapiResource &GetInstance();

    void AddResource(std::shared_ptr<FilterNapi> resource);
    void AddResource(std::shared_ptr<ColorPickerNapi> resource);
    void ReleaseResource(FilterNapi *resource);
    void ReleaseResource(ColorPickerNapi *resource);

private:
    NapiResource();
    ~NapiResource();
    std::unordered_map<FilterNapi *, std::shared_ptr<FilterNapi>> resourcesFilterNapi_;
    std::unordered_map<ColorPickerNapi *, std::shared_ptr<ColorPickerNapi>> resourcesColorPickerNapi_;

    mutable std::mutex mutex_;
};
}  // namespace Rosen
}  // namespace OHOS

#endif  // NAPIRESOURCE_H
