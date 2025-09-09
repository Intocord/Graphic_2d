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

#include "vk_debug_trace_layer.h"

#include <cstring>
#include <memory>
#include <string>
#include <unordered_map>
#include <scoped_bytrace.h>

// 层数据结构
struct LayerData {
    VkInstance instance = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    PFN_vkGetInstanceProcAddr nextGetInstanceProcAddr = nullptr;
    PFN_vkGetDeviceProcAddr nextGetDeviceProcAddr = nullptr;
    PFN_vkSetDeviceLoaderData fpSetDeviceLoaderData = nullptr;
};

// 类型别名
typedef uintptr_t DispatchKey;

// 全局数据
static std::unordered_map<DispatchKey, LayerData*> g_layerDataMap;

// 层属性定义
static const VkLayerProperties g_layerProperties = { DEBUG_LAYER_NAME, VK_LAYER_API_VERSION, 1, "Vulkan Debug Layer" };

// 工具函数
template<typename T>
DispatchKey GetDispatchKey(const T object)
{
    return reinterpret_cast<DispatchKey>(*reinterpret_cast<void* const*>(object));
}

VkLayerInstanceCreateInfo* GetInstanceChainInfo(const VkInstanceCreateInfo* pCreateInfo, VkLayerFunction func)
{
    auto chainInfo = static_cast<const VkLayerInstanceCreateInfo*>(pCreateInfo->pNext);
    while (chainInfo) {
        if (chainInfo->sType == VK_STRUCTURE_TYPE_LOADER_INSTANCE_CREATE_INFO && chainInfo->function == func) {
            return const_cast<VkLayerInstanceCreateInfo*>(chainInfo);
        }
        chainInfo = static_cast<const VkLayerInstanceCreateInfo*>(chainInfo->pNext);
    }
    return nullptr;
}

VkLayerDeviceCreateInfo* GetDeviceChainInfo(const VkDeviceCreateInfo* pCreateInfo, VkLayerFunction func)
{
    auto chainInfo = static_cast<const VkLayerDeviceCreateInfo*>(pCreateInfo->pNext);
    while (chainInfo) {
        if (chainInfo->sType == VK_STRUCTURE_TYPE_LOADER_DEVICE_CREATE_INFO && chainInfo->function == func) {
            return const_cast<VkLayerDeviceCreateInfo*>(chainInfo);
        }
        chainInfo = static_cast<const VkLayerDeviceCreateInfo*>(chainInfo->pNext);
    }
    return nullptr;
}

// 层管理函数
LayerData* GetLayerData(DispatchKey key)
{
    auto it = g_layerDataMap.find(key);
    if (it != g_layerDataMap.end()) {
        return it->second;
    }

    LayerData* layerData = new LayerData();
    g_layerDataMap[key] = layerData;
    return layerData;
}

void FreeLayerData(DispatchKey key)
{
    auto it = g_layerDataMap.find(key);
    if (it != g_layerDataMap.end()) {
        delete it->second;
        g_layerDataMap.erase(it);
    }
}

// Vulkan 函数实现
VKAPI_ATTR VkResult VKAPI_CALL CreateInstance(
    const VkInstanceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkInstance* pInstance)
{
    ScopedBytrace trace(__func__);
    VkLayerInstanceCreateInfo* chainInfo = GetInstanceChainInfo(pCreateInfo, VK_LAYER_LINK_INFO);
    if (!chainInfo || !chainInfo->u.pLayerInfo) {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    PFN_vkGetInstanceProcAddr getInstanceProc = chainInfo->u.pLayerInfo->pfnNextGetInstanceProcAddr;
    PFN_vkCreateInstance createInstanceFunc =
        reinterpret_cast<PFN_vkCreateInstance>(getInstanceProc(nullptr, "vkCreateInstance"));

    if (!createInstanceFunc) {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    // 移动到链中的下一个层
    chainInfo->u.pLayerInfo = chainInfo->u.pLayerInfo->pNext;

    VkResult result = createInstanceFunc(pCreateInfo, pAllocator, pInstance);
    if (result != VK_SUCCESS) {
        return result;
    }

    LayerData* instanceData = GetLayerData(GetDispatchKey(*pInstance));
    instanceData->instance = *pInstance;
    instanceData->nextGetInstanceProcAddr = getInstanceProc;

    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL DestroyInstance(VkInstance instance, const VkAllocationCallbacks* pAllocator)
{
    ScopedBytrace trace(__func__);
    if (instance == VK_NULL_HANDLE)
        return;

    DispatchKey instanceKey = GetDispatchKey(instance);
    LayerData* layerData = GetLayerData(instanceKey);

    // 调用下一层的DestroyInstance
    PFN_vkDestroyInstance destroyInstanceFunc =
        reinterpret_cast<PFN_vkDestroyInstance>(layerData->nextGetInstanceProcAddr(instance, "vkDestroyInstance"));

    if (destroyInstanceFunc) {
        destroyInstanceFunc(instance, pAllocator);
    }

    FreeLayerData(instanceKey);
}

VKAPI_ATTR VkResult VKAPI_CALL CreateDevice(VkPhysicalDevice physicalDevice, const VkDeviceCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator, VkDevice* pDevice)
{
    ScopedBytrace trace(__func__);
    DispatchKey physicalDeviceKey = GetDispatchKey(physicalDevice);
    LayerData* physicalDeviceData = GetLayerData(physicalDeviceKey);

    VkLayerDeviceCreateInfo* chainInfo = GetDeviceChainInfo(pCreateInfo, VK_LAYER_LINK_INFO);
    if (!chainInfo || !chainInfo->u.pLayerInfo) {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    PFN_vkGetInstanceProcAddr getInstanceProc = chainInfo->u.pLayerInfo->pfnNextGetInstanceProcAddr;
    PFN_vkCreateDevice createDeviceFunc =
        reinterpret_cast<PFN_vkCreateDevice>(getInstanceProc(physicalDeviceData->instance, "vkCreateDevice"));

    if (!createDeviceFunc) {
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    // 移动到链中的下一个层
    chainInfo->u.pLayerInfo = chainInfo->u.pLayerInfo->pNext;

    VkResult result = createDeviceFunc(physicalDevice, pCreateInfo, pAllocator, pDevice);
    if (result != VK_SUCCESS) {
        return result;
    }

    LayerData* deviceData = GetLayerData(GetDispatchKey(*pDevice));
    deviceData->device = *pDevice;
    deviceData->instance = physicalDeviceData->instance;
    deviceData->nextGetDeviceProcAddr = chainInfo->u.pLayerInfo->pfnNextGetDeviceProcAddr;

    // 设置设备加载器数据回调（如果存在）
    VkLayerDeviceCreateInfo* callbackInfo = GetDeviceChainInfo(pCreateInfo, VK_LOADER_DATA_CALLBACK);
    if (callbackInfo) {
        deviceData->fpSetDeviceLoaderData = callbackInfo->u.pfnSetDeviceLoaderData;
    }

    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL DestroyDevice(VkDevice device, const VkAllocationCallbacks* pAllocator)
{
    ScopedBytrace trace(__func__);
    if (device == VK_NULL_HANDLE)
        return;

    DispatchKey deviceKey = GetDispatchKey(device);
    LayerData* deviceData = GetLayerData(deviceKey);

    // 调用下一层的DestroyDevice
    PFN_vkDestroyDevice destroyDeviceFunc =
        reinterpret_cast<PFN_vkDestroyDevice>(deviceData->nextGetDeviceProcAddr(device, "vkDestroyDevice"));

    if (destroyDeviceFunc) {
        destroyDeviceFunc(device, pAllocator);
    }

    FreeLayerData(deviceKey);
}

// 层枚举函数实现
VKAPI_ATTR VkResult VKAPI_CALL EnumerateInstanceExtensionProperties(
    const char* pLayerName, uint32_t* pCount, VkExtensionProperties* pProperties)
{
    // 如果查询的是特定层，检查是否是我们这个层
    if (pLayerName != nullptr) {
        if (std::strcmp(pLayerName, DEBUG_LAYER_NAME) != 0) {
            return VK_ERROR_LAYER_NOT_PRESENT;
        }

        // 返回层的扩展数量
        if (pProperties == nullptr) {
            *pCount = 0; // 这个层没有扩展
            return VK_SUCCESS;
        } else {
            // 调用者提供了缓冲区，但我们需要0个扩展
            if (*pCount > 0) {
                *pCount = 0;
            }
            return VK_SUCCESS;
        }
    }

    // 如果pLayerName为null，应该返回所有可用的扩展
    // 但作为层实现，我们应该返回VK_ERROR_LAYER_NOT_PRESENT
    return VK_ERROR_LAYER_NOT_PRESENT;
}

VKAPI_ATTR VkResult VKAPI_CALL EnumerateInstanceLayerProperties(uint32_t* pCount, VkLayerProperties* pProperties)
{
    if (pCount == nullptr) {
        return VK_ERROR_VALIDATION_FAILED_EXT;
    }

    if (pProperties == nullptr) {
        // 只返回层数量
        *pCount = 1;
        return VK_SUCCESS;
    } else {
        // 返回层属性
        if (*pCount >= 1) {
            *pProperties = g_layerProperties;
            *pCount = 1;
            return VK_SUCCESS;
        } else {
            // 缓冲区太小
            *pCount = 1;
            return VK_INCOMPLETE;
        }
    }
}

VKAPI_ATTR VkResult VKAPI_CALL EnumerateDeviceExtensionProperties(
    VkPhysicalDevice physicalDevice, const char* pLayerName, uint32_t* pCount, VkExtensionProperties* pProperties)
{
    // 如果查询的是特定层，检查是否是我们这个层
    if (pLayerName != nullptr) {
        if (std::strcmp(pLayerName, DEBUG_LAYER_NAME) != 0) {
            return VK_ERROR_LAYER_NOT_PRESENT;
        }

        // 返回层的扩展数量
        if (pProperties == nullptr) {
            *pCount = 0; // 这个层没有设备扩展
            return VK_SUCCESS;
        } else {
            // 调用者提供了缓冲区，但我们需要0个扩展
            if (*pCount > 0) {
                *pCount = 0;
            }
            return VK_SUCCESS;
        }
    }

    // 如果pLayerName为null，应该返回所有可用的设备扩展
    // 但作为层实现，我们应该返回VK_ERROR_LAYER_NOT_PRESENT
    return VK_ERROR_LAYER_NOT_PRESENT;
}

// 过程地址函数实现
VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL GetDeviceProcAddr(VkDevice device, const char* funcName)
{
    if (!funcName)
        return nullptr;

    // 首先检查是否是层需要拦截的函数
    if (std::strcmp(funcName, "vkGetDeviceProcAddr") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(GetDeviceProcAddr);
    }
    if (std::strcmp(funcName, "vkDestroyDevice") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(DestroyDevice);
    }

    // 如果不是层函数，传递给下一层
    if (device != VK_NULL_HANDLE) {
        LayerData* deviceData = GetLayerData(GetDispatchKey(device));
        if (deviceData->nextGetDeviceProcAddr) {
            return deviceData->nextGetDeviceProcAddr(device, funcName);
        }
    }

    return nullptr;
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL GetInstanceProcAddr(VkInstance instance, const char* funcName)
{
    if (!funcName)
        return nullptr;

    // 首先检查是否是层需要拦截的函数
    if (std::strcmp(funcName, "vkGetInstanceProcAddr") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(GetInstanceProcAddr);
    }
    if (std::strcmp(funcName, "vkCreateInstance") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(CreateInstance);
    }
    if (std::strcmp(funcName, "vkDestroyInstance") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(DestroyInstance);
    }
    if (std::strcmp(funcName, "vkCreateDevice") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(CreateDevice);
    }
    if (std::strcmp(funcName, "vkEnumerateInstanceExtensionProperties") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(EnumerateInstanceExtensionProperties);
    }
    if (std::strcmp(funcName, "vkEnumerateInstanceLayerProperties") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(EnumerateInstanceLayerProperties);
    }
    if (std::strcmp(funcName, "vkEnumerateDeviceExtensionProperties") == 0) {
        return reinterpret_cast<PFN_vkVoidFunction>(EnumerateDeviceExtensionProperties);
    }

    // 如果不是层函数，传递给下一层
    if (instance != VK_NULL_HANDLE) {
        LayerData* instanceData = GetLayerData(GetDispatchKey(instance));
        if (instanceData->nextGetInstanceProcAddr) {
            return instanceData->nextGetInstanceProcAddr(instance, funcName);
        }
    }

    return nullptr;
}

// 导出函数
#if defined(__GNUC__) && __GNUC__ >= 4
#define DEBUG_LAYER_EXPORT __attribute__((visibility("default")))
#elif defined(_WIN32)
#define DEBUG_LAYER_EXPORT __declspec(dllexport)
#else
#define DEBUG_LAYER_EXPORT
#endif

extern "C" {
DEBUG_LAYER_EXPORT VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetDeviceProcAddr(VkDevice device, const char* funcName)
{
    return GetDeviceProcAddr(device, funcName);
}

DEBUG_LAYER_EXPORT VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetInstanceProcAddr(
    VkInstance instance, const char* funcName)
{
    return GetInstanceProcAddr(instance, funcName);
}

DEBUG_LAYER_EXPORT VKAPI_ATTR VkResult VKAPI_CALL vkEnumerateInstanceExtensionProperties(
    const char* pLayerName, uint32_t* pPropertyCount, VkExtensionProperties* pProperties)
{
    return EnumerateInstanceExtensionProperties(pLayerName, pPropertyCount, pProperties);
}

DEBUG_LAYER_EXPORT VKAPI_ATTR VkResult VKAPI_CALL vkEnumerateDeviceExtensionProperties(VkPhysicalDevice physicalDevice,
    const char* pLayerName, uint32_t* pPropertyCount, VkExtensionProperties* pProperties)
{
    return EnumerateDeviceExtensionProperties(physicalDevice, pLayerName, pPropertyCount, pProperties);
}

DEBUG_LAYER_EXPORT VKAPI_ATTR VkResult VKAPI_CALL vkEnumerateInstanceLayerProperties(
    uint32_t* pPropertyCount, VkLayerProperties* pProperties)
{
    return EnumerateInstanceLayerProperties(pPropertyCount, pProperties);
}
}