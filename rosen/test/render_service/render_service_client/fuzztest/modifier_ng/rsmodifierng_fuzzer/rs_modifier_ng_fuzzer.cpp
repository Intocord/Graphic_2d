/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "rs_modifier_ng_fuzzer.h"
#include "modifier_ng/rs_modifier_ng.h"

#include <cstddef>
#include <cstdint>
#include <securec.h>

namespace OHOS {
namespace Rosen {
namespace {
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

bool RSModifierFuzzTest(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    std::shared_ptr<ModifierNG::RSModifier> modifier = std::make_shared<ModifierNG::RSModifier>();
    modifier->GetId();

    // RSNode node;
    // modifier->OnAttach(node);
    modifier->OnDetach();
    std::shared_ptr<RSPropertyBase> property = std::make_shared<RSPropertyBase>();
    modifier->AttachProperty(property);
    ModifierNG::RSPropertyType type = GetData<ModifierNG::RSPropertyType>();
    modifier->AttachProperty(type, property);
    modifier->DetachProperty(type);
    bool isDirty = GetData<bool>();
    std::shared_ptr<RSModifierManager> modifierManager = std::make_shared<RSModifierManager>();
    modifier->SetDirty(isDirty, modifierManager);
    modifier->GetProperty(type);
    modifier->HasProperty(type);
    modifier->IsCustom();
    modifier->ResetRSNodeExtendModifierDirty();
    modifier->CreateRenderModifier();
    // modifier->Getter();
    // modifier->GetterWithoutCheck();
    // modifier->Setter();
    // modifier->GetterOptional();
    // modifier->SetterOptional();
    modifier->GenerateModifierId();
    modifier->SetPropertyThresholdType(type, property);

    return true;
}   
} // namespace Rosen
} // namespace OHOS

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    OHOS::Rosen::RSModifierFuzzTest(data, size);
    return 0;
}

