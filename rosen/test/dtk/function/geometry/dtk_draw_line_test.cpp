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

#include "../../dtk_test_ext.h"

/*
测试类：
测试接口：drawline
测试内容：对接口入参point坐标进行参数组合，通过drawline接口将线段绘制在画布上。
*/

namespace OHOS {
namespace Rosen {

DEF_DTK(drawline, TestLevel::L0, 0)
{
    Drawing::Brush brush;
    brush.SetColor(Drawing::Color::COLOR_BLUE);
    playbackCanvas_->AttachBrush(brush);
    auto p1 = Drawing::Point(0, 0);
    auto p2 = Drawing::Point(500, 500);
    playbackCanvas_->DrawLine(p1, p2);
    playbackCanvas_->Detach(brush);
}
} // namespace Rosen
} // namespace OHOS