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

#include "pipeline/rs_exception_check.h"
#ifdef ROSEN_OHOS
#include "hisysevent.h"
#endif
#include "rs_trace.h"

namespace OHOS {
namespace Rosen {

int64_t RSTimer::GetDuration()
{
    return (GetNanoSeconds() - timestamp_) / MILLI;
}

void ExceptionCheck::UploadRenderExceptionData()
{
#ifdef ROSEN_OHOS
    HiSysEventParam pPID = { .name = "PID", .t = HISYSEVENT_UINT32, .v = { .ui32 = pid_ }, .arraySize = 0 };
    HiSysEventParam pUID = { .name = "UID", .t = HISYSEVENT_UINT32, .v = { .ui32 = uid_ }, .arraySize = 0 };
    HiSysEventParam pProcessName = {
        .name = "PROCESS_NAME", .t = HISYSEVENT_STRING,
        .v = { .s = const_cast<char*>(processName_.c_str()) }, .arraySize = 0
    };
    HiSysEventParam pExceptionCnt = {
        .name = "EXCEPTION_CNT", .t = HISYSEVENT_UINT32, .v = { .ui32 = exceptionCnt_ }, .arraySize = 0
    };
    HiSysEventParam pExceptionMoment = {
        .name = "EXCEPTION_TIME", .t = HISYSEVENT_UINT64, .v = { .ui64 = exceptionMoment_ }, .arraySize = 0
    };
    HiSysEventParam pExceptionPoint = {
        .name = "EXCEPTION_POINT", .t = HISYSEVENT_STRING,
        .v = { .s = const_cast<char*>(exceptionPoint_.c_str()) }, .arraySize = 0
    };

    HiSysEventParam paramsRenderFault[] = { pPID, pUID, pProcessName, pExceptionCnt, pExceptionMoment, pExceptionPoint};
    int ret = OH_HiSysEvent_Write("GRAPHIC", "RS_RENDER_EXCEPTION", HISYSEVENT_FAULT, paramsRenderFault,
        sizeof(paramsRenderFault) / sizeof(paramsRenderFault[0]));
    if (ret == 0) {
        RS_LOGE("Successed to upload render fault event.");
    } else {
        RS_LOGE("Failed to upload render event, ret = %{public}d", ret);
    }
#endif
}
} // namespace Rosen
} // namespace OHOS