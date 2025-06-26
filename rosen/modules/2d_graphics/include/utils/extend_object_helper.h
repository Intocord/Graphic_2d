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

#ifndef EXTEND_OBJECT_HELPER_H
#define EXTEND_OBJECT_HELPER_H

#include <functional>
#include <map>
#include "utils/extend_object.h"

#ifdef ROSEN_OHOS
#include <parcel.h>
#endif

namespace OHOS {
namespace Rosen {
namespace Drawing {

class DRAWING_API ExtendObjectHelper {
public:
    using UnmarshallingFunc = std::function<std::shared_ptr<ExtendObject>(Parcel&)>;
    
    static ExtendObjectHelper& Instance() {
        static ExtendObjectHelper instance;
        return instance;
    }
    
    bool Register(int32_t type, int32_t subType, UnmarshallingFunc func) {
        uint64_t key = (static_cast<uint64_t>(type) << 32) | subType;
        funcMap_[key] = func;
        return true;
    }
    
    std::shared_ptr<ExtendObject> CreateExtendObject(Parcel& parcel, int32_t type, int32_t subType) {
        uint64_t key = (static_cast<uint64_t>(type) << 32) | subType;
        auto it = funcMap_.find(key);
        if (it != funcMap_.end()) {
            return it->second(parcel);
        }
        return nullptr;
    }

private:
    std::map<uint64_t, UnmarshallingFunc> funcMap_;
};

// 注册宏：创建对象并调用Unmarshalling
#define EXTEND_OBJECT_UNMARSHALLING_REGISTER(className, type, subType) \
    static bool isRegistered##className = OHOS::Rosen::Drawing::ExtendObjectHelper::Instance().Register( \
        type, subType, [](Parcel& parcel) -> std::shared_ptr<ExtendObject> { \
            auto obj = std::make_shared<className>(); \
            return obj->Unmarshalling(parcel) ? obj : nullptr; \
        })

} // namespace Drawing
} // namespace Rosen
} // namespace OHOS

#endif // EXTEND_OBJECT_HELPER_H