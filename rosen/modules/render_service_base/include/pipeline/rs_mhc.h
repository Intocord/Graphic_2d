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

#ifndef RS_MHC_H
#define RS_MHC_H

typedef enum {
    PATTERN_HDR,  // 对应 PatternType::HDR
    PATTERN_BLUR  // 对应 PatternType::BLUR
}

typedef enum {
    MHC_PATTERN_TASK_HDR_AAE = 0,
    MHC_PATTERN_TASK_HDR_GPU,
    MHC_PATTERN_TASK_HDR_MAX,
    MHC_PATTERN_TASK_BLUR_GPU0 = MHC_PATTERN_TASK_HDR_MAX,
    MHC_PATTERN_TASK_BLUR_AAE,
    MHC_PATTERN_TASK_BLUR_GPU1,
    MHC_PATTERN_TASK_BLUR_MAX
} MHC_PatternTaskName;

#endif // RS_MHC_H