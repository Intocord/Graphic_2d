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

import drawing from "@ohos.graphics.drawing";
import { TestBase } from '../../pages/testbase';
import { OHRandom } from '../../utils/OHRandom';
import { common2D } from '@kit.ArkGraphics2D';

const TAG = '[BezierBench]';

//createBlendModeColorFilter-置空循环
export class CreateBlendModeColorFilter extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    const pen = new drawing.Pen();
    const path = new drawing.Path();
    let color: common2D.Color = { alpha: 233, red: 159, green: 254, blue: 52 };
    pen.setColor(color);
    pen.setStrokeWidth(OHRandom.GetRandomNum(1, 50));
    for (let i = 0; i < this.testCount_; i++) {
      console.log("CreateBlendModeColorFilter testIndex" + i)
      let colorFilter = drawing.ColorFilter.createBlendModeColorFilter(0x66FFFF00, i % (drawing.BlendMode.SRC + 1));
      pen.setColorFilter(colorFilter);
    }
    canvas.attachPen(pen);
    path.moveTo(200, 200);
    path.lineTo(400, 400);
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

//createComposeColorFilter-置空循环
export class CreateComposeColorFilter extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    const pen = new drawing.Pen();
    const path = new drawing.Path();
    let color: common2D.Color = { alpha: 233, red: 159, green: 254, blue: 52 };
    pen.setColor(color);
    pen.setStrokeWidth(OHRandom.GetRandomNum(1, 50));
    for (let i = 0; i < this.testCount_; i++) {
      console.log("CreateComposeColorFilter testIndex" + i)
      let colorFilter1 = drawing.ColorFilter.createBlendModeColorFilter(0xFFFFFF00, i % (drawing.BlendMode.SRC + 1));
      let colorFilter2 = drawing.ColorFilter.createBlendModeColorFilter(0xFF00FF00, i % (drawing.BlendMode.DST + 1));
      //let colorFilter1 = drawing.ColorFilter.createBlendModeColorFilter(4294901760, i % (drawing.BlendMode.SRC + 1));
      //let colorFilter2 = drawing.ColorFilter.createBlendModeColorFilter(4294901760, i % (drawing.BlendMode.DST + 1));
      //const colors = { alpha: 255, red: 0, green: 255, blue: 0 };
      //let colorFilter1 = drawing.ColorFilter.createBlendModeColorFilter(colors, i % (drawing.BlendMode.SRC + 1));
      //let colorFilter2 = drawing.ColorFilter.createBlendModeColorFilter(colors, i % (drawing.BlendMode.DST + 1));
      let colorFilter = drawing.ColorFilter.createComposeColorFilter(colorFilter1, colorFilter2);
      pen.setColorFilter(colorFilter);
    }
    canvas.attachPen(pen);
    path.moveTo(200, 200);
    path.lineTo(400, 400);
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

//createLinearToSRGBGamma-置空循环
export class CreateLinearToSRGBGamma extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    const pen = new drawing.Pen();
    const path = new drawing.Path();
    let color: common2D.Color = { alpha: 233, red: 159, green: 254, blue: 52 };
    pen.setColor(color);
    pen.setStrokeWidth(OHRandom.GetRandomNum(1, 50));
    for (let i = 0; i < this.testCount_; i++) {
      console.log("CreateLinearToSRGBGamma testIndex" + i)
      let colorFilter = drawing.ColorFilter.createLinearToSRGBGamma();
      pen.setColorFilter(colorFilter);
    }
    canvas.attachPen(pen);
    path.moveTo(200, 200);
    path.lineTo(400, 400);
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

//createSRGBGammaToLinear-置空循环
export class CreateSRGBGammaToLinear extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    const pen = new drawing.Pen();
    const path = new drawing.Path();
    let color: common2D.Color = { alpha: 233, red: 159, green: 254, blue: 52 };
    pen.setColor(color);
    pen.setStrokeWidth(OHRandom.GetRandomNum(1, 50));
    for (let i = 0; i < this.testCount_; i++) {
      console.log("CreateSRGBGammaToLinear testIndex" + i)
      let colorFilter = drawing.ColorFilter.createSRGBGammaToLinear();
      pen.setColorFilter(colorFilter);
    }
    canvas.attachPen(pen);
    path.moveTo(200, 200);
    path.lineTo(400, 400);
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

//createLumaColorFilter-置空循环
export class CreateLumaColorFilter extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    const pen = new drawing.Pen();
    const path = new drawing.Path();
    let color: common2D.Color = { alpha: 233, red: 159, green: 254, blue: 52 };
    pen.setColor(color);
    pen.setStrokeWidth(OHRandom.GetRandomNum(1, 50));
    for (let i = 0; i < this.testCount_; i++) {
      console.log("CreateLumaColorFilter testIndex" + i)
      let colorFilter = drawing.ColorFilter.createLumaColorFilter();
      pen.setColorFilter(colorFilter);
    }
    canvas.attachPen(pen);
    path.moveTo(200, 200);
    path.lineTo(400, 400);
    canvas.drawPath(path);
    canvas.detachPen();
  }
}
