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

#ifndef FONT_MACROS_H
#define FONT_MACROS_H

namespace txt {
#ifndef FONT_API
#ifdef _WIN32
#define FONT_EXPORT __attribute__((dllexport))
#define FONT_IMPORT __attribute__((dllimport))
#else
#define FONT_EXPORT __attribute__((visibility("default")))
#define FONT_IMPORT __attribute__((visibility("default")))
#endif
#ifdef MODULE_FONT
#define FONT_API FONT_EXPORT
#else
#define FONT_API FONT_IMPORT
#endif
#endif
} // namespace txt
#endif