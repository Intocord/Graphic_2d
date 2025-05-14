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

#ifndef RS_GRAPHIC_TEST_PROFILER_H
#define RS_GRAPHIC_TEST_PROFILER_H

#include "common/rs_color.h"
#include "common/rs_rect.h"
#include "rs_graphic_rootnode.h"
#include "rs_graphic_test_ext.h"
#include "ui/rs_canvas_node.h"
#include "ui/rs_surface_node.h"

namespace OHOS {
namespace Rosen {
class RSGraphicRootNode;
class RSGraphicTestProfiler {
public:
    int RunStaticProfilerTest(const std::string& path);
private:
    std::shared_ptr<RSGraphicRootNode> GetRootNode() const;
    void StaticTestSetUp();
    void LoadStaticProfilerFile(const std::string& filePath);
    void TestCaseCapture(const std::string& filePath, bool isScreenshot);
    std::string GetImageSavePath();
private:
    std::string rootPath_ = "";
};
} // namespace Rosen
} // namespace OHOS

#endif // RS_GRAPHIC_TEST_PROFILER_H
