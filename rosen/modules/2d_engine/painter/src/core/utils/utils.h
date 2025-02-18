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

#ifndef PAINTER_SRE_CORE_UTILS_UTILS_H
#define PAINTER_SRE_CORE_UTILS_UTILS_H

#include <type_traits>

template <typename E> constexpr typename std::underlying_type_t<E> ECast(E e)
{
    return static_cast<std::underlying_type_t<E>>(e);
}
#endif // PAINTER_SRE_CORE_UTILS_UTILS_H