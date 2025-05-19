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

#ifndef RS_PROFILER_FILE_H
#define RS_PROFILER_FILE_H

#include <cstdint>
#include <mutex>
#include <span>

#include "rs_profiler_capturedata.h"
#include "rs_profiler_utils.h"

#ifdef RENDER_PROFILER_APPLICATION
#include "rs_adapt.h"
#endif

namespace OHOS::Rosen {

#define RSFILE_VERSION_RENDER_METRICS_ADDED             0x240701
#define RSFILE_VERSION_RENDER_ANIMESTARTTIMES_ADDED     0x240723
#define RSFILE_VERSION_RENDER_TYPEFACE_FIX              0x240801
#define RSFILE_VERSION_LOG_EVENTS_ADDED                 0x250401
#define RSFILE_VERSION_TRACE3D_ADDED                    0x250428
#define RSFILE_VERSION_LATEST                           RSFILE_VERSION_TRACE3D_ADDED

class VersionHandler {
public:
    VersionHandler() { versionID_ = 0u; }
    void SetVersion(uint32_t versionID) { versionID_ = versionID; }

    bool ReadU64(uint64_t &value, size_t count, FILE* file) const {
        return (versionID_ >= RSFILE_VERSION_TRACE3D_ADDED) ? Read<uint64_t>(value, count, file)
                                                            : Read<uint32_t>(value, count, file);
    }

    void WriteU64(uint64_t value, size_t count, FILE* file) const {
        (versionID_ >= RSFILE_VERSION_TRACE3D_ADDED) ? Write<uint64_t>(value, count, file)
                                                     : Write<uint32_t>(value, count, file);
    }

private:
    template <typename T>
    bool Read(uint64_t &value, size_t count, FILE* file) const {
        return Utils::FileRead(&value, sizeof(T), count, file);;
    }

    template <typename T>
    void Write(uint64_t value, size_t count, FILE* file) const {
        const T truncatedValue = static_cast<T>(value);
        Utils::FileWrite(&truncatedValue, sizeof(T), count, file);
    }

    uint32_t versionID_;
};

struct RSFileLayer final {
    std::pair<uint64_t, uint64_t> layerHeader; // to put in GLOBAL HEADER

    RSCaptureData property;

    using TrackMarkup = std::vector<std::pair<uint64_t, uint64_t>>;
    static constexpr size_t MARKUP_SIZE = sizeof(TrackMarkup::value_type);

    TrackMarkup rsData;
    TrackMarkup rsMetrics;
    TrackMarkup renderMetrics;
    TrackMarkup gfxMetrics;
    TrackMarkup eventData;
    TrackMarkup trace3DMetrics;
    TrackMarkup trace3DLogsData;
    TrackMarkup trace3DGLCapture;
    TrackMarkup trace3DVKCapture;

    uint32_t readIndexRsData = 0;
    uint32_t readIndexRsMetrics = 0;
    uint32_t readIndexRenderMetrics = 0;
    uint32_t readIndexGfxMetrics = 0;
    uint32_t readIndexEventData = 0;
    uint32_t readIndexTrace3DMetrics = 0;
    uint32_t readIndexTrace3DLogsData = 0;
    uint32_t readIndexTrace3DGLCapture = 0;
    uint32_t readIndexTrace3DVKCapture = 0;
};

class RSFile final {
public:
    RSFile();

    static const std::string& GetDefaultPath();

    bool Create(const std::string& fname);
    bool Open(const std::string& fname);
    bool IsOpen() const;
    void Close();

    double GetWriteTime() const;
    void SetWriteTime(double time);

    uint32_t GetVersion() const;
    void SetVersion(uint32_t version);

    bool HasLayer(uint32_t layer) const;

    bool GetDataCopy(std::vector<uint8_t>& data); // copy the content of RSFile so far

    // GLOBAL HEADER
    const std::string& GetHeaderFirstFrame() const;
    void AddHeaderFirstFrame(const std::string& dataFirstFrame);
    const std::vector<std::pair<uint64_t, int64_t>>& GetAnimeStartTimes() const;
    void AddAnimeStartTimes(const std::vector<std::pair<uint64_t, int64_t>>& startTimes);
    void AddHeaderPid(pid_t pid);
    const std::vector<pid_t>& GetHeaderPids() const;
    void SetPreparedHeaderMode(bool mode);
    void SetPreparedHeader(const std::vector<uint8_t>& headerData);
    void GetPreparedHeader(std::vector<uint8_t>& headerData);

    // LAYER HEADER
    uint32_t AddLayer();
    void LayerAddHeaderProperty(uint32_t layer, const std::string& name, const std::string& value);
    void LayerGetHeaderProperty(uint32_t layer, const std::string& name, std::string& value);

    // LAYER DATA READ
    void ReadRSDataRestart();
    void ReadRSMetricsRestart(uint32_t layer);
    void ReadRenderMetricsRestart(uint32_t layer);
    void ReadGFXMetricsRestart(uint32_t layer);
    void ReadEventDataRestart(uint32_t layer);
    void ReadTrace3DMetricsRestart(uint32_t layer);
    void ReadTrace3DLogsDataRestart(uint32_t layer);
    void ReadTrace3DGLCaptureRestart(uint32_t layer);
    void ReadTrace3DVKCaptureRestart(uint32_t layer);
    bool RSDataEOF() const;
    bool RSMetricsEOF(uint32_t layer) const;
    bool RenderMetricsEOF(uint32_t layer) const;
    bool GFXMetricsEOF(uint32_t layer) const;
    bool EventDataEOF(uint32_t layer) const;
    bool Trace3DMetricsEOF(uint32_t layer) const;
    bool Trace3DLogsDataEOF(uint32_t layer) const;
    bool Trace3DGLCaptureEOF(uint32_t layer) const;
    bool Trace3DVKCaptureEOF(uint32_t layer) const;
    bool ReadRSData(double untilTime, std::vector<uint8_t>& data, double& readTime);
    bool ReadRSMetrics(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime);
    bool ReadRenderMetrics(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime);
    bool ReadGFXMetrics(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime);
    bool ReadEventData(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime);
    bool ReadTrace3DMetrics(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime);
    bool ReadTrace3DLogsData(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime);
    bool ReadTrace3DGLCapture(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime);
    bool ReadTrace3DVKCapture(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime);

    // LAYER DATA WRITE
    void WriteRSData(double time, const void* data, size_t size);
    void WriteRSMetrics(uint32_t layer, double time, const void* data, size_t size);
    void WriteRenderMetrics(uint32_t layer, double time, const void* data, size_t size);
    void WriteGFXMetrics(uint32_t layer, double time, uint32_t frame, const void* data, size_t size);
    void WriteEventData(uint32_t layer, double time, const void* data, size_t size);
    void WriteTrace3DMetrics(uint32_t layer, double time, uint32_t frame, const void* data, size_t size);
    void WriteTrace3DLogsData(uint32_t layer, double time, const void* data, size_t size);
    void WriteTrace3DGLCapture(uint32_t layer, double time, const void* data, size_t size);
    void WriteTrace3DVKCapture(uint32_t layer, double time, const void* data, size_t size);

    // VSYNC
    int64_t GetClosestVsyncId(int64_t vsyncId);
    double ConvertVsyncId2Time(int64_t vsyncId);
    int64_t ConvertTime2VsyncId(double time) const;
    void CacheVsyncId2Time(uint32_t layer);

    void UpdateParsels(std::span<std::span<const uint8_t>> parcels);

private:
    // READ/WRITE HEADERS
    std::string ReadHeaders();
    void WriteHeaders();

    // GLOBAL HEADER
    std::string ReadHeader();
    void WriteHeader();
    bool ReadHeaderPidList();
    bool ReadHeaderFirstScreen();

    // LAYER HEADER
    std::string LayerReadHeader(uint32_t layer);
    void LayerWriteHeader(uint32_t layer);

    template<typename Track>
    void LayerWriteHeaderOfTrack(const Track& track)
    {
        uint32_t recordSize = track.size();
        Utils::FileWrite(&recordSize, sizeof(recordSize), 1, file_);
        for (auto item : track) {
            versionHandler_.WriteU64(item.first, 1, file_);
            versionHandler_.WriteU64(item.second, 1, file_);
        }
    }

    template<typename Track>
    void LayerReadHeaderOfTrack(Track& track)
    {
        uint32_t recordSize;
        Utils::FileRead(&recordSize, sizeof(recordSize), 1, file_);
        track.resize(recordSize);
        for (size_t i = 0; i < recordSize; i++) {
            versionHandler_.ReadU64(track[i].first, 1, file_);
            versionHandler_.ReadU64(track[i].second, 1, file_);
        }
    }

    using LayerTrackIndexPtr = uint32_t RSFileLayer::*;
    using LayerTrackMarkupPtr = RSFileLayer::TrackMarkup RSFileLayer::*;
    struct LayerTrackPtr {
        LayerTrackIndexPtr index;
        LayerTrackMarkupPtr markup;
    };

    // LAYER DATA READ
    bool ReadTrackData(LayerTrackPtr track, double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime);
    void ReadTrackDataRestart(LayerTrackIndexPtr trackIndex, uint32_t layer);
    bool TrackEOF(LayerTrackPtr track, uint32_t layer) const;

    // LAYER DATA WRITE
    void WriteTrackData(LayerTrackMarkupPtr trackMarkup, uint32_t layer, double time, const void* data, size_t size);

private:
    FILE* file_ = nullptr;

    std::mutex writeMutex_;

    double writeStartTime_ = 0.0;
    uint32_t versionId_ = 0;
    uint64_t headerOff_ = 0u;
    uint64_t writeDataOff_ = 0u; // last byte of file where we can continue writing

    std::vector<pid_t> headerPidList_;
    std::vector<RSFileLayer> layerData_;
    std::vector<std::pair<uint64_t, int64_t>> headerAnimeStartTimes_;
    std::vector<uint8_t> preparedHeader_;
    std::map<int64_t, double> mapVsyncId2Time_;

    std::string headerFirstFrame_;

    bool wasChanged_ = false;
    bool preparedHeaderMode_ = false;

    VersionHandler versionHandler_;

    static constexpr size_t CHUNK_SIZE_MAX = 100'000'000;
    static constexpr size_t HEADER_SIZE_MAX = 512u * 1024u * 1024u;
};

} // namespace OHOS::Rosen

#endif // RS_PROFILER_FILE_H