/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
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

import drawing from '@ohos.graphics.drawing';
function main() {
    console.log("Test drawing start");

    console.log("Test brush");
    let brush : drawing.Brush = new drawing.Brush();
    brush.setBlendMode(drawing.BlendMode.CLEAR)
    brush.reset()
    let brush2 : drawing.Brush = new drawing.Brush(brush);
    brush2.setBlendMode(drawing.BlendMode.CLEAR)
    brush.2reset()

    console.log("Test ColorFilter");
    let colorFilter1 = drawing.ColorFilter.createBlendModeColorFilter(0x85957, drawing.BlendMode.CLEAR)
    brush.setColorFilter(colorFilter1)

    let color : common2D.Color = {255, 255, 255, 255}
    let colorFilter2 = drawing.ColorFilter.createBlendModeColorFilter(color, drawing.BlendMode.CLEAR)
    brush2.setColorFilter(colorFilter2)

    console.log("Test drawing end");
}