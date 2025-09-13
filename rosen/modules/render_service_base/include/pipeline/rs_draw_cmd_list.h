/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#ifndef RENDER_SERVICE_CLIENT_CORE_PIPELINE_RS_DRAW_CMD_LIST_H
#define RENDER_SERVICE_CLIENT_CORE_PIPELINE_RS_DRAW_CMD_LIST_H

#include "recording/draw_cmd_list.h"

#include "draw/canvas.h"
#include "utils/rect.h"

namespace OHOS {
namespace Rosen {
namespace Drawing {
class DrawCmdList;
class Canvas;
RSB_EXPORT DrawCmdListPtr operator+(const DrawCmdListPtr& lhs, const DrawCmdListPtr& rhs);
RSB_EXPORT DrawCmdListPtr operator-(const DrawCmdListPtr& lhs, const DrawCmdListPtr& rhs);
RSB_EXPORT DrawCmdListPtr operator*(const DrawCmdListPtr& lhs, float rhs);
RSB_EXPORT bool operator==(const DrawCmdListPtr& lhs, const DrawCmdListPtr& rhs);
} // namespace Drawing

class RSB_EXPORT RSDrawCmdList : public Drawing::DrawCmdList {
public:
    /**
     * @brief   Creates a RSDrawCmdList
     */
    RSDrawCmdList(
        const std::shared_ptr<Drawing::DrawCmdList> startValue, const std::shared_ptr<Drawing::DrawCmdList> endValue);
    /**
     * @brief   Destroy a RSDrawCmdList
     */
    ~RSDrawCmdList() override = default;

    /**
     * @brief   Gets cmd list type.
     * @return  Returns RS_DRAW_CMD_LIST
     */
    uint32_t GetType() const override
    {
        return Type::RS_DRAW_CMD_LIST;
    }

    bool IsEmpty() const override;

    void Estimate(float fraction);

    /**
     * @brief  Gets the width of the RSDrawCmdList.
     */
    int32_t GetWidth() const override;

    /**
     * @brief  Gets the height of the RSDrawCmdList.
     */
    int32_t GetHeight() const override;

    void Playback(Drawing::Canvas& canvas, const Drawing::Rect* rect = nullptr) override;

    std::string ToString() const;

private:
    float fraction_;
    std::shared_ptr<Drawing::DrawCmdList> startValue_;
    std::shared_ptr<Drawing::DrawCmdList> endValue_;
};
using RSDrawCmdListPtr = std::shared_ptr<RSDrawCmdList>;
} // namespace Rosen
} // namespace OHOS
#endif // RENDER_SERVICE_CLIENT_CORE_PIPELINE_RS_DRAW_CMD_LIST_H
