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
import { TestBase, StyleType } from '../../pages/testbase';
import { N, OHRandom } from '../../utils/OHRandom';

const TAG = '[BezierBench]';

function pathFunc(path: drawing.Path, i: number, width: number, height: number) {

  let rand: OHRandom = new OHRandom();

  let rect: common2D.Rect = {
    left: OHRandom.GetRandomNum(0, width),
    right: OHRandom.GetRandomNum(0, width),
    top: OHRandom.GetRandomNum(0, height),
    bottom: OHRandom.GetRandomNum(0, height)
  }
  let pathDirection: drawing.PathDirection = i % (drawing.PathDirection.COUNTER_CLOCKWISE + 1);
  path.moveTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  path.lineTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  path.arcTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height),
    OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height),
    OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  path.quadTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height),
    OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  path.conicTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width),
    OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, height));
  path.cubicTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width),
    OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  path.rQuadTo(i, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height),
    OHRandom.GetRandomNum(0, width));
  path.rConicTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width),
    OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width));
  path.rCubicTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width),
    OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  let points: Array<common2D.Point> = new Array;
  path.addPolygon(points, i % 2 == 0);
  points.push({ x: OHRandom.GetRandomNum(0, width), y: OHRandom.GetRandomNum(0, width) });
  path.addPolygon(points, i % 2 == 0);
  let pathOp: drawing.PathOp = i % (drawing.PathOp.REVERSE_DIFFERENCE + 1);
  path.op(path, pathOp);
  path.addArc(rect, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  path.addCircle(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width));
  path.addCircle(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width),
    pathDirection);
  path.addOval(rect, OHRandom.GetRandomNum(0, width));
  path.addOval(rect, OHRandom.GetRandomNum(0, width), pathDirection);
  path.addRect(rect);
  path.addRect(rect, pathDirection);
  let roundRect: drawing.RoundRect =
    new drawing.RoundRect(rect, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));

  path.addRoundRect(roundRect);
  path.addRoundRect(roundRect, pathDirection);
  let path2 = new drawing.Path();
  path.lineTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  path.addPath(path2);
  let matrix = new drawing.Matrix();
  matrix.setScale(1, 2, 1, 1);
  path.addPath(path2, matrix);
  path.transform(matrix);
  path.contains(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  path.setFillType(i % (drawing.PathFillType.INVERSE_EVEN_ODD + 1));
  path.getBounds();
  path.close();
  let path3 = path.offset(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  path.reset();
  //2 i%2 == 0 mean is forceClosed
  let forceClosed = i % 2 == 0;
  path.getLength(forceClosed);
  try {
    let point1: common2D.Point = { x: 1, y: 2 };
    path3.getPositionAndTangent(forceClosed, 0,
      point1,
      { x: OHRandom.GetRandomNum(0, width), y: OHRandom.GetRandomNum(0, height) });
  } catch (error) {
    console.log("currentError" + error);
  }

  path.isClosed();
  try {
    path.getMatrix(forceClosed, OHRandom.GetRandomNum(0, width), matrix,
      drawing.PathMeasureMatrixFlags.GET_POSITION_MATRIX);
  } catch (error) {
    console.log("currentError" + error);
  }
  let svgStr: string = "M150 100 L75 300 L225 300 Z";
  path.buildFromSvgString(svgStr);
}

function pathRandFunc(path: drawing.Path, i: number, width: number, height: number, randNumber: number) {
  console.log("PathNewInvokeOther testIndex render" + randNumber)
  let rect: common2D.Rect = {
    left: OHRandom.GetRandomNum(0, width),
    right: OHRandom.GetRandomNum(0, width),
    top: OHRandom.GetRandomNum(0, height),
    bottom: OHRandom.GetRandomNum(0, height)
  }
  let pathDirection: drawing.PathDirection = i % (drawing.PathDirection.COUNTER_CLOCKWISE + 1);
  switch (randNumber) {
    case 0: {
      let svgStr: string = "M150 100 L75 300 L225 300 Z";
      path.buildFromSvgString(svgStr);
      break;
    }
    case 1: {
      path.moveTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 2: {
      path.lineTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 3: {
      path.arcTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height),
        OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height),
        OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 4: {
      path.quadTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height),
        OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 5: {
      path.conicTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width),
        OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 6: {
      path.cubicTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width),
        OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 7: {
      path.rQuadTo(i, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height),
        OHRandom.GetRandomNum(0, width));
      break;
    }
    case 8: {
      path.rConicTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width),
        OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width));
      break;
    }
    case 9: {
      path.rCubicTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width),
        OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 10: {
      let points: Array<common2D.Point> = new Array;
      path.addPolygon(points, i % 2 == 0);
      points.push({ x: OHRandom.GetRandomNum(0, width), y: OHRandom.GetRandomNum(0, width) });
      path.addPolygon(points, i % 2 == 0);
      break;
    }
    case 11: {
      let pathOp: drawing.PathOp = i % (drawing.PathOp.REVERSE_DIFFERENCE + 1);
      path.op(path, pathOp);
      break;
    }
    case 12: {

      path.addArc(rect, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 13: {

      path.addCircle(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height),
        OHRandom.GetRandomNum(0, width));
      path.addCircle(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width),
        pathDirection);
      path.addOval(rect, OHRandom.GetRandomNum(0, width));
      path.addOval(rect, OHRandom.GetRandomNum(0, width), pathDirection);
      break;
    }
    case 14: {
      path.addRect(rect);
      path.addRect(rect, pathDirection);
      break;
    }
    case 15: {
      let roundRect: drawing.RoundRect =
        new drawing.RoundRect(rect, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));

      path.addRoundRect(roundRect);
      path.addRoundRect(roundRect, pathDirection);
      break;
    }
    case 16: {
      let path2 = new drawing.Path();
      path2.lineTo(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      path.addPath(path2);
      break;
    }
    case 17: {
      let path2 = new drawing.Path();
      let matrix = new drawing.Matrix();
      matrix.setScale(1, 2, 1, 1);
      path.addPath(path2, matrix);
      break;
    }
    case 18: {
      let matrix = new drawing.Matrix();
      matrix.setScale(1, 2, 1, 1);
      path.transform(matrix);
      break;
    }
    case 19: {
      path.contains(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 20: {
      path.setFillType(i % (drawing.PathFillType.INVERSE_EVEN_ODD + 1));
      break;
    }
    case 21: {
      path.getBounds();
      break;
    }
    case 22: {
      path.close();
      break;
    }
    case 23: {
      path.offset(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 24: {
      path.reset();
      break;
    }
    case 25: {
      //2 i%2 == 0 mean is forceClosed
      let forceClosed = i % 2 == 0;
      path.getLength(forceClosed);
      break;
    }
    case 26: {
      try {
        let forceClosed = i % 2 == 0;
        let point1: common2D.Point = { x: 1, y: 2 };
        path.getPositionAndTangent(forceClosed, 0,
          point1,
          { x: OHRandom.GetRandomNum(0, width), y: OHRandom.GetRandomNum(0, height) });
      } catch (error) {
        console.log("currentError" + error);
      }
      break;
    }
    case 27: {
      path.isClosed();
      break;
    }
    case 28: {
      try {
        let forceClosed = i % 2 == 0;
        let matrix = new drawing.Matrix();
        matrix.setScale(1, 2, 1, 1);
        path.getMatrix(forceClosed, OHRandom.GetRandomNum(0, width), matrix,
          drawing.PathMeasureMatrixFlags.GET_POSITION_MATRIX);
      } catch (error) {
        console.log("currentError" + error);
      }
      break;
    }
  }
}

//,Path new-置空循环
export class PathNew extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    for (let i = 0; i < this.testCount_; i++) {
      console.log("PathNew testIndex" + i)
      let path = new drawing.Path();
    }
  }
}

//Path new-相关接口全调用-置空循环
export class PathInvoke extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    console.log("PathInvoke")

    let pen = new drawing.Pen();
    canvas.attachPen(pen);

    for (let i = 0; i < this.testCount_; i++) {
      let path = new drawing.Path();
      console.log("PathInvoke testIndex" + i)
      pathFunc(path, i, this.width_, this.height_);
      canvas.drawPath(path);
    }
  }
}

//Path相关操作接口随机循环调用
export class PathRandInvoke extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    console.log("PathRandInvoke")

    let pen = new drawing.Pen();
    canvas.attachPen(pen);

    let path = new drawing.Path();
    const funcCount = 28;
    for (let i = 0; i < this.testCount_; i++) {
      console.log("PathRandInvoke testIndex" + i)
      pathRandFunc(path, i, this.width_, this.height_, OHRandom.GetRandomNum(0, funcCount));
      canvas.drawPath(path);
    }

  }
}