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
#include "rs_profiler_capture_recorder.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>

#include "include/core/SkDocument.h"
#include "include/core/SkPicture.h"
#include "include/core/SkPictureRecorder.h"
#include "include/core/SkSerialProcs.h"
#include "include/core/SkStream.h"
#include "include/utils/SkNWayCanvas.h"
#include "src/utils/SkMultiPictureDocument.h"
#include "tools/SkSharingProc.h"

#include "common/rs_common_def.h"
#include "draw/canvas.h"
#include "drawing/engine_adapter/skia_adapter/skia_canvas.h"
#include "pipeline/rs_recording_canvas.h"
#include "pipeline/rs_main_thread.h"
#include "platform/common/rs_system_properties.h"
#include "transaction/rs_marshalling_helper.h"

#include "rs_profiler_network.h"
#include "rs_profiler_packet.h"
#include "rs_profiler_settings.h"
#include "rs_profiler_utils.h"

using namespace std::chrono;

namespace OHOS::Rosen {

static const Int32Parameter MSKP_COUNTER("mskp.counter");
static const Int32Parameter MSKP_MAX("mskp.max");
static const StringParameter MSKP_PATH("mskp.path");
static const BoolParameter IS_MSKP("mskp.isMskp");

RSCaptureRecorder::RSCaptureRecorder()
{
    profilerEnabled_ = RSSystemProperties::GetProfilerEnabled();
    InvalidateDrawingCanvasNodeId();
}

RSCaptureRecorder::~RSCaptureRecorder() = default;

void RSCaptureRecorder::SetProfilerEnabled(bool val)
{
    profilerEnabled_ = val;
}

bool RSCaptureRecorder::IsRecordingEnabled()
{
    return RSSystemProperties::GetInstantRecording();
}

void RSCaptureRecorder::InvalidateDrawingCanvasNodeId()
{
    SetDrawingCanvasNodeId(INVALID_NODEID);
}

void RSCaptureRecorder::SetDrawingCanvasNodeId(uint64_t nodeId)
{
    drawingCanvasNodeId_ = nodeId;
}

bool RSCaptureRecorder::GetCapturingMode()
{
    auto recFlag = RSSystemProperties::GetInstantRecording();
    recordEnabled_ = recFlag > 0; // > 0 - capturing is on, <=0 - off
    dirtyRegion_ = recFlag == 1; // 1 - dirty region only, >1 - fullframe
    return (recordEnabled_ && !dirtyRegion_); // return flag for fullframe dirty region
}

Drawing::Canvas* RSCaptureRecorder::TryInstantCapture(float width, float height)
{
    if (!IsRecordingEnabled()) {
        return nullptr;
    }
    if (RSSystemProperties::GetSaveRDC()) {
        // for saving .drawing file
        recordingTriggeredFullFrame_ = true;
        return TryInstantCaptureDrawing(width, height);
    }

    mskpFramenumberLocal_ = RSSystemProperties::GetRecordingFramenumber();
    bool mskpLocalRecording = mskpFramenumberLocal_ > 0;
    // for saving .mskp file
    if (mskpLocalRecording) {
        mskpMaxLocal_ = mskpFramenumberLocal_;
        mskpIdxNext_ = mskpIdxCurrent_ + 1;
    } else {
        mskpMaxLocal_ = *MSKP_MAX;
        mskpIdxNext_ = *MSKP_COUNTER;
    }

    if (*IS_MSKP || mskpLocalRecording) {
        // record next frame, triggered by profiler step
        if ((mskpIdxCurrent_ != mskpIdxNext_) && (mskpMaxLocal_ > 0)) {
            recordingTriggeredFullFrame_ = true;
            return TryCaptureMSKP(width, height);
        }
        return nullptr;
    }
    if (isMskpActive_) {
        return nullptr;
    }
    // for saving .skp file
    recordingTriggeredFullFrame_ = true;
    return TryInstantCaptureSKP(width, height);
}

void RSCaptureRecorder::EndInstantCapture()
{
    if (!(IsRecordingEnabled() && recordingTriggeredFullFrame_) && !isMskpActive_) {
        return;
    }
    recordingTriggeredFullFrame_ = false;
    if (RSSystemProperties::GetSaveRDC()) {
        // for saving .drawing file
        EndInstantCaptureDrawing();
        return;
    }
    if (((mskpMaxLocal_ > 0) && isPageActive_) || isMskpActive_) {
        recordingTriggeredFullFrame_ = false;
        return EndCaptureMSKP();
    }

    // for saving .skp file
    recordingTriggeredFullFrame_ = false;
    Network::SendMessage("Finishing .skp capturing");
    EndInstantCaptureSKP();
}

Drawing::Canvas* RSCaptureRecorder::TryDrawingCanvasCapture(float width, float height, uint64_t nodeId)
{
    if (drawingCanvasNodeId_ != nodeId) {
        return nullptr;
    }

    recordingTriggeredDrawingCanvas_ = true;
    return TryInstantCaptureSKP(width, height);
}

void RSCaptureRecorder::EndDrawingCanvasCapture()
{
    if (!recordingTriggeredDrawingCanvas_) {
        return;
    }
    recordingTriggeredDrawingCanvas_ = false;
    EndInstantCaptureSKP();
}

std::pair<uint32_t, uint32_t> RSCaptureRecorder::GetDirtyRect(uint32_t displayWidth, uint32_t displayHeight)
{
    if (IsRecordingEnabled()) {
        return std::pair<uint32_t, uint32_t>(displayWidth, displayHeight);
    }
    return std::pair<uint32_t, uint32_t>(0, 0);
}

bool RSCaptureRecorder::PullAndSendRdc()
{
    const std::string path("/data/autocaps");
    if (!std::filesystem::exists(path)) {
        return false;
    }
    std::vector<std::string> files;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(path)) {
        const std::filesystem::path& path = entry.path();
        if (path.extension() == ".rdc") {
            files.emplace_back(path.generic_string());
        }
    }
    const size_t filesRequired = 1;
    if (files.size() == filesRequired) {
        Network::SendRdcPath(files[0]);
        return true;
    }
    return false;
}

void RSCaptureRecorder::InitMSKP()
{
    std::string mskpFilename = MSKP_PATH.ToString();
    // check is MSKP_PATH is non-empty
    const auto extSize = 4;
    if (mskpFilename.size() <= extSize) {
        mskpFilename = "/data/service/el0/render_service/capture_" + GenerateTimestamp() + ".mskp";
    }
    auto stream = std::make_unique<SkFILEWStream>(mskpFilename.data());
    if (!stream->isValid()) {
        std::cout << "Could not open " << mskpFilename << " for writing." << std::endl;
        return;
    }
    openMultiPicStream_ = std::move(stream);

    SkSerialProcs procs;
    serialContext_ = std::make_unique<SkSharingSerialContext>();
    procs.fImageProc = SkSharingSerialContext::serializeImage;
    procs.fImageCtx = serialContext_.get();
    procs.fTypefaceProc = [](SkTypeface* tf, void* ctx) {
        return tf->serialize(SkTypeface::SerializeBehavior::kDoIncludeData);
    };
    multiPic_ = SkMakeMultiPictureDocument(
        openMultiPicStream_.get(), &procs, [sharingCtx = serialContext_.get()](const SkPicture* pic) {
            SkSharingSerialContext::collectNonTextureImagesFromPicture(pic, sharingCtx);
        });
    isMskpActive_ = true;
}

ExtendRecordingCanvas* RSCaptureRecorder::TryInstantCaptureDrawing(float width, float height)
{
    recordingCanvas_ = std::make_unique<ExtendRecordingCanvas>(width, height);
    return recordingCanvas_.get();
}

void RSCaptureRecorder::EndInstantCaptureDrawing()
{
    auto drawCmdList = recordingCanvas_->GetDrawCmdList();

    const size_t recordingParcelCapacity = 234 * 1000 * 1024;
    std::shared_ptr<MessageParcel> messageParcel = std::make_shared<MessageParcel>();
    messageParcel->SetMaxCapacity(recordingParcelCapacity);
    RSMarshallingHelper::BeginNoSharedMem(std::this_thread::get_id());
    bool marshallingComplete = RSMarshallingHelper::Marshalling(*messageParcel, drawCmdList);
    RSMarshallingHelper::EndNoSharedMem();

    if (!marshallingComplete) {
        RSSystemProperties::SetInstantRecording(0);
        return;
    }

    size_t parcelSize = messageParcel->GetDataSize();
    uintptr_t parcelBuf = messageParcel->GetData();

    // Create file and write the parcel
    const std::string drawCmdListFilename = "/data/default.drawing";
    FILE* f = Utils::FileOpen(drawCmdListFilename, "wbe");
    if (f == nullptr) {
        RSSystemProperties::SetInstantRecording(0);
        return;
    }
    Utils::FileWrite(reinterpret_cast<uint8_t*>(parcelBuf), sizeof(uint8_t), parcelSize, f);
    Utils::FileClose(f);

    Network::SendDclPath(drawCmdListFilename);
    Network::SendMessage("Saved locally");
    RSSystemProperties::SetInstantRecording(0);
}

Drawing::Canvas* RSCaptureRecorder::TryInstantCaptureSKP(float width, float height)
{
    Network::SendMessage("Starting .skp capturing.");
    recordingSkpCanvas_ = std::make_shared<Drawing::Canvas>(width, height);
    skRecorder_ = std::make_unique<SkPictureRecorder>();
    SkCanvas* skiaCanvas = skRecorder_->beginRecording(width, height);
    if (skiaCanvas == nullptr) {
        return nullptr;
    }
    recordingSkpCanvas_->GetImpl<Drawing::SkiaCanvas>()->ImportSkCanvas(skiaCanvas);
    return recordingSkpCanvas_.get();
}

void RSCaptureRecorder::EndInstantCaptureSKP()
{
    if (skRecorder_ == nullptr) {
        RSSystemProperties::SetInstantRecording(0);
        return;
    }
    InvalidateDrawingCanvasNodeId();
    picture_ = skRecorder_->finishRecordingAsPicture();
    Network::SendMessage("Finishing .skp capturing.");
    if ((picture_ == nullptr) || (picture_->approximateOpCount() <= 0)) {
        Network::SendMessage("Empty, nothing to record to .skp");
        ResetRecording();
        return;
    }
    Network::SendMessage("OpCount: " + std::to_string(picture_->approximateOpCount()));
    SkSerialProcs procs;
    procs.fTypefaceProc = [](SkTypeface* tf, void* ctx) {
        return tf->serialize(SkTypeface::SerializeBehavior::kDoIncludeData);
    };
    auto data = picture_->serialize(&procs);
    if (data && (data->size() > 0)) {
        if (profilerEnabled_) {
            Network::SendSkp(data->data(), data->size());
        } else {
            const std::string defaultSavingPath =
                "/data/service/el0/render_service/capture_" + GenerateTimestamp() + ".skp";
            FILE* skpFile = Utils::FileOpen(defaultSavingPath, "wbe");
            if (Utils::IsFileValid(skpFile)) {
                Utils::FileWrite(skpFile, data->data(), data->size());
                Utils::FileClose(skpFile);
            }
        }
    }
    ResetRecording();
}

Drawing::Canvas* RSCaptureRecorder::TryCaptureMSKP(float width, float height)
{
    if (!isMskpActive_) {
        Network::SendMessage("Starting .mskp capturing.");
        InitMSKP();
    }
    mskpIdxCurrent_ = mskpIdxNext_;
    recordingSkpCanvas_ = std::make_shared<Drawing::Canvas>(width, height);
    SkCanvas* skiaCanvas = multiPic_->beginPage(width, height);
    Network::SendMessage("Begin .mskp page: " + std::to_string(mskpIdxCurrent_));
    if (skiaCanvas == nullptr) {
        return nullptr;
    }
    recordingSkpCanvas_->GetImpl<Drawing::SkiaCanvas>()->ImportSkCanvas(skiaCanvas);
    isPageActive_ = true;
    if (mskpIdxCurrent_ >= mskpMaxLocal_ - 1) {
        mskpIdxCurrent_ = mskpIdxNext_ = -1;
    }
    return recordingSkpCanvas_.get();
}

void RSCaptureRecorder::EndCaptureMSKP()
{
    if (isPageActive_) {
        Network::SendMessage("Close .mskp page: " + std::to_string(mskpIdxCurrent_));
        multiPic_->endPage();
    }
    isPageActive_ = false;

    if ((!*IS_MSKP && (mskpFramenumberLocal_ == 0)) || (mskpIdxNext_ == -1)) {
        Network::SendMessage("Finishing / Serializing .mskp capturing");
        RSSystemProperties::SetInstantRecording(0);
        // setting to default
        mskpMaxLocal_ = 0;
        mskpIdxCurrent_ = -1;
        mskpIdxNext_ = -1;
        isMskpActive_ = false;

        // reset mskp framenumber sys var in case it's local recording
        RSSystemProperties::SetRecordingFramenumber(0);
        mskpFramenumberLocal_ = 0;

        std::thread thread([this]() mutable {
            SkFILEWStream* stream = this->openMultiPicStream_.release();
            Network::SendMessage("MSKP serialization started.");
            this->multiPic_->close();
            Network::SendMessage("MSKP Serialization done.");
            delete stream;
            Network::SendMskpPath(*MSKP_PATH);
        });
        thread.detach();
    }
}

void RSCaptureRecorder::ResetRecording()
{
    recordingSkpCanvas_.reset();
    skRecorder_.reset();
    RSSystemProperties::SetInstantRecording(0);
}

std::string RSCaptureRecorder::GenerateTimestamp()
{
    const auto currenTimePoint { system_clock::now() };
    const auto currentTime { system_clock::to_time_t(currenTimePoint) };
    const auto currentLocaltime { *std::localtime(&currentTime) };
    const auto currentTimeSinceEpoch { currenTimePoint.time_since_epoch() };
    const auto currentMilliseconds { duration_cast<milliseconds>(currentTimeSinceEpoch).count() % 1000 };

    const auto precision = 3;
    std::ostringstream stream;
    stream << std::put_time(&currentLocaltime, "%Y.%m.%d_%H.%M.%S") << "." << std::setw(precision)
           << std::setfill('0') << currentMilliseconds;
    return stream.str();
}
} // namespace OHOS::Rosen