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

#ifndef PAINTER_INCLUDE_DFX_PAINTERLOG_H
#define PAINTER_INCLUDE_DFX_PAINTERLOG_H

#include <regex>
#include <string>
#ifdef OHOS_PLATFORM
#include "hilog/log.h"
#endif

// OH
// #ifdef OHOS_PLATFORM
#define V_DFUNC OHOS::HiviewDFX::HiLog::Debug
#define V_IFUNC OHOS::HiviewDFX::HiLog::Info
#define V_WFUNC OHOS::HiviewDFX::HiLog::Warn
#define V_EFUNC OHOS::HiviewDFX::HiLog::Error

static constexpr OHOS::HiviewDFX::HiLogLabel LOG_LABEL = { LOG_CORE, 0xD001400, "PAINTER_OH" };
#define V_CPRINTF(func, fmt, ...) func(PAINTER::LOG_LABEL, "<%{public}d>" fmt, __LINE__, ##__VA_ARGS__)

#define ALOGI(fmt, ...) V_CPRINTF(V_IFUNC, fmt, ##__VA_ARGS__)
#define ALOGW(fmt, ...) V_CPRINTF(V_WFUNC, fmt, ##__VA_ARGS__)
#define ALOGE(fmt, ...) V_CPRINTF(V_EFUNC, fmt, ##__VA_ARGS__)
#define ALOGD(fmt, ...) V_CPRINTF(V_DFUNC, fmt, ##__VA_ARGS__)
#define ALOGFD(fmt, ...) ALOGD("%{public}s: " fmt, __func__, ##__VA_ARGS__)
#define LOG_TAG_FUNCTION_BEGIN() ALOGI("%s Function Call Begin", __FUNCTION__)
#define LOG_TAG_FUNCTION_END() ALOGI("%s Function Call End", __FUNCTION__)

#define PAINTER_LOGE(...) ALOGE(__VA_ARGS__)
#define PAINTER_LOGI(...) ALOGI(__VA_ARGS__)
#define PAINTER_LOGW(...) ALOGW(__VA_ARGS__)

// DFXLogEnable
#ifdef PAINTER_DFX_LOG_ENABLE
#define PAINTER_LOGD(...) ALOGFD(__VA_ARGS__)
#else
#define PAINTER_LOGD(...)
#endif

#endif // PAINTER_INCLUDE_DFX_PAINTERLOG_H
