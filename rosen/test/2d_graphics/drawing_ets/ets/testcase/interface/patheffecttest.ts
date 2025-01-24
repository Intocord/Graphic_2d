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
import common2D from '@ohos.graphics.common2D';
import { TestBase, TestFunctionStyleType } from '../../pages/testbase';
import { OHRandom } from '../../utils/OHRandom';

const TAG = '[BezierBench]';

export class FunctionPathEffectCreateComposePathEffect extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    canvas.attachPen(pen);
    pen.setAntiAlias(true);
    let radius = 100;
    let pathEffect1: drawing.PathEffect = drawing.PathEffect.createCornerPathEffect(radius);
    let pathEffect2: drawing.PathEffect = drawing.PathEffect.createDiscretePathEffect(100, -50, 0);
    console.log('pathEffect2 = ' + pathEffect2);
    if (pathEffect2 == undefined) {
      console.log('pathEffect2 is undefined');
    }
    let pathEffect3: drawing.PathEffect = drawing.PathEffect.createComposePathEffect(pathEffect1, pathEffect2);
    pen.setPathEffect(pathEffect3);
    canvas.attachPen(pen);
    let rect: common2D.Rect = { left: 100, top: 100, right: 400, bottom: 400 };
    canvas.drawRect(rect);
    canvas.detachPen();
  }
}

export class FunctionPathEffectCreateSumPathEffect extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {

    let pen = new drawing.Pen();
    const penColor: common2D.Color = { alpha: 255, red: 255, green: 0, blue: 0 }
    pen.setColor(penColor);
    pen.setStrokeWidth(10);
    canvas.attachPen(pen);
    pen.setAntiAlias(true);

    const path = new drawing.Path();
    path.moveTo(150, 100);
    path.lineTo(150, 300);
    let rect: common2D.Rect = { left: 100, top: 100, right: 140, bottom: 140 };
    path.addRect(rect, drawing.PathDirection.CLOCKWISE);
    let pathEffect1: drawing.PathEffect = drawing.PathEffect.createPathDashEffect(path, 20, 30, drawing.PathDashStyle.TRANSLATE);
    let pathEffect2: drawing.PathEffect = drawing.PathEffect.createPathDashEffect(path, 30, 80, drawing.PathDashStyle.MORPH);
    let pathEffect3: drawing.PathEffect = drawing.PathEffect.createSumPathEffect(pathEffect1, pathEffect2);
    pen.setPathEffect(pathEffect3);

    canvas.attachPen(pen);
    canvas.drawPath(path);
    canvas.detachPen();
  }
}
