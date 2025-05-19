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

#ifndef RS_PROFILER_CAPTUREDATA_H
#define RS_PROFILER_CAPTUREDATA_H

#include <map>
#include <string>
#include <vector>

namespace OHOS::Rosen {

class RSCaptureData final {
public:
    // every rs update
    inline static const std::string KEY_RS_FRAME_NUMBER = "rs_frame_number";
    inline static const std::string KEY_RS_SYNC_TIME = "rs_sync_time";
    inline static const std::string KEY_RS_FRAME_LEN = "rs_frame_len";
    inline static const std::string KEY_RS_CMD_COUNT = "rs_cmd_count";
    inline static const std::string KEY_RS_CMD_EXECUTE_COUNT = "rs_cmd_execute_count";
    inline static const std::string KEY_RS_PARCEL_CMD_LIST = "rs_parcel_cmd_list";
    inline static const std::string KEY_RS_PIXEL_IMAGE_ADDED = "rs_pixelimage_added";
    inline static const std::string KEY_RS_DIRTY_REGION = "rs_dirty_region";
    inline static const std::string KEY_RS_DIRTY_REGION_LIST = "rs_dirty_region_list";
    inline static const std::string KEY_RS_CPU_ID = "rs_cpu_id";
    inline static const std::string KEY_RS_VSYNC_ID = "rs_vsync_id";

   // events
   inline static const std::string KEY_EVENT_TYPE = "evt_type"; // event type
   inline static const std::string VAL_EVENT_TYPE_VSYNC = "val_vsync";
   inline static const std::string VAL_EVENT_TYPE_MSGERR = "val_msgerr";
   inline static const std::string VAL_EVENT_TYPE_MSGWARN = "val_msgwarn";
   inline static const std::string VAL_EVENT_TYPE_PIXELMAP = "val_pixelmap";
   inline static const std::string KEY_EVENT_MSG = "evt_msg"; // event param

    // every frame rendered
    inline static const std::string KEY_RENDER_FRAME_NUMBER = "render_frame_number";
    inline static const std::string KEY_RENDER_FRAME_LEN = "render_frame_len";

    // every 8ms
    inline static const std::string KEY_CPU_TEMP = "cpu_temp";
    inline static const std::string KEY_CPU_LOAD = "cpu_load";
    inline static const std::string KEY_CPU_FREQ = "cpu_freq";
    inline static const std::string KEY_CPU_CURRENT = "cpu_current";
    inline static const std::string KEY_CPU_ID = "cpu_id";

    inline static const std::string KEY_GPU_LOAD = "gpu_load";
    inline static const std::string KEY_GPU_FREQ = "gpu_freq";

    // Trace3D metrics
    inline static const std::string TRACE3D_FRAME_LENGTH = "frame_length_3d";
    inline static const std::string TRACE3D_COMPILE_SHADERS = "compile_shaders_3d";
    inline static const std::string TRACE3D_LINK_PROGRAMS = "link_programs_3d";
    inline static const std::string TRACE3D_DRAW_DIPS = "draw_dips_3d";
    inline static const std::string TRACE3D_DRAW_PRIMS = "draw_prims_3d";
    inline static const std::string TRACE3D_GPU_GENERATE_PRIMS = "gpu_generate_prims_3d";
    inline static const std::string TRACE3D_GPU_SAMPLES_PASSED = "gpu_samples_passed_3d";
    inline static const std::string TRACE3D_GPU_FRAME_TIME = "gpu_frame_time_3d";

    inline static const std::string TRACE3D_END_FRAME_TIME = "end_frame_time_3d";
    inline static const std::string TRACE3D_FRAME_NO = "frame_no_3d";
    inline static const std::string TRACE3D_CONTEXT_TYPE = "context_type_3d";
    inline static const std::string TRACE3D_CONTEXT_ID = "context_id_3d";

    RSCaptureData();
    ~RSCaptureData();

    void Reset();

    void SetTime(float time);

    float GetTime() const;

    void Serialize(class Archive& archive);
    void Serialize(std::vector<char>& out);
    void Deserialize(const std::vector<char>& in);

    void SetProperty(const std::string& name, const std::string& value);

    template<typename T>
    void SetProperty(const std::string& name, T value)
    {
        SetProperty(name, std::to_string(value));
    }

    const std::string& GetProperty(const std::string& name) const;
    float GetPropertyFloat(const std::string& name) const;
    double GetPropertyDouble(const std::string& name) const;
    int8_t GetPropertyInt8(const std::string& name) const;
    uint8_t GetPropertyUint8(const std::string& name) const;
    int16_t GetPropertyInt16(const std::string& name) const;
    uint16_t GetPropertyUint16(const std::string& name) const;
    int32_t GetPropertyInt32(const std::string& name) const;
    uint32_t GetPropertyUint32(const std::string& name) const;
    int64_t GetPropertyInt64(const std::string& name) const;
    uint64_t GetPropertyUint64(const std::string& name) const;

    [[nodiscard]] bool CpuIdMetricIsSupported() const noexcept
    {
        return cpuIdMetricsIsSupported_;
    }

    [[nodiscard]] bool IsSupportSyncTime() const noexcept;

    const auto& GetProps() const { return properties_; }
private:
    float time_ = 0.0f;
    std::map<std::string, std::string> properties_;

    bool cpuIdMetricsIsSupported_ = false;

    bool isSupportSyncTime_ = false;
};

} // namespace OHOS::Rosen

#endif // RS_PROFILER_CAPTUREDATA_H