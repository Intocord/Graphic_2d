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
import common2D from "@ohos.graphics.common2D";
import { OHRandom } from '../../utils/OHRandom';
import { TestBase, TestFunctionStyleType, StyleType } from '../../pages/testbase';

const TAG = '[BezierBench]';

function displayTestResult(canvas: drawing.Canvas, isPassed : Boolean) {
  let testResult : string = isPassed ? "PASSED" : "FAILED. Please check the console logs";
  let font : drawing.Font = new drawing.Font();
  font.setSize(50);
  let blob : drawing.TextBlob = drawing.TextBlob.makeFromString(testResult, font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
  canvas.drawTextBlob(blob, 10, 100);
}

function checkMatrix(actualMatrix : drawing.Matrix, expectedValues: Array<number>): boolean {
  // returns FALSE if matrix has unexpected element value
  let failure: boolean = false;
  let fractionDigits: number = 5;
  for (let i = 0; i < expectedValues.length; i++) {
    if (actualMatrix.getValue(i).toFixed(fractionDigits) != expectedValues[i].toFixed(fractionDigits) ) {
      failure = true;
      console.log(TAG, "The matrix[" + i + "] is incorrect (actual: " + actualMatrix.getValue(i)
        + ", expected: " + expectedValues[i] + ")");
    }
  }
  return !failure;
}

export class MatrixGetValue extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let expectedValues: Array<number> = [1, 0, 0, 0, 1, 0, 0, 0, 1];
    let matrix = new drawing.Matrix();

    let failure: boolean = false;
    for (let i = 0; i < expectedValues.length; i++) {
      if (matrix.getValue(i) != expectedValues[i]) {
        failure = true;
        console.log(TAG, "The matrix[" + i + "] is incorrect (actual: " + matrix.getValue(i)
          + ", expected: " + expectedValues[i] + ")");
      }
    }
    displayTestResult(canvas, !failure);
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < this.testCount_; i++) {
      matrix.getValue(0);
    }
    displayTestResult(canvas, true);
  }
}

export class MatrixGetAll extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let failure: boolean = false;
    let matrix = new drawing.Matrix();
    let expectedValues: Array<number> = [1, 0, 0, 0, 1, 0, 0, 0, 1];

    let actualValues = matrix.getAll();
    if (actualValues.length != expectedValues.length) {
      failure = true;
      console.log(TAG, "The length of returned array is incorrect (actual: " + actualValues.length
        + ", expected: " + expectedValues.length  + ")");
    } else {
      for (let i = 0; i < actualValues.length; i++) {
        if (actualValues[i] != expectedValues[i]) {
          failure = true;
          console.log(TAG, "The matrix[" + i + "] is incorrect (actual: " + actualValues[i]
            + ", expected: " + expectedValues[i] + ")");
        }
      }
    }
    displayTestResult(canvas, !failure);
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < this.testCount_; i++) {
      let matrixBuffer = matrix.getAll();
    }
    displayTestResult(canvas, true);
  }
}

export class MatrixPostRotate extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    let degree: number = 2;
    let px: number = 3;
    let py: number = 4;
    matrix.postRotate(degree, px, py);

    let c = Math.cos(degree * Math.PI / 180);
    let s = Math.sin(degree * Math.PI / 180);
    let dx = s * py + (1 - c) * px;
    let dy = -s * px + (1 - c) * py;
    let expectedValues: Array<number> = [c, -s, dx, s, c, dy, 0, 0, 1];

    displayTestResult(canvas, checkMatrix(matrix, expectedValues));
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < this.testCount_; i++) {
      matrix.postRotate(2, 3, 4);
    }
    displayTestResult(canvas, true);
  }
}

export class MatrixPostTranslate extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    let dx: number = 3;
    let dy: number = 4;
    matrix.postTranslate(dx, dy);

    let expectedValues: Array<number> = [1, 0, dx, 0, 1, dy, 0, 0, 1];
    displayTestResult(canvas, checkMatrix(matrix, expectedValues));
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < this.testCount_; i++) {
      matrix.postTranslate(3, 4);
    }
    displayTestResult(canvas, true);
  }
}

export class MatrixReset extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let expectedValues: Array<number> = [1, 0, 0, 0, 1, 0, 0, 0, 1];
    let matrix = new drawing.Matrix();
    matrix.postRotate(2, 3, 4);
    matrix.reset();
    displayTestResult(canvas, checkMatrix(matrix, expectedValues));
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < this.testCount_; i++) {
      matrix.reset();
    }
    displayTestResult(canvas, true);
  }
}

export class MatrixSetPolyToPoly extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let srcPoints: Array<common2D.Point> = [ { x: 200, y: 20 }, { x: 200, y: 60 } ];
    let dstPoints: Array<common2D.Point> = [ { x:0, y: 0 }, { x:0, y: 0 } ];
    let brush = new drawing.Brush();
    let color: common2D.Color = { alpha: 255, red: 0, green: 255, blue: 0 };
    let matrix = new drawing.Matrix();
    canvas.setMatrix(matrix);
    brush.setColor(color);
    canvas.attachBrush(brush);
    console.log(TAG, "matrix.setPolyToPoly1");
    let result: boolean = false;
    try {
      if (matrix.setPolyToPoly(srcPoints, dstPoints, 2)) {
        console.log(TAG, "canvas.drawLine(dstPoints");
        canvas.drawLine(dstPoints[0].x, dstPoints[0].y, dstPoints[1].x, dstPoints[1].y);
        result = true;
      }
    } catch(err) {
      console.error("Matrix.setPolyToPoly exception: ", err.name, ":", err.message, err.stack);
    }
    canvas.detachBrush();
    if (!result) {
      displayTestResult(canvas, false);
    }
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    let srcPoints: Array<common2D.Point> = [ { x: 200, y: 20 }, { x: 200, y: 60 } ];
    let dstPoints: Array<common2D.Point> = [ { x:0, y: 0 }, { x:0, y: 0 } ];
    let result: boolean = true;
    for (let i = 0; i < this.testCount_; i++) {
      try {
        matrix.setPolyToPoly(srcPoints, dstPoints, 2);
      } catch(err) {
        console.error("Matrix.setPolyToPoly exception: ", err.name, ":", err.message, err.stack);
        result = false;
      }
    }
    displayTestResult(canvas, result);
  }
}

export class MatrixSetRectToRect extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let src: common2D.Rect = { left: 100, top: 20, right: 130, bottom: 60 };
    let dst: common2D.Rect = { left: 100, top: 80, right: 130, bottom: 120 };
    let stf: drawing.ScaleToFit = drawing.ScaleToFit.FILL_SCALE_TO_FIT;
    let brush = new drawing.Brush();
    let color: common2D.Color = { alpha: 255, red: 0, green: 255, blue: 0 };
    let matrix = new drawing.Matrix();
    canvas.setMatrix(matrix);
    brush.setColor(color);
    canvas.attachBrush(brush);
    console.log(TAG, "matrix.setRectToRect1");
    if (matrix.setRectToRect(src, dst, stf)) {
        console.log(TAG, "canvas.drawRect");
        canvas.drawRect(dst);
    }
    canvas.detachBrush();
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    let src: common2D.Rect = { left: 100, top: 20, right: 130, bottom: 60 };
    let dst: common2D.Rect = { left: 100, top: 80, right: 130, bottom: 120 };
    let stf: drawing.ScaleToFit = drawing.ScaleToFit.FILL_SCALE_TO_FIT;
    for (let i = 0; i < this.testCount_; i++) {
      matrix.setRectToRect(src, dst, stf);
    }
    displayTestResult(canvas, true);
  }
}

export class MatrixPreScale extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    let sx: number = 2;
    let sy: number = 0.5;
    let px: number = 1;
    let py: number = 1;

    let dx = px - sx * px;
    let dy = py - sy * py;
    matrix.preScale(sx, sy, px, py);

    let expectedValues: Array<number> = [sx, 0, dx, 0, sy, dy, 0, 0, 1];
    displayTestResult(canvas, checkMatrix(matrix, expectedValues));
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < this.testCount_; i++) {
      matrix.preScale(2, 0.5, 0, 0);
    }
    displayTestResult(canvas, true);
  }
}

export class MatrixPreTranslate extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    let dx: number = 3;
    let dy: number = 4;
    matrix.preTranslate(dx, dy);

    let expectedValues: Array<number> = [1, 0, dx, 0, 1, dy, 0, 0, 1];
    displayTestResult(canvas, checkMatrix(matrix, expectedValues));
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < this.testCount_; i++) {
      matrix.preTranslate(3, 4);
    }
    displayTestResult(canvas, true);
  }
}

export class MatrixPreRotate extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    let degree: number = 2;
    let px: number = 3;
    let py: number = 4;
    matrix.preRotate(degree, px, py);

    let c = Math.cos(degree * Math.PI / 180);
    let s = Math.sin(degree * Math.PI / 180);
    let dx = s * py + (1 - c) * px;
    let dy = -s * px + (1 - c) * py;
    let expectedValues: Array<number> = [c, -s, dx, s, c, dy, 0, 0, 1];

    displayTestResult(canvas, checkMatrix(matrix, expectedValues));
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < this.testCount_; i++) {
      matrix.postRotate(2, 3, 4);
    }
    displayTestResult(canvas, true);
  }
}

export class MatrixPostScale extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    let sx: number = 2;
    let sy: number = 0.5;
    let px: number = 1;
    let py: number = 1;

    let dx = px - sx * px;
    let dy = py - sy * py;
    matrix.preScale(sx, sy, px, py);

    let expectedValues: Array<number> = [sx, 0, dx, 0, sy, dy, 0, 0, 1];
    displayTestResult(canvas, checkMatrix(matrix, expectedValues));
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < this.testCount_; i++) {
      matrix.postScale(2, 0.5, 0, 0);
    }
    displayTestResult(canvas, true);
  }
}

export class MatrixMapRect extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let dst: common2D.Rect = { left: 100, top: 20, right: 130, bottom: 60 };
    let src: common2D.Rect = { left: 100, top: 80, right: 130, bottom: 120 };
    let brush = new drawing.Brush();
    let color: common2D.Color = { alpha: 255, red: 0, green: 255, blue: 0 };
    let matrix = new drawing.Matrix();
    canvas.setMatrix(matrix);
    brush.setColor(color);
    canvas.attachBrush(brush);
    console.log(TAG, "matrix.mapRect");
    if (matrix.mapRect(dst, src)) {
      console.log(TAG, "canvas.drawRect");
      canvas.drawRect(dst);
    }
    canvas.detachBrush();
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    let src: common2D.Rect = { left: 100, top: 20, right: 130, bottom: 60 };
    let dst: common2D.Rect = { left: 100, top: 80, right: 130, bottom: 120 };
    for (let i = 0; i < this.testCount_; i++) {
      matrix.mapRect(dst, src);
    }
    displayTestResult(canvas, true);
  }
}

export class MatrixMapPoints extends TestBase {

  public constructor(){
    super();
  }

  public OnTestPerformance(canvas: drawing.Canvas) {

    let rand: OHRandom = new OHRandom();
    let src: Array<common2D.Point> = [];
    let pointsCount: number = 1000;
    for (let i = 0; i < pointsCount; i++) {
      src.push({x: rand.nextUScalar1() * 640, y: rand.nextUScalar1() * 480});
    }
    let matrix = new drawing.Matrix();

    for (let i = 0; i < this.testCount_; i++) {
      let dst: Array<common2D.Point> = matrix.mapPoints(src);
    }
    displayTestResult(canvas, true);
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let matrix = new drawing.Matrix();
      canvas.setMatrix(matrix);

      let src: Array<common2D.Point> = [{x: 30, y:50}, {x: 10, y:15}, {x: 5, y:40}];
      let dst: Array<common2D.Point> = matrix.mapPoints(src);

      if (dst.length != 3) {
        console.error(TAG, 'Invalid dst length!');
        displayTestResult(canvas, false);
      } else {
        let pen = new drawing.Pen();
        this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_1);
        let brush = new drawing.Brush();
        this.ApplyBrushStyle (brush, TestFunctionStyleType.DRAW_STYLE_TYPE_1)
        canvas.attachPen(pen);
        canvas.attachBrush(brush);
        dst.forEach(point => {
          canvas.drawPoint(point.x, point.y)
        });
        canvas.detachPen();
        canvas.detachBrush();
      }
    }
  }
}

export class FunctionMatrixIsAffine extends TestBase {

  public constructor() {
    super();
  }
  public OnTestFunction(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    if (!matrix) {
      console.error("MatrixIsAffine.OnTestFunction:: Matrix creation failed in MatrixIsAffine.onTestPerformance");
      return;
    }

    // 设置为单位矩阵
    let identityMatrix: Array<number> = [1, 0, 0, 0, 1, 0, 0, 0, 1];
    matrix.setMatrix(identityMatrix);
    // 打印初始矩阵并检查是否能够保持矩形
    const initialAffine = matrix.isAffine();
    if (initialAffine) {
      console.log("MatrixIsAffine.OnTestFunction:: 初始矩阵是仿射的");
    } else {
      console.log("MatrixIsAffine.OnTestFunction:: 初始矩阵不是仿射的");
    }

    // 应用一些变换
    matrix.setScale(2.0, 3.0, 0, 0);        // 缩放
    matrix.postTranslate(10.0, 20.0);   // 平移
    matrix.preRotate(45.0, 0, 0);       // 旋转

    const value = matrix.getAll();
    console.log("MatrixIsAffine.OnTestFunction:: 应用仿射变换后的矩阵:");
    console.log(`MatrixIsAffine.OnTestFunction:: kMScaleX=${value[0].toFixed(1)}, kMSkewX=${value[1].toFixed(1)}, kMTransX=${value[2].toFixed(1)}, kMSkewY=${value[3].toFixed(1)}`);
    console.log(`MatrixIsAffine.OnTestFunction:: kMScaleY=${value[4].toFixed(1)}, kMTransY=${value[5].toFixed(1)}, kMPersp0=${value[6].toFixed(1)}, kMPersp1=${value[7].toFixed(1)}, kMPersp2=${value[8].toFixed(1)}`);

    // 打印变换后的矩阵并检查是否能够保持矩形
    const newAffine = matrix.isAffine();
    if (newAffine) {
      console.log("MatrixIsAffine.OnTestFunction:: 应用一些仿射变换后的矩阵是仿射的");
    } else {
      console.log("MatrixIsAffine.OnTestFunction:: 应用一些仿射变换后的矩阵不是仿射的");
    }

    // 应用一个非仿射变换（例如倾斜变换）
    matrix.reset();
    const kMPersp0 = 0.5;
    // 设置为单位矩阵
    let kMPersp0Matrix: Array<number> = [1, 0, 0, 0, 1, 0, kMPersp0, 0, 1];
    matrix.setMatrix(kMPersp0Matrix);
    const valueSetPerspX = matrix.getAll();

    console.log("MatrixIsAffine.OnTestFunction:: 应用倾斜变换后的矩阵:");
    console.log(`MatrixIsAffine.OnTestFunction:: kMScaleX=${valueSetPerspX[0].toFixed(1)}, kMSkewX=${valueSetPerspX[1].toFixed(1)}, kMTransX=${valueSetPerspX[2].toFixed(1)}, kMSkewY=${valueSetPerspX[3].toFixed(1)}`);
    console.log(`MatrixIsAffine.OnTestFunction:: kMScaleY=${valueSetPerspX[4].toFixed(1)}, kMTransY=${valueSetPerspX[5].toFixed(1)}, kMPersp0=${valueSetPerspX[6].toFixed(1)}, kMPersp1=${valueSetPerspX[7].toFixed(1)}, kMPersp2=${valueSetPerspX[8].toFixed(1)}`);

    const mappingSetPerspX = matrix.isAffine();
    if (mappingSetPerspX) {
      console.log("MatrixIsAffine.OnTestFunction:: 倾斜变换后的矩阵是仿射的");
    } else {
      console.log("MatrixIsAffine.OnTestFunction:: 倾斜变换后的矩阵不是仿射的");
    }
  }
}

export class FunctionMatrixRectStaysRect extends TestBase {

  public constructor() {
    super();
  }
  public OnTestFunction(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    if (!matrix) {
      console.error("MatrixRectStaysRect.OnTestFunction:: Matrix creation failed in MatrixRectStaysRect.onTestPerformance");
      return;
    }

    // 设置为单位矩阵
    let identityMatrix: Array<number> = [1, 0, 0, 0, 1, 0, 0, 0, 1];
    matrix.setMatrix(identityMatrix);
    let mapping = matrix.rectStaysRect();
    console.log(mapping ? "MatrixRectStaysRect.OnTestFunction:: 初始矩阵映射成功" : "MatrixRectStaysRect.OnTestFunction:: 初始矩阵映射不成功");

    // 应用一些变换
    matrix.setScale(2.0, 3.0, 0, 0);        // 缩放
    matrix.postTranslate(10.0, 20.0); // 平移
    matrix.preRotate(90.0, 0, 0); // 旋转90度

    const value = matrix.getAll();
    console.log("MatrixRectStaysRect.OnTestFunction:: 应用一些变换后的矩形:");
    console.log(`MatrixRectStaysRect.OnTestFunction:: kMScaleX=${value[0].toFixed(1)}, kMSkewX=${value[1].toFixed(1)}, kMTransX=${value[2].toFixed(1)}, kMSkewY=${value[3].toFixed(1)}`);
    console.log(`MatrixRectStaysRect.OnTestFunction:: kMScaleY=${value[4].toFixed(1)}, kMTransY=${value[5].toFixed(1)}, kMPersp0=${value[6].toFixed(1)}, kMPersp1=${value[7].toFixed(1)}, kMPersp2=${value[8].toFixed(1)}`);

    // 打印变换后的矩阵并检查是否能够保持矩形
    let mappingNew = matrix.rectStaysRect();
    console.log(mappingNew ? "MatrixRectStaysRect.OnTestFunction:: 变换矩阵映射成功" : "MatrixRectStaysRect.OnTestFunction:: 变换矩阵映射不成功");

    // 应用一个非矩形保持变换（例如倾斜）
    matrix.setSkew(0.5, 0.5, 0, 0);
    const valueNewSkew = matrix.getAll();

    console.log("MatrixRectStaysRect.OnTestFunction:: 应用倾斜变换后矩阵:");
    console.log(`MatrixRectStaysRect.OnTestFunction:: kMScaleX=${valueNewSkew[0].toFixed(1)}, kMSkewX=${valueNewSkew[1].toFixed(1)}, kMTransX=${valueNewSkew[2].toFixed(1)}, kMSkewY=${valueNewSkew[3].toFixed(1)}`);
    console.log(`MatrixRectStaysRect.OnTestFunction:: kMScaleY=${valueNewSkew[4].toFixed(1)}, kMTransY=${valueNewSkew[5].toFixed(1)}, kMPersp0=${valueNewSkew[6].toFixed(1)}, kMPersp1=${valueNewSkew[7].toFixed(1)}, kMPersp2=${valueNewSkew[8].toFixed(1)}`);

    let mappingNewSkew = matrix.rectStaysRect();
    console.log(mappingNewSkew ? "MatrixRectStaysRect.OnTestFunction:: 倾斜矩阵映射成功" : "MatrixRectStaysRect.OnTestFunction:: 倾斜矩阵映射不成功");
  }
}

export class FunctionMatrixSetSinCos extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    if (!matrix) {
      console.error("MatrixSetSinCos.OnTestFunction:: Matrix creation failed in MatrixSetSinCos.onTestPerformance");
      return;
    }
    // 设置为单位矩阵
    let identityMatrix: Array<number> = [1, 0, 0, 0, 1, 0, 0, 0, 1];
    matrix.setMatrix(identityMatrix);
    const value = matrix.getAll();

    console.log(`MatrixSetSinCos.OnTestFunction:: 初始矩阵: kMScaleX=${value[0].toFixed(1)}, kMSkewX=${value[1].toFixed(1)}, kMTransX=${value[2].toFixed(1)}, kMSkewY=${value[3].toFixed(1)}`);
    console.log(`MatrixSetSinCos.OnTestFunction:: kMScaleY=${value[4].toFixed(1)}, kMTransY=${value[5].toFixed(1)}, kMPersp0=${value[6].toFixed(1)}, kMPersp1=${value[7].toFixed(1)}, kMPersp2=${value[8].toFixed(1)}`);

    const angle = 45.0; // 旋转角度
    const radians = angle * Math.PI / 180.0; // 将角度转换为弧度
    const sinValue = Math.sin(radians); // 计算正弦值
    const cosValue = Math.cos(radians); // 计算余弦值

    // 设置枢轴点
    const px = 100.0;
    const py = 100.0;

    // 旋转完之后
    matrix.setSinCos(sinValue, cosValue, px, py);
    const valueNew = matrix.getAll();
    // 旋转后矩阵
    console.log("MatrixSetSinCos.OnTestFunction:: 以旋转角度45,枢轴点(100,100)变换后的矩阵:");
    console.log(`MatrixSetSinCos.OnTestFunction:: kMScaleX=${valueNew[0].toFixed(1)}, kMSkewX=${valueNew[1].toFixed(1)}, kMTransX=${valueNew[2].toFixed(1)}, kMSkewY=${valueNew[3].toFixed(1)}`);
    console.log(`MatrixSetSinCos.OnTestFunction:: kMScaleY=${valueNew[4].toFixed(1)}, kMTransY=${valueNew[5].toFixed(1)}, kMPersp0=${valueNew[6].toFixed(1)}, kMPersp1=${valueNew[7].toFixed(1)}, kMPersp2=${valueNew[8].toFixed(1)}`);
  }
}

export class FunctionMatrixSetSkew extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    if (!matrix) {
      console.error("MatrixSetSkew.OnTestFunction:: Matrix creation failed in MatrixSetSkew.onTestPerformance");
      return;
    }

    // 设置为单位矩阵
    let identityMatrix: Array<number> = [1, 0, 0, 0, 1, 0, 0, 0, 1];
    matrix.setMatrix(identityMatrix);
    // 获取初始矩阵值
    const value = matrix.getAll();
    console.log(`MatrixSetSkew.OnTestFunction:: 初始矩阵: kMScaleX=${value[0].toFixed(1)}, kMSkewX=${value[1].toFixed(1)}, kMTransX=${value[2].toFixed(1)}, kMSkewY=${value[3].toFixed(1)}`);
    console.log(`MatrixSetSkew.OnTestFunction:: kMScaleY=${value[4].toFixed(1)}, kMTransY=${value[5].toFixed(1)}, kMPersp0=${value[6].toFixed(1)}, kMPersp1=${value[7].toFixed(1)}, kMPersp2=${value[8].toFixed(1)}`);

    // 设置剪切因子
    const kx = 0.5;  // 水平剪切因子
    const ky = -0.3; // 垂直剪切因子

    // 设置枢轴点
    const px = 100.0;
    const py = 100.0;

    // 设置矩阵以绕枢轴点 (px, py) 进行剪切
    matrix.setSkew(kx, ky, px, py);
    const valueNew = matrix.getAll();

    // 变换后的矩阵
    console.log("MatrixSetSkew.OnTestFunction:: 按照x、y偏斜方向系数0.5f、-0.3f,切斜点x、y坐标(100, 100)变换后的矩阵:");
    console.log(`MatrixSetSkew.OnTestFunction:: kMScaleX=${valueNew[0].toFixed(1)}, kMSkewX=${valueNew[1].toFixed(1)}, kMTransX=${valueNew[2].toFixed(1)}, kMSkewY=${valueNew[3].toFixed(1)}`);
    console.log(`MatrixSetSkew.OnTestFunction:: kMScaleY=${valueNew[4].toFixed(1)}, kMTransY=${valueNew[5].toFixed(1)}, kMPersp0=${valueNew[6].toFixed(1)}, kMPersp1=${valueNew[7].toFixed(1)}, kMPersp2=${valueNew[8].toFixed(1)}`);

  }
}

export class FunctionMatrixPreSkew extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      canvas.detachBrush();
      let pen = new drawing.Pen();
      let rect: common2D.Rect = { left: 100, top: 100, right: 300, bottom: 200 };
      let matrix = new drawing.Matrix();
      matrix.reset();
      matrix.preSkew(1, 0, 0, 0);
      pen.setColor({ alpha: 0xFF, red: 0xFF, green: 0x00, blue: 0x00 });
      canvas.save();
      canvas.attachPen(pen);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);

      matrix.reset();
      matrix.preSkew(0, 1, 0, 0);
      pen.setColor({ alpha: 0xFF, red: 0x00, green: 0xFF, blue: 0x00 });
      canvas.restore();
      canvas.save();
      canvas.attachPen(pen);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);

      matrix.reset();
      matrix.preSkew(1, 0.5, 200, 100);
      pen.setColor({ alpha: 0xFF, red: 0x00, green: 0x00, blue: 0xFF });
      canvas.restore();
      canvas.save();
      canvas.attachPen(pen);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);
      canvas.restore();
      canvas.detachPen();

    }
  }
}

export class FunctionMatrixSetConcat extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {

      let matrixA = new drawing.Matrix();
      let matrixB = new drawing.Matrix();
      let matrix = new drawing.Matrix();
      matrixA.setMatrix([1, 2, 3, 4, 5, 6, 7, 8, 9]);
      matrixB.setMatrix([-1, 2, 3, 4, 5, 6, 7, 8, 9]);
      matrix.setConcat(matrixA, matrixB);
      let result = true;
      let row = 3;
      let column = 3;
      for (let i = 0; i < row; i++) {
        for (let j = 0; j < column; j++) {
          let value = 0;
          for (let k = 0; k < column; k++) {
            value += matrixA.getValue(i * row + k) * matrixB.getValue(k * row + j);
          }
          if (matrix.getValue(i * row + j) != value) {
            result = false;
          }
          console.log("MatrixSetConcat" + i * row + ":" + matrix.getValue(i * row + j) + "value:" + value)
        }
      }
      matrixA.setMatrix([1, 2, 3, 4, 5, 6, 7, 8, 9]);
      matrixB.setMatrix([-1, 2, 3, 4, 5, 6, 7, 8, 9]);
      matrixB.setConcat(matrixA, matrixB);
      for (let i = 0; i < row * column; i++) {
        if (matrixB.getValue(i) != matrix.getValue(i)) {
          result = false;
        }
      }

      matrixA.setMatrix([1, 2, 3, 4, 5, 6, 7, 8, 9]);
      matrixB.setMatrix([-1, 2, 3, 4, 5, 6, 7, 8, 9]);
      matrixA.setConcat(matrixA, matrixB);
      for (let i = 0; i < row * column; i++) {
        if (matrixA.getValue(i) != matrix.getValue(i)) {
          result = false;
        }
      }
      displayTestResult(canvas, result);
    }
  }
}

export class FunctionMatrixPostConcat extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let matrixA = new drawing.Matrix();
      let matrixB = new drawing.Matrix();
      let matrix = new drawing.Matrix();
      matrixA.setMatrix([1, 2, 3, 4, 5, 6, 7, 8, 9]);
      matrixB.setMatrix([1, 2, 3, 4, 5, 6, 7, 8, 9]);
      matrix.setMatrix(matrixB.getAll());
      matrix.postConcat(matrixA);
      let result = true;
      let row = 3;
      let column = 3;
      for (let i = 0; i < row; i++) {
        for (let j = 0; j < column; j++) {
          let value = 0;
          for (let k = 0; k < column; k++) {
            value += matrixA.getValue(i * row + k) * matrixB.getValue(k * row + j);
          }
          if (matrix.getValue(i * row + j) != value) {
            result = false;
          }
          console.log("MatrixPostConcat" + i * row + ":" + matrix.getValue(i * row + j) + "value:" + value)
        }
      }
      displayTestResult(canvas, result);
    }
  }
}

export class FunctionMatrixMapRadius extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      console.log("MatrixMapRadius OnTestFunction");
      let matrix = new drawing.Matrix();
      let sx = 2.0;
      let sy = 3.0;
      matrix.setScale(sx, sy, 0, 0);
      let radiusDst = 0;
      let radius = 10;
      let result = true;
      radiusDst = matrix.mapRadius(radius);
      let ttt = Math.abs(radiusDst * radiusDst - radius * sx * radius * sy);
      if (Math.abs(radiusDst * radiusDst - radius * sx * radius * sy) > 0.01) {
        result = false;
        console.log("MatrixMapRadius failed radiusDst=" + radiusDst + "radius =" + radius + ttt);
      }
      radius = 0;
      radiusDst = matrix.mapRadius(radius);
      if (Math.abs(radiusDst * radiusDst - radius * sx * radius * sy) > 0.01) {
        result = false;
        console.log("MatrixMapRadius failed radiusDst=" + radiusDst + "radius =" + radius);
      }

      radius = -10;
      radiusDst = matrix.mapRadius(radius);
      if (Math.abs(radiusDst * radiusDst - radius * sx * radius * sy) > 0.01) {
        result = false;
        console.log("MatrixMapRadius failed radiusDst=" + radiusDst + "radius =" + radius);
      }
      displayTestResult(canvas, result);
    }
  }
}

export class FunctionMatrixPostSkew extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let pen = new drawing.Pen();
      let rect: common2D.Rect = { left: 100, top: 100, right: 300, bottom: 200 };
      let matrix = new drawing.Matrix();
      matrix.reset();
      matrix.postSkew(1, 0, 0, 0);
      pen.setColor({ alpha: 0xFF, red: 0xFF, green: 0x00, blue: 0x00 });
      canvas.save();
      canvas.attachPen(pen);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);

      matrix.reset();
      matrix.postSkew(0, 1, 0, 0);
      pen.setColor({ alpha: 0xFF, red: 0x00, green: 0xFF, blue: 0x00 });
      canvas.restore();
      canvas.save();
      canvas.attachPen(pen);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);

      matrix.reset();
      matrix.postSkew(1, 0.5, 200, 100);
      pen.setColor({ alpha: 0xFF, red: 0x00, green: 0x00, blue: 0xFF });
      canvas.restore();
      canvas.save();
      canvas.attachPen(pen);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);
      canvas.restore();
      canvas.detachPen();
    }
  }
}

export class FunctionMatrixDeepCopy extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let matrix = new drawing.Matrix();
      if (!matrix) {
        console.error("MatrixDeepCopy.OnTestFunction:: Matrix creation failed in MatrixDeepCopy.onTestPerformance");
        return;
      }

      //设置为单位矩阵
      let identityMatrix: Array<number> = [1, 0, 0, 0, 1, 0, 0, 0, 1];
      matrix.setMatrix(identityMatrix);
      const value = matrix.getAll();

      console.log(`MatrixDeepCopy.OnTestFunction:: 初始矩阵 kMScaleX=${value[0].toFixed(1)}, kMSkewX=${value[1].toFixed(1)}, kMTransX=${value[2].toFixed(1)}, kMSkewY=${value[3].toFixed(1)}`);
      console.log(`MatrixDeepCopy.OnTestFunction:: kMScaleY=${value[4].toFixed(1)}, kMTransY=${value[5].toFixed(1)}, kMPersp0=${value[6].toFixed(1)}, kMPersp1=${value[7].toFixed(1)}, kMPersp2=${value[8].toFixed(1)}`);

      //实现深拷贝
      let matrixDeepCopy = new drawing.Matrix(matrix);
      //例如, 缩放原始矩阵
      matrix.setScale(1.5, 1.5, 0, 0);
      const valueNew = matrix.getAll();
      console.log("MatrixDeepCopy.OnTestFunction:: 原始矩阵缩放变换后的值:");
      console.log(`MatrixDeepCopy.OnTestFunction:: kMScaleX=${valueNew[0].toFixed(1)}, kMSkewX=${valueNew[1].toFixed(1)}, kMTransX=${valueNew[2].toFixed(1)}, kMSkewY=${valueNew[3].toFixed(1)}`);
      console.log(`MatrixDeepCopy.OnTestFunction:: kMScaleY=${valueNew[4].toFixed(1)}, kMTransY=${valueNew[5].toFixed(1)}, kMPersp0=${valueNew[6].toFixed(1)}, kMPersp1=${valueNew[7].toFixed(1)}, kMPersp2=${valueNew[8].toFixed(1)}`);

      // 检查深拷贝的矩阵
      const valueDeepCopy = matrixDeepCopy.getAll();
      console.log("MatrixDeepCopy.OnTestFunction:: 深拷贝矩阵的值:");
      console.log(`MatrixDeepCopy.OnTestFunction:: kMScaleX=${valueDeepCopy[0].toFixed(1)}, kMSkewX=${valueDeepCopy[1].toFixed(1)}, kMTransX=${valueDeepCopy[2].toFixed(1)}, kMSkewY=${valueDeepCopy[3].toFixed(1)}`);
      console.log(`MatrixDeepCopy.OnTestFunction:: kMScaleY=${valueDeepCopy[4].toFixed(1)}, kMTransY=${valueDeepCopy[5].toFixed(1)}, kMPersp0=${valueDeepCopy[6].toFixed(1)}, kMPersp1=${valueDeepCopy[7].toFixed(1)}, kMPersp2=${valueDeepCopy[8].toFixed(1)}`);
    }
  }
}