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

 #include <cstdlib>
 #include <cstdint>
 #include <algorithm>
 #include <cstdio>
 #include <ctime>
 #include <iostream>
 #include <string>
 #include <securec.h>
 #include <sys/stat.h>
 #include <sys/time.h>
 
 #include "accesstoken_kit.h"
 #include "common/rs_common_def.h"
 #include "future.h"
 #include "nativetoken_kit.h"
 #include "png.h"
 #include "pixel_map.h"
 #include "token_setproc.h"
 #include "transaction/rs_interfaces.h"
 #include "transaction/rs_render_service_client.h"
 
 using namespace OHOS;
 using namespace OHOS::Rosen;
 using namespace std;
 
 const std::string SNAPSHOT_PATH = "/data/local/tmp/displaycapture";
 const std::string SNAPSHOT_SUFFIX = ".png";
 constexpr int MAX_TIME_STR_LEN = 40;
 constexpr int YEAR_SINCE = 1900;
 
 using WriteToPngParam = struct {
     uint32_t width;
     uint32_t height;
     uint32_t stride;
     uint32_t bitDepth;
     const uint8_t *data;
 };
 
 class SurfaceCaptureFuture : public OHOS::Rosen::SurfaceCaptureCallback, public Future<std::shared_ptr<Media::PixelMap>> {
 public:
     SurfaceCaptureFuture() = default;
     ~SurfaceCaptureFuture() {};
     void OnSurfaceCapture(std::shared_ptr<Media::PixelMap> pixelmap) override
     {
         hdrPixelMap_ = nullptr;
         FutureCall(pixelmap);
     }
 
     void OnSurfaceCaptureHDR(std::shared_ptr<Media::PixelMap> pixelmap,
         std::shared_ptr<Media::PixelMap> hdrPixelmap) override
     {
         std::unique_lock <std::mutex> lock(mutex_);
         if (!flag_) {
             pixelMap_ = pixelmap;
             hdrPixelMap_ = hdrPixelmap;
             flag_ = true;
         }
         conditionVariable_.notify_one();
     }
  
     std::vector<std::shared_ptr<Media::PixelMap>> GetHDRResult(long timeOut)
     {
         std::unique_lock <std::mutex> lock(mutex_);
         if (!conditionVariable_.wait_for(lock, std::chrono::milliseconds(timeOut), [this] { return IsReady(); })) {
             std::cout << "wait for %{public}ld, timeout: " << timeOut << std::endl;
         }
         return { pixelMap_, hdrPixelMap_ };
     }
 
 protected:
     void Call(std::shared_ptr<Media::PixelMap> pixelmap) override
     {
         if (!flag_) {
             pixelMap_ = pixelmap;
             flag_ = true;
         }
     }
     bool IsReady() override
     {
         return flag_;
     }
     std::shared_ptr<Media::PixelMap> FetchResult() override
     {
         return pixelMap_ == nullptr ? hdrPixelMap_ : pixelMap_;
     }
 private:
     bool flag_ = false;
     std::shared_ptr<Media::PixelMap> pixelMap_ = nullptr;
     std::shared_ptr<Media::PixelMap> hdrPixelMap_ = nullptr;
 };
 
 void InitNativeTokenInfo()
 {
     uint64_t tokenId;
     const char *perms[2];
     perms[0] = "ohos.permission.CAPTURE_SCREEN";
     perms[1] = "ohos.permission.CAPTURE_SCREEN_ALL";
     NativeTokenInfoParams infoInstance = {
         .dcapsNum = 0,
         .permsNum = 1,
         .aclsNum = 0,
         .dcaps = NULL,
         .perms = perms,
         .acls = NULL,
         .processName = "capture_display_",
         .aplStr = "system_basic",
     };
     tokenId = GetAccessTokenId(&infoInstance);
     SetSelfTokenID(tokenId);
     Security::AccessToken::AccessTokenKit::ReloadNativeTokenInfo();
 }
 
 std::string GenerateFileName()
 {
     // create dir if not exists
     if (access(SNAPSHOT_PATH.c_str(), F_OK) == -1) {
         if (mkdir(SNAPSHOT_PATH.c_str(), (S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH)) != 0) {
             std::cout << "Error: create directory " << SNAPSHOT_PATH << " failed" << std::endl;
             return "";
         }
     }
     timeval tv;
     std::string fileName = SNAPSHOT_PATH + "/capture_";
     if (gettimeofday(&tv, nullptr) == 0) {
         struct tm *tmVal = localtime(&tv.tv_sec);
         if (tmVal != nullptr) {
             char timeStr[MAX_TIME_STR_LEN] = { 0 };
             snprintf_s(timeStr, sizeof(timeStr), sizeof(timeStr) - 1,
                 "%04d-%02d-%02d_%02d-%02d-%02d",
                 tmVal->tm_year + YEAR_SINCE, tmVal->tm_mon + 1, tmVal->tm_mday,
                 tmVal->tm_hour, tmVal->tm_min, tmVal->tm_sec);
             fileName += timeStr;
         }
     }
     fileName += SNAPSHOT_SUFFIX;
     return fileName;
 }
 
 bool WriteToPng(std::shared_ptr<Media::PixelMap> pixelMap, std::string fileName)
 {
     if (pixelMap == nullptr) {
         std::cout << "WriteToPng::pixelMap is nullptr" << std::endl;
         return false;
     }
     WriteToPngParam param;
     param.width = static_cast<uint32_t>(pixelMap->GetWidth());
     param.height = static_cast<uint32_t>(pixelMap->GetHeight());
     param.data = pixelMap->GetPixels();
     param.stride = static_cast<uint32_t>(pixelMap->GetRowStride());
     param.bitDepth = 8; //Detail::BITMAP_DEPTH;
 
     png_structp pngStruct = png_create_write_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
     if (pngStruct == nullptr) {
         return false;
     }
     png_infop pngInfo = png_create_info_struct(pngStruct);
     if (pngInfo == nullptr) {
         png_destroy_write_struct(&pngStruct, nullptr);
         return false;
     }
 
     FILE *fp = fopen(fileName.c_str(), "wb");
     if (fp == nullptr) {
         png_destroy_write_struct(&pngStruct, &pngInfo);
         return false;
     }
     png_init_io(pngStruct, fp);
 
     // set png header
     png_set_IHDR(pngStruct, pngInfo,
         param.width, param.height,
         param.bitDepth,
         PNG_COLOR_TYPE_RGBA,
         PNG_INTERLACE_NONE,
         PNG_COMPRESSION_TYPE_BASE,
         PNG_FILTER_TYPE_BASE);
     png_set_packing(pngStruct); // set packing info
     png_write_info(pngStruct, pngInfo); // write to header
 
     for (uint32_t i = 0; i < param.height; i++) {
         png_write_row(pngStruct, param.data + (i * param.stride));
     }
     png_write_end(pngStruct, pngInfo);
 
     // free
     png_destroy_write_struct(&pngStruct, &pngInfo);
     int ret = fclose(fp);
     return ret == 0;
 }
 
 int main(int argc, const char *argv[])
 {
     InitNativeTokenInfo();
 
     uint64_t displayNodeId = 0;
     bool checkDrmAndSurfaceLock = true;
     if (argc == 3) {
         std::string displayNodeIdStr = argv[1];
         displayNodeId = std::stoull(displayNodeIdStr);
         std::string checkDrmAndSurfaceLockStr = argv[2];
         std::transform(checkDrmAndSurfaceLockStr.begin(), checkDrmAndSurfaceLockStr.end(),
             checkDrmAndSurfaceLockStr.begin(), ::tolower);
         if (checkDrmAndSurfaceLockStr == "false") {
             checkDrmAndSurfaceLock = false;
         }
     } else {
         std::cout << "Please input displayNode id: ";
         std::cin >> displayNodeId;
         std::cout << "Please input checkDrmAndSurfaceLock(1: check, 0: uncheck): ";
         std::cin >> checkDrmAndSurfaceLock;
     }
 
     std::shared_ptr<SurfaceCaptureFuture> callback = std::make_shared<SurfaceCaptureFuture>();
     RSSurfaceCaptureConfig captureConfig;
     auto client = std::make_unique<RSRenderServiceClient>();
     if (client == nullptr) {
         std::cout << "init RSRenderServiceClient failed" << std::endl;
         return 0;
     }
     std::cout << "take surface capture with all windows, display node: " << displayNodeId <<
         ", checkDrmAndSurfaceLock: " << checkDrmAndSurfaceLock << std::endl;
     bool ret = client->TakeSurfaceCaptureWithAllWindows(displayNodeId, callback, captureConfig, checkDrmAndSurfaceLock);
     if (!ret) {
         std::cout << "Error: call TakeSurfaceCaptureWithAllWindows failed" << std::endl;
         return 0;
     }
     std::shared_ptr<Media::PixelMap> pixelMap = callback->GetResult(2000);
     if (pixelMap) {
         std::string fileName = GenerateFileName();
         WriteToPng(pixelMap, fileName);
         std::cout << "Success: take capture with all windows successfully, file saved: " << fileName << std::endl;
     } else {
         std::cout << "Error: pixelmap is nullptr" << std::endl;
     }
     return 0;
 }
 