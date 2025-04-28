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

#include "rs_profiler_file.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "rs_profiler_cache.h"

namespace OHOS::Rosen {

RSFile::RSFile() = default;

const std::string& RSFile::GetDefaultPath()
{
    static const std::string PATH("RECORD_IN_MEMORY");
    return PATH;
}

bool RSFile::Create(const std::string& fname)
{
    if (file_ != nullptr) {
        Close();
    }
    const std::lock_guard<std::mutex> lgMutex(writeMutex_);

#ifdef RENDER_PROFILER_APPLICATION
    file_ = Utils::FileOpen(fname, "wb");
#else
    file_ = Utils::FileOpen(fname, "wbe");
#endif
    if (file_ == nullptr) {
        return false;
    }

    uint32_t headerId = 'ROHR';
    Utils::FileWrite(&headerId, sizeof(headerId), 1, file_);
    Utils::FileWrite(&versionId_, sizeof(versionId_), 1, file_);

    versionHandler_.SetVersion(versionId_);
    headerOff_ = 0u; // Temp value, final value will be written at the end

    versionHandler_.WriteU64(headerOff_, 1, file_);

    writeDataOff_ = Utils::FileTell(file_);

    wasChanged_ = true;
    return true;
}

bool RSFile::Open(const std::string& fname)
{
    if (file_ != nullptr) {
        Close();
    }

#ifdef RENDER_PROFILER_APPLICATION
    file_ = Utils::FileOpen(fname, "r+b");
#else
    file_ = Utils::FileOpen(fname, "rbe");
#endif
    if (file_ == nullptr) {
        return false;
    }

    uint32_t headerId;
    Utils::FileRead(&headerId, sizeof(headerId), 1, file_);
    if (headerId != 'ROHR') { // Prohibit too old file versions
        Utils::FileClose(file_);
        file_ = nullptr;
        return false;
    }

    Utils::FileRead(&versionId_, sizeof(versionId_), 1, file_);

    versionHandler_.SetVersion(versionId_);
    versionHandler_.ReadU64(headerOff_, 1, file_);

    Utils::FileSeek(file_, 0, SEEK_END);
    writeDataOff_ = Utils::FileTell(file_);
    Utils::FileSeek(file_, static_cast<int64_t>(headerOff_), SEEK_SET);
    std::string errReason = ReadHeaders();
    if (errReason.size()) {
        Utils::FileClose(file_);
        file_ = nullptr;
        return false;
    }
    wasChanged_ = false;

    return true;
}

bool RSFile::IsOpen() const
{
    return file_ != nullptr;
}

void RSFile::Close()
{
    if (!file_) {
        return;
    }

    const std::lock_guard<std::mutex> lgMutex(writeMutex_);

    WriteHeaders();

    Utils::FileClose(file_);
    file_ = nullptr;

    writeStartTime_ = 0.0f;
    writeDataOff_ = headerOff_ = 0u;

    headerPidList_.clear();
    layerData_.clear();
    headerAnimeStartTimes_.clear();
    preparedHeader_.clear();
    mapVsyncId2Time_.clear();
    headerFirstFrame_.clear();

    ImageCache::Reset(); // Can be very risky

    preparedHeaderMode_ = wasChanged_ = false;
}

double RSFile::GetWriteTime() const
{
    return writeStartTime_;
}

void RSFile::SetWriteTime(double time)
{
    writeStartTime_ = time;
}

uint32_t RSFile::GetVersion() const
{
    return versionId_;
}

void RSFile::SetVersion(uint32_t version)
{
    versionId_ = version;
}

bool RSFile::HasLayer(uint32_t layer) const
{
    // if this condition is true, then layerData_ is surely not empty
    return layer < layerData_.size();
}

bool RSFile::GetDataCopy(std::vector<uint8_t>& data)
{
    const std::lock_guard<std::mutex> lgMutex(writeMutex_);

    WriteHeaders(); // Make sure the header is written

    size_t fileSize = Utils::FileSize(file_);
    if (fileSize == 0) {
        return false;
    }

    // File size threshold is set to ensure that the file is valid
    const size_t maxFileSize = 300000000;
    if (fileSize > maxFileSize) {
        return false;
    }

    data.clear();
    data.resize(fileSize);

    const int64_t position = static_cast<int64_t>(Utils::FileTell(file_));
    Utils::FileSeek(file_, 0, SEEK_SET);
    Utils::FileRead(file_, data.data(), fileSize);
    Utils::FileSeek(file_, position, SEEK_SET); // set ptr back

    return true;
}

// ***********************************
// *** GLOBAL HEADER

const std::string& RSFile::GetHeaderFirstFrame() const
{
    return headerFirstFrame_;
}

void RSFile::AddHeaderFirstFrame(const std::string& dataFirstFrame)
{
    headerFirstFrame_ = dataFirstFrame;
    wasChanged_ = true;
}

const std::vector<std::pair<uint64_t, int64_t>>& RSFile::GetAnimeStartTimes() const
{
    return headerAnimeStartTimes_;
}

void RSFile::AddAnimeStartTimes(const std::vector<std::pair<uint64_t, int64_t>>& startTimes)
{
    headerAnimeStartTimes_ = startTimes;
    wasChanged_ = true;
}

void RSFile::AddHeaderPid(pid_t pid)
{
    if (std::find(std::begin(headerPidList_), std::end(headerPidList_), pid) != std::end(headerPidList_)) {
        return;
    }
    headerPidList_.push_back(pid);

    wasChanged_ = true;
}

const std::vector<pid_t>& RSFile::GetHeaderPids() const
{
    return headerPidList_;
}

void RSFile::SetPreparedHeaderMode(bool mode)
{
    preparedHeaderMode_ = mode;
}

void RSFile::SetPreparedHeader(const std::vector<uint8_t>& headerData)
{
    preparedHeader_ = headerData;
}

void RSFile::GetPreparedHeader(std::vector<uint8_t>& headerData)
{
    headerData = preparedHeader_;
}

std::string RSFile::ReadHeader()
{
    const std::string errCode = "can't read header";
    if (!file_) {
        return errCode;
    }

    Utils::FileSeek(file_, static_cast<int64_t>(headerOff_), SEEK_SET);
    const uint64_t subHeaderStartOff = Utils::FileTell(file_);

    // READ what was write start time
    if (!Utils::FileRead(&writeStartTime_, 1, sizeof(writeStartTime_), file_)) {
        return errCode;
    }

    // READ PID LIST
    if (!ReadHeaderPidList()) {
        return errCode;
    }

    // READ FIRST SCREEN
    if (!ReadHeaderFirstScreen()) {
        return errCode;
    }

    // READ ANIME START TIMES
    if (versionId_ >= RSFILE_VERSION_RENDER_ANIMESTARTTIMES_ADDED) {
        uint32_t startTimesSize = 0u;
        if (!Utils::FileRead(&startTimesSize, sizeof(startTimesSize), 1, file_) && startTimesSize > CHUNK_SIZE_MAX) {
            return errCode;
        }
        headerAnimeStartTimes_.resize(startTimesSize);
        if (!Utils::FileRead(headerAnimeStartTimes_.data(),
                headerAnimeStartTimes_.size() * sizeof(std::pair<uint64_t, int64_t>), 1, file_)) {
            return errCode;
        }
    }

    // ALL TEXTURES
    ImageCache::Deserialize(file_);

    if (preparedHeaderMode_) {
        const size_t subHeaderEndOff = Utils::FileTell(file_);
        Utils::FileSeek(file_, static_cast<int64_t>(subHeaderStartOff), SEEK_SET);
        const size_t subHeaderLen = subHeaderEndOff - subHeaderStartOff;
        if (subHeaderLen > HEADER_SIZE_MAX) {
            return errCode;
        }
        preparedHeader_.resize(subHeaderLen);
        if (!Utils::FileRead(preparedHeader_.data(), subHeaderLen, 1, file_)) {
            return errCode;
        }
    }

    // READ LAYERS OFFSETS
    uint32_t recordSize = 0u;
    if (!Utils::FileRead(&recordSize, sizeof(recordSize), 1, file_) && recordSize > CHUNK_SIZE_MAX) {
        return errCode;
    }
    layerData_.resize(recordSize);
    for (auto& i : layerData_) {
        // Read separately because uint32_t, uint32_t or uint64_t, uint64_t
        bool res1 = versionHandler_.ReadU64(i.layerHeader.first, 1, file_);
        bool res2 = versionHandler_.ReadU64(i.layerHeader.second, 1, file_);
        if (!(res1 && res2)) {
            return errCode;
        }
        
        i.readIndexRsData = 0;
    }

    return "";
}

void RSFile::WriteHeader()
{
    // WARNING removed redundant mutex
    if (!file_) {
        return;
    }

    headerOff_ = writeDataOff_;
    Utils::FileSeek(file_, static_cast<int64_t>(writeDataOff_), SEEK_SET);

    if (preparedHeaderMode_) {
        // WRITE RAW
        Utils::FileWrite(preparedHeader_.data(), 1, preparedHeader_.size(), file_);
        preparedHeader_.clear();
    } else {
        // WRITE TIME START
        Utils::FileWrite(&writeStartTime_, 1, sizeof(writeStartTime_), file_);

        // SAVE PID LIST
        const uint32_t recordSize = headerPidList_.size();
        Utils::FileWrite(&recordSize, sizeof(recordSize), 1, file_);
        Utils::FileWrite(headerPidList_.data(), headerPidList_.size(), sizeof(pid_t), file_);

        // SAVE FIRST SCREEN
        uint32_t firstScrSize = headerFirstFrame_.size();
        Utils::FileWrite(&firstScrSize, sizeof(firstScrSize), 1, file_);
        Utils::FileWrite(headerFirstFrame_.data(), headerFirstFrame_.size(), 1, file_);

        if (versionId_ >= RSFILE_VERSION_RENDER_ANIMESTARTTIMES_ADDED) {
            // ANIME START TIMES
            uint32_t startTimesSize = headerAnimeStartTimes_.size();
            Utils::FileWrite(&startTimesSize, sizeof(startTimesSize), 1, file_);
            Utils::FileWrite(headerAnimeStartTimes_.data(),
                headerAnimeStartTimes_.size() * sizeof(std::pair<uint64_t, int64_t>), 1, file_);
        }

        // ALL TEXTURES
        ImageCache::Serialize(file_);
    }

    // SAVE LAYERS OFFSETS
    const uint32_t recordSize = layerData_.size();
    Utils::FileWrite(&recordSize, sizeof(recordSize), 1, file_);
    for (auto& i : layerData_) {
        // Write separately
        versionHandler_.WriteU64(i.layerHeader.first, 1, file_);
        versionHandler_.WriteU64(i.layerHeader.second, 1, file_);
    }

    constexpr int preambleSize = 8;
    Utils::FileSeek(file_, preambleSize, SEEK_SET);

    versionHandler_.WriteU64(headerOff_, 1, file_);
}

bool RSFile::ReadHeaderPidList()
{
    uint32_t recordSize = 0u;
    Utils::FileRead(&recordSize, sizeof(recordSize), 1, file_);
    if (recordSize > CHUNK_SIZE_MAX) {
        return false;
    }
    headerPidList_.resize(recordSize);
    Utils::FileRead(headerPidList_.data(), headerPidList_.size(), sizeof(pid_t), file_);
    return true;
}

bool RSFile::ReadHeaderFirstScreen()
{
    uint32_t firstScrSize = 0u;
    Utils::FileRead(&firstScrSize, sizeof(firstScrSize), 1, file_);
    if (firstScrSize > CHUNK_SIZE_MAX) {
        return false;
    }
    headerFirstFrame_.resize(firstScrSize);
    Utils::FileRead(headerFirstFrame_.data(), headerFirstFrame_.size(), 1, file_);
    return true;
}

// ***********************************
// *** LAYER HEADER

uint32_t RSFile::AddLayer()
{
    const uint32_t newId = layerData_.size();
    const RSFileLayer data;
    layerData_.push_back(data);

    wasChanged_ = true;

    return newId;
}

void RSFile::LayerAddHeaderProperty(uint32_t layer, const std::string& name, const std::string& value)
{
    if (!HasLayer(layer)) {
        return;
    }

    RSFileLayer& layerData = layerData_[layer];
    layerData.property.SetProperty(name, value);

    wasChanged_ = true;
}

void RSFile::LayerGetHeaderProperty(uint32_t layer, const std::string& name, std::string& value)
{
    if (!file_ || !HasLayer(layer)) {
        value = "";
        return;
    }

    value = layerData_[layer].property.GetProperty(name);
}

std::string RSFile::LayerReadHeader(uint32_t layer)
{
    const std::string errCode = "can't read layer header";
    if (!file_ || !HasLayer(layer)) {
        return errCode;
    }

    RSFileLayer& layerData = layerData_[layer];

    Utils::FileSeek(file_, static_cast<int64_t>(layerData.layerHeader.first), SEEK_SET);

    // READ LAYER PROPERTY
    uint32_t recordSize = 0u;
    Utils::FileRead(&recordSize, sizeof(recordSize), 1, file_);
    if (recordSize > CHUNK_SIZE_MAX) {
        return errCode;
    }
    std::vector<char> propertyData;
    propertyData.resize(recordSize);
    Utils::FileRead(propertyData.data(), recordSize, 1, file_);

    layerData.property.Deserialize(propertyData);
    LayerReadHeaderOfTrack(layerData.rsData);
    LayerReadHeaderOfTrack(layerData.trace3DLogsData);
    LayerReadHeaderOfTrack(layerData.rsMetrics);
    if (versionId_ >= RSFILE_VERSION_RENDER_METRICS_ADDED) {
        LayerReadHeaderOfTrack(layerData.renderMetrics);
    }
    if (versionId_ >= RSFILE_VERSION_LOG_EVENTS_ADDED) {
        LayerReadHeaderOfTrack(layerData.eventData);
    }
    LayerReadHeaderOfTrack(layerData.trace3DMetrics);
    LayerReadHeaderOfTrack(layerData.gfxMetrics);
    if (versionId_ >= RSFILE_VERSION_TRACE3D_ADDED) {
        LayerReadHeaderOfTrack(layerData.trace3DGLCapture);
        LayerReadHeaderOfTrack(layerData.trace3DVKCapture);
    }

    return "";
}

void RSFile::LayerWriteHeader(uint32_t layer)
{
    if (!file_ || !HasLayer(layer)) {
        return;
    }

    RSFileLayer& layerData = layerData_[layer];

    const uint64_t layerHeaderOff = writeDataOff_; // position of layer table
    Utils::FileSeek(file_, static_cast<int64_t>(writeDataOff_), SEEK_SET);

    std::vector<char> propertyData;
    layerData.property.Serialize(propertyData);

    // SAVE LAYER PROPERTY
    uint32_t recordSize = propertyData.size();
    Utils::FileWrite(&recordSize, sizeof(recordSize), 1, file_);
    Utils::FileWrite(propertyData.data(), propertyData.size(), 1, file_);

    LayerWriteHeaderOfTrack(layerData.rsData);
    LayerWriteHeaderOfTrack(layerData.trace3DLogsData);
    LayerWriteHeaderOfTrack(layerData.rsMetrics);
    if (versionId_ >= RSFILE_VERSION_RENDER_METRICS_ADDED) {
        LayerWriteHeaderOfTrack(layerData.renderMetrics);
    }
    if (versionId_ >= RSFILE_VERSION_LOG_EVENTS_ADDED) {
        LayerWriteHeaderOfTrack(layerData.eventData);
    }
    LayerWriteHeaderOfTrack(layerData.trace3DMetrics);
    LayerWriteHeaderOfTrack(layerData.gfxMetrics);
    if (versionId_ >= RSFILE_VERSION_TRACE3D_ADDED) {
        LayerWriteHeaderOfTrack(layerData.trace3DGLCapture);
        LayerWriteHeaderOfTrack(layerData.trace3DVKCapture);
    }
    layerData.layerHeader = { layerHeaderOff, Utils::FileTell(file_) - layerHeaderOff }; // position of layer table

    writeDataOff_ = Utils::FileTell(file_);
}

// ***********************************
// *** LAYER DATA - READ

void RSFile::ReadRSDataRestart()
{
    ReadTrackDataRestart(&RSFileLayer::readIndexRsData, 0);
}

void RSFile::ReadRSMetricsRestart(uint32_t layer)
{
    ReadTrackDataRestart(&RSFileLayer::readIndexRsMetrics, layer);
}

void RSFile::ReadRenderMetricsRestart(uint32_t layer)
{
    ReadTrackDataRestart(&RSFileLayer::readIndexRenderMetrics, layer);
}

void RSFile::ReadGFXMetricsRestart(uint32_t layer)
{
    ReadTrackDataRestart(&RSFileLayer::readIndexGfxMetrics, layer);
}

void RSFile::ReadEventDataRestart(uint32_t layer)
{
    ReadTrackDataRestart(&RSFileLayer::readIndexEventData, layer);
}

void RSFile::ReadTrace3DMetricsRestart(uint32_t layer)
{
    ReadTrackDataRestart(&RSFileLayer::readIndexTrace3DMetrics, layer);
}

void RSFile::ReadTrace3DLogsDataRestart(uint32_t layer)
{
    ReadTrackDataRestart(&RSFileLayer::readIndexTrace3DLogsData, layer);
}

void RSFile::ReadTrace3DGLCaptureRestart(uint32_t layer)
{
    ReadTrackDataRestart(&RSFileLayer::readIndexTrace3DGLCapture, layer);
}

void RSFile::ReadTrace3DVKCaptureRestart(uint32_t layer)
{
    ReadTrackDataRestart(&RSFileLayer::readIndexTrace3DVKCapture, layer);
}

bool RSFile::RSDataEOF() const
{
    return TrackEOF({ &RSFileLayer::readIndexRsData, &RSFileLayer::rsData }, 0);
}

bool RSFile::RSMetricsEOF(uint32_t layer) const
{
    return TrackEOF({ &RSFileLayer::readIndexRsMetrics, &RSFileLayer::rsMetrics }, layer);
}

bool RSFile::RenderMetricsEOF(uint32_t layer) const
{
    return TrackEOF({ &RSFileLayer::readIndexRenderMetrics, &RSFileLayer::renderMetrics }, layer);
}

bool RSFile::GFXMetricsEOF(uint32_t layer) const
{
    return TrackEOF({ &RSFileLayer::readIndexGfxMetrics, &RSFileLayer::gfxMetrics }, layer);
}

bool RSFile::EventDataEOF(uint32_t layer) const
{
    return TrackEOF({ &RSFileLayer::readIndexEventData, &RSFileLayer::eventData }, layer);
}

bool RSFile::Trace3DMetricsEOF(uint32_t layer) const
{
    return TrackEOF({ &RSFileLayer::readIndexTrace3DMetrics, &RSFileLayer::trace3DMetrics }, layer);
}

bool RSFile::Trace3DLogsDataEOF(uint32_t layer) const
{
    return TrackEOF({ &RSFileLayer::readIndexTrace3DLogsData, &RSFileLayer::trace3DLogsData }, layer);
}

bool RSFile::Trace3DGLCaptureEOF(uint32_t layer) const
{
    return TrackEOF({ &RSFileLayer::readIndexTrace3DGLCapture, &RSFileLayer::trace3DGLCapture }, layer);
}

bool RSFile::Trace3DVKCaptureEOF(uint32_t layer) const
{
    return TrackEOF({ &RSFileLayer::readIndexTrace3DVKCapture, &RSFileLayer::trace3DVKCapture }, layer);
}

bool RSFile::ReadRSData(double untilTime, std::vector<uint8_t>& data, double& readTime)
{
    readTime = 0.0;
    if (!file_ || layerData_.empty()) {
        return false;
    }

    RSFileLayer& layerData = layerData_[0];

    if (layerData.readIndexRsData >= layerData.rsData.size()) {
        return false;
    }

    Utils::FileSeek(file_, layerData.rsData[layerData.readIndexRsData].first, SEEK_SET);

    Utils::FileRead(&readTime, sizeof(readTime), 1, file_);
    constexpr double epsilon = 1e-9;
    if (readTime >= untilTime + epsilon) {
        return false;
    }

    // uint32_t dataLen
    const uint64_t dataLen = layerData.rsData[layerData.readIndexRsData].second - sizeof(readTime);
    if (dataLen > CHUNK_SIZE_MAX) {
        return false;
    }
    data.resize(dataLen);
    Utils::FileRead(data.data(), dataLen, 1, file_);

    layerData.readIndexRsData++;
    return true;
}

bool RSFile::ReadRSMetrics(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime)
{
    return ReadTrackData(
        { &RSFileLayer::readIndexRsMetrics, &RSFileLayer::rsMetrics }, untilTime, layer, data, readTime);
}

bool RSFile::ReadRenderMetrics(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime)
{
    return ReadTrackData(
        { &RSFileLayer::readIndexRenderMetrics, &RSFileLayer::renderMetrics }, untilTime, layer, data, readTime);
}

bool RSFile::ReadGFXMetrics(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime)
{
    return ReadTrackData(
        { &RSFileLayer::readIndexGfxMetrics, &RSFileLayer::gfxMetrics }, untilTime, layer, data, readTime);
}

bool RSFile::ReadEventData(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime)
{
    return ReadTrackData({ &RSFileLayer::readIndexEventData, &RSFileLayer::eventData }, untilTime, layer, data, readTime);
}

bool RSFile::ReadTrace3DMetrics(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime)
{
    return ReadTrackData(
        { &RSFileLayer::readIndexTrace3DMetrics, &RSFileLayer::trace3DMetrics }, untilTime, layer, data, readTime);
}

bool RSFile::ReadTrace3DLogsData(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime)
{
    return ReadTrackData(
        { &RSFileLayer::readIndexTrace3DLogsData, &RSFileLayer::trace3DLogsData }, untilTime, layer, data, readTime);
}

bool RSFile::ReadTrace3DGLCapture(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime)
{
    return ReadTrackData(
        { &RSFileLayer::readIndexTrace3DGLCapture, &RSFileLayer::trace3DGLCapture }, untilTime, layer, data, readTime);
}

bool RSFile::ReadTrace3DVKCapture(double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime)
{
    return ReadTrackData(
        { &RSFileLayer::readIndexTrace3DVKCapture, &RSFileLayer::trace3DVKCapture }, untilTime, layer, data, readTime);
}

bool RSFile::ReadTrackData(
    LayerTrackPtr track, double untilTime, uint32_t layer, std::vector<uint8_t>& data, double& readTime)
{
    if (!file_ || !HasLayer(layer)) {
        return false;
    }

    RSFileLayer& layerData = layerData_[layer];
    auto& trackIndex = layerData.*track.index;
    auto& trackMarkup = layerData.*track.markup;

    if (trackIndex >= trackMarkup.size()) {
        return false;
    }

    Utils::FileSeek(file_, static_cast<int64_t>(trackMarkup[trackIndex].first), SEEK_SET);
    Utils::FileRead(&readTime, sizeof(readTime), 1, file_);
    if (readTime > untilTime) {
        return false;
    }

    // const uint32_t dataLen = trackMarkup[trackIndex].second - RSFileLayer::MARKUP_SIZE;
    const uint64_t dataLen = trackMarkup[trackIndex].second - sizeof(readTime);
    if (dataLen > CHUNK_SIZE_MAX) {
        return false;
    }
    data.resize(dataLen);
    Utils::FileRead(data.data(), dataLen, 1, file_);

    trackIndex++;
    return true;
}

void RSFile::ReadTrackDataRestart(LayerTrackIndexPtr trackIndex, uint32_t layer)
{
    if (!HasLayer(layer)) {
        return;
    }

    RSFileLayer& layerData = layerData_[layer];
    layerData.*trackIndex = 0;
}

bool RSFile::TrackEOF(LayerTrackPtr track, uint32_t layer) const
{
    if (!file_ || !HasLayer(layer)) {
        return true;
    }

    const RSFileLayer& layerData = layerData_[layer];
    return layerData.*track.index >= (layerData.*track.markup).size();
}

// ***********************************
// *** LAYER DATA - WRITE

void RSFile::WriteRSData(double time, const void* data, size_t size)
{
    WriteTrackData(&RSFileLayer::rsData, 0, time, data, size);
}

void RSFile::WriteRSMetrics(uint32_t layer, double time, const void* data, size_t size)
{
    WriteTrackData(&RSFileLayer::rsMetrics, layer, time, data, size);
}

void RSFile::WriteRenderMetrics(uint32_t layer, double time, const void* data, size_t size)
{
    WriteTrackData(&RSFileLayer::renderMetrics, layer, time, data, size);
}

void RSFile::WriteGFXMetrics(uint32_t layer, double time, uint32_t /*frame*/, const void* data, size_t size)
{
    WriteTrackData(&RSFileLayer::gfxMetrics, layer, time, data, size);
}

void RSFile::WriteEventData(uint32_t layer, double time, const void* data, size_t size)
{
    WriteTrackData(&RSFileLayer::eventData, layer, time, data, size);
}

void RSFile::WriteTrace3DMetrics(uint32_t layer, double time, uint32_t /*frame*/, const void* data, size_t size)
{
    WriteTrackData(&RSFileLayer::trace3DMetrics, layer, time, data, size);
}

void RSFile::WriteTrace3DLogsData(uint32_t layer, double time, const void* data, size_t size)
{
    WriteTrackData(&RSFileLayer::trace3DLogsData, layer, time, data, size);
}

void RSFile::WriteTrace3DGLCapture(uint32_t layer, double time, const void* data, size_t size)
{
    WriteTrackData(&RSFileLayer::trace3DGLCapture, layer, time, data, size);
}

void RSFile::WriteTrace3DVKCapture(uint32_t layer, double time, const void* data, size_t size)
{
    WriteTrackData(&RSFileLayer::trace3DVKCapture, layer, time, data, size);
}

// ***********************************
// *** VSYNC

int64_t RSFile::GetClosestVsyncId(int64_t vsyncId)
{
    if (mapVsyncId2Time_.count(vsyncId)) {
        return vsyncId;
    }
    if (!mapVsyncId2Time_.size()) {
        return 0;
    }

    int64_t minVSync = mapVsyncId2Time_.begin()->first;
    int64_t maxVSync = mapVsyncId2Time_.rbegin()->first;

    auto it = mapVsyncId2Time_.lower_bound(vsyncId);
    if (it != mapVsyncId2Time_.end()) {
        return it->first;
    }
    return minVSync;
}

double RSFile::ConvertVsyncId2Time(int64_t vsyncId)
{
    if (mapVsyncId2Time_.count(vsyncId)) {
        return mapVsyncId2Time_[vsyncId];
    }
    return 0.0;
}

int64_t RSFile::ConvertTime2VsyncId(double time) const
{
    constexpr double numericError = 1e-5;
    for (const auto& item : mapVsyncId2Time_) {
        if (time <= item.second + numericError) {
            return item.first;
        }
    }
    return 0;
}

void RSFile::CacheVsyncId2Time(uint32_t layer)
{
    mapVsyncId2Time_.clear();

    if (!file_ || !HasLayer(layer)) {
        return;
    }

    LayerTrackPtr track = { &RSFileLayer::readIndexRsMetrics, &RSFileLayer::rsMetrics };

    RSFileLayer& layerData = layerData_[layer];
    const auto& trackMarkup = layerData.*track.markup;

    double readTime;
    std::vector<char> data;

    for (const auto& trackItem : trackMarkup) {
        Utils::FileSeek(file_, static_cast<int64_t>(trackItem.first), SEEK_SET);
        Utils::FileRead(&readTime, sizeof(readTime), 1, file_);

        constexpr char packetTypeRsMetrics = 2;
        char packetType;

        Utils::FileRead(&packetType, sizeof(packetType), 1, file_);
        if (packetType != packetTypeRsMetrics) {
            continue;
        }

        // const int32_t dataLen = trackItem.second - RSFileLayer::MARKUP_SIZE - 1;
        const uint64_t dataLen = trackItem.second - sizeof(readTime) - sizeof(packetType);
        constexpr uint64_t dataLenMax = 100'000;
        if (dataLen < 0 || dataLen > dataLenMax) {
            continue;
        }
        data.resize(dataLen);
        Utils::FileRead(data.data(), dataLen, 1, file_);

        RSCaptureData captureData;
        captureData.Deserialize(data);
        int64_t readVsyncId = captureData.GetPropertyInt64(RSCaptureData::KEY_RS_VSYNC_ID);
        if (readVsyncId > 0 && !mapVsyncId2Time_.count(readVsyncId)) {
            mapVsyncId2Time_.insert({readVsyncId, readTime});
        }
    }
}

void RSFile::UpdateParsels(std::span<std::span<const uint8_t>> parcels)
{
    RSFileLayer& layerData = layerData_[0];

    uint64_t prevWriteDataOff = writeDataOff_;

    for (size_t i = 0; i < parcels.size(); ++i) {
        writeDataOff_ = layerData.rsData[i].first;
        const auto time = *reinterpret_cast<const double*>(&parcels[i][0]);
        WriteRSData(time, parcels[i].data() + sizeof(double), parcels[i].size() - sizeof(double));
    }

    writeDataOff_ = prevWriteDataOff;
}

void RSFile::WriteTrackData(LayerTrackMarkupPtr trackMarkup, uint32_t layer, double time, const void* data, size_t size)
{
    const std::lock_guard<std::mutex> lgMutex(writeMutex_);

    if (!file_ || !HasLayer(layer)) {
        return;
    }

    RSFileLayer& layerData = layerData_[layer];
    (layerData.*trackMarkup).emplace_back(writeDataOff_, size + sizeof(time));

    Utils::FileSeek(file_, static_cast<int64_t>(writeDataOff_), SEEK_SET);
    Utils::FileWrite(&time, sizeof(time), 1, file_);
    Utils::FileWrite(data, size, 1, file_);
    writeDataOff_ = Utils::FileTell(file_);
}

// ***********************************
// *** READ/WRITE HEADERS

std::string RSFile::ReadHeaders()
{
    std::string errReason = ReadHeader();
    if (errReason.size()) {
        return errReason;
    }
    for (size_t i = 0; i < layerData_.size(); i++) {
        errReason = LayerReadHeader(i);
        if (errReason.size()) {
            return errReason;
        }
    }
    return "";
}

void RSFile::WriteHeaders()
{
    if (!(file_ && wasChanged_)) {
        return;
    }
    for (size_t i = 0; i < layerData_.size(); i++) {
        LayerWriteHeader(i);
    }
    WriteHeader();
}

} // namespace OHOS::Rosen