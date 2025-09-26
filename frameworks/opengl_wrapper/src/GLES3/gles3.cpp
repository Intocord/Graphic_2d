/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include <dlfcn.h>
#include <string>

#include "hook.h"
#include "thread_private_data_ctl.h"
#include "wrapper_log.h"

#undef CALL_HOOK_API
#undef CALL_HOOK_API_RET
#undef HOOK_API_ENTRY
#if defined(__aarch64__)
/* following steps are done by CALL_GL_API_INTERNAL_CALL
1. load struct pthread address to x16
2. load x16 + %[tls] from memory to x16
3. if x16 equal to 0 then branch/jump to 1:
4. load x16 + %[api] from memory to x16
5. branch/jump to x16
*/
#define CALL_GL_API_INTERNAL_CALL(_api, ...)                        \
        asm volatile(                                               \
            "mrs x16, tpidr_el0\n"                                  \
            "ldr x16, [x16, %[tls]]\n"                              \
            "cbz x16, 1f\n"                                         \
            "ldr x16, [x16, %[api]]\n"                              \
            "br  x16\n"                                             \
            "1:\n"                                                  \
            :                                                       \
            : [tls] "i" ((PTHREAD_SLOT_OPENGL_API) * sizeof(void*)),      \
              [api] "i" (__builtin_offsetof(OHOS::GlHookTable, table3._api))   \
            : "x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7", "x16" \
        )

#define CALL_GL_API_INTERNAL_SET_RETURN_VALUE \
    asm volatile(                             \
        "mov w0, wzr \n"                      \
        :                                     \
        :                                     \
        : "w0"                                \
    )

#define CALL_GL_API_INTERNAL_DO_RETURN \
    asm volatile(                      \
        "ret \n"                       \
        :                              \
        :                              \
        :                              \
    )

#define CALL_HOOK_API(api, ...)                 \
    CALL_GL_API_INTERNAL_CALL(api, __VA_ARGS__); \
    CALL_GL_API_INTERNAL_DO_RETURN;             \
}

#define CALL_HOOK_API_RET(api, ...)             \
    CALL_GL_API_INTERNAL_CALL(api, __VA_ARGS__); \
    CALL_GL_API_INTERNAL_SET_RETURN_VALUE;      \
    CALL_GL_API_INTERNAL_DO_RETURN;             \
    return 0;                                   \
} // real return have already been handled by asm codes, "return 0" is only used to suppress warning from compiler
#else // __aarch64__
using GetGlHookTableFunc = OHOS::GlHookTable* (*)();
using GetGlHookTableKeyFunc = pthread_key_t(*)();
template<typename Func = void*>
Func GetEglApi(const char* procname)
{
    constexpr const char *libWrapperName = "libEGL.so";
    void* dlEglHandle = dlopen(libWrapperName, RTLD_NOW | RTLD_GLOBAL);
    if (!dlEglHandle) {
        WLOGE("Failed to load EGL library (%s) using dlopen", libWrapperName);
        return nullptr;
    }
    void* func = dlsym(dlEglHandle, procname);
    if (func) {
        return reinterpret_cast<Func>(func);
    };
    dlclose(dlEglHandle);
    return nullptr;
}
static GetGlHookTableFunc g_pfnGetGlHookTable = GetEglApi<GetGlHookTableFunc>("GetHookTable");
static GetGlHookTableKeyFunc g_pfnGetGlHookTableKey = GetEglApi<GetGlHookTableKeyFunc>("GetHookTableKey");

static pthread_key_t g_glHookTableKey = -1;

__attribute__((__always_inline__))__inline__ static OHOS::GlHookTable *GetHookTable()
{
    if (__builtin_expect(g_glHookTableKey != static_cast<pthread_key_t>(-1), 1)) {
        OHOS::GlHookTable *table = static_cast<OHOS::GlHookTable *>(pthread_getspecific(g_glHookTableKey));
        if (__builtin_expect(table != nullptr, 1)) {
            return table;
        }
    }

    OHOS::GlHookTable *table = g_pfnGetGlHookTable();
    g_glHookTableKey = g_pfnGetGlHookTableKey();
    return table;
}

#define CALL_HOOK_API(api, ...)                                                         \
    do {                                                                                \
        OHOS::GlHookTable *table = GetHookTable();                               \
        if (table && table->table3.api) {                                               \
            table->table3.api(__VA_ARGS__);                                             \
        } else {                                                                        \
            WLOGE("%{public}s is invalid.", #api);                                      \
        }                                                                               \
    } while (0);                                                                        \
}

#define CALL_HOOK_API_RET(api, ...) do {                                                \
        OHOS::GlHookTable *table = GetHookTable();                               \
        if (table && table->table3.api) {                                               \
            return table->table3.api(__VA_ARGS__);                                      \
        } else {                                                                        \
            WLOGE("%{public}s is invalid.", #api);                                      \
            return 0;                                                                   \
        }                                                                               \
    } while (0);                                                                        \
}
#endif
#define HOOK_API_ENTRY(r, api, ...) r api(__VA_ARGS__) {                                \

extern "C" {
#pragma GCC diagnostic ignored "-Wunused-parameter"
#include "gl3_hook_entries.in"
#pragma GCC diagnostic warning "-Wunused-parameter"
}
