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
import { TestBase, TestFunctionStyleType, StyleType } from '../../pages/testbase';

const TAG = '[BezierBench]';

function displayTestResult(canvas: drawing.Canvas, isPassed: Boolean) {
  let testResult: string = isPassed ? "PASSED" : "FAILED. Please check the console logs";
  let font: drawing.Font = new drawing.Font();
  font.setSize(50);
  let blob: drawing.TextBlob =
    drawing.TextBlob.makeFromString(testResult, font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
  canvas.drawTextBlob(blob, 10, 100);
}

export class FunctionMatrixGetValue extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let matrix = new drawing.Matrix();
      for (let i = 0; i < 9; i++) {
        console.log(TAG, "The matrix[" + i + "] value is : " + matrix.getValue(i));
      }
    }
  }
}

export class FunctionMatrixGetAll extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let matrix = new drawing.Matrix();
      const actualValues = matrix.getAll();
      for (let i = 0; i < actualValues.length; i++) {
        console.log(TAG, "The matrix[" + i + "] value is : " + actualValues[i]);
      }
    }
  }
}


export class FunctionMatrixReset extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      //1.对单位矩阵进行多次reset
      let matrix = new drawing.Matrix();
      matrix.reset();
      matrix.reset();
      for (let i = 0; i < 9; i++) {
        console.log(TAG, "对单位矩阵进行多次reset matrix[" + i + "] value is : " + matrix.getValue(i));
      }
      //2.对非单位矩阵矩形多次reset
      let matrix1 = new drawing.Matrix();
      let value: Array<number> = [2, 2, 2, 2, 2, 2, 2, 2, 2];
      matrix1.setMatrix(value);
      for (let i = 0; i < 9; i++) {
        console.log(TAG, "非单位矩阵矩形 matrix[" + i + "] value is : " + matrix1.getValue(i));
      }
      matrix1.reset();
      matrix1.reset();
      for (let i = 0; i < 9; i++) {
        console.log(TAG, "对非单位矩阵矩形多次reset matrix[" + i + "] value is : " + matrix.getValue(i));
      }
    }
  }
}

export class FunctionMatrixMapPoints extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      //1.映射点只有1点
      let matrix = new drawing.Matrix();
      canvas.setMatrix(matrix);

      let src: Array<common2D.Point> = [{ x: 100, y: 150 }];
      let dst: Array<common2D.Point> = matrix.mapPoints(src);

      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_2);
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      canvas.attachPen(pen);
      canvas.attachBrush(brush);
      dst.forEach(point => {
        canvas.drawPoint(point.x, point.y)
      });
      canvas.detachPen();
      canvas.detachBrush();
      //2.映射点为空
      let matrix2 = new drawing.Matrix();
      canvas.setMatrix(matrix2);

      let src2: Array<common2D.Point> = [];
      let dst2: Array<common2D.Point> = matrix.mapPoints(src2);

      let pen2 = new drawing.Pen();
      this.ApplyPenStyle(pen2, TestFunctionStyleType.DRAW_STYLE_TYPE_2);
      let brush2 = new drawing.Brush();
      this.ApplyBrushStyle(brush2, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      canvas.attachPen(pen2);
      canvas.attachBrush(brush2);
      dst2.forEach(point => {
        canvas.drawPoint(point.x, point.y)
      });
      canvas.detachPen();
      canvas.detachBrush();
      //3.映射点为多个点
      let matrix3 = new drawing.Matrix();
      canvas.setMatrix(matrix3);

      let src3: Array<common2D.Point> = [{ x: 30, y: 50 }, { x: 100, y: 150 }, { x: 500, y: 400 }];
      let dst3: Array<common2D.Point> = matrix.mapPoints(src3);

      let pen3 = new drawing.Pen();
      this.ApplyPenStyle(pen3, TestFunctionStyleType.DRAW_STYLE_TYPE_1);
      let brush3 = new drawing.Brush();
      this.ApplyBrushStyle(brush3, TestFunctionStyleType.DRAW_STYLE_TYPE_1)
      canvas.attachPen(pen3);
      canvas.attachBrush(brush3);
      dst3.forEach(point => {
        canvas.drawPoint(point.x, point.y)
      });
      canvas.detachPen();
      canvas.detachBrush();
    }
  }
}

export class FunctionMatrixMapRect extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //1.整数
    let dst: common2D.Rect = {
      left: 50,
      top: 20,
      right: 150,
      bottom: 120
    };
    let src: common2D.Rect = {
      left: 200,
      top: 100,
      right: 400,
      bottom: 200
    };
    let brush = new drawing.Brush();
    let pen = new drawing.Pen();
    pen.setStrokeWidth(20);
    let color: common2D.Color = {
      alpha: 255,
      red: 0,
      green: 255,
      blue: 0
    };
    let matrix = new drawing.Matrix();
    canvas.setMatrix(matrix);
    brush.setColor(color);
    canvas.attachBrush(brush);
    canvas.attachPen(pen);
    if (matrix.mapRect(dst, src)) {
      console.log(TAG, "canvas.drawRect 整数");
      canvas.drawRect(dst);
    }
    //2.小数
    let src1: common2D.Rect = {
      left: 20.5,
      top: 10.6,
      right: 70.5,
      bottom: 60.6
    };
    if (matrix.mapRect(dst, src1)) {
      console.log(TAG, "canvas.drawRect 小数");
      canvas.drawRect(dst);
    }
    //3.负数
    let src2: common2D.Rect = {
      left: -100,
      top: 200,
      right: 100,
      bottom: 300
    };
    if (matrix.mapRect(dst, src2)) {
      console.log(TAG, "canvas.drawRect 负数");
      canvas.drawRect(dst);
    }
    //4.矩阵的点在一个直线上
    let src3: common2D.Rect = {
      left: 100,
      top: 350,
      right: 200,
      bottom: 350
    };
    if (matrix.mapRect(dst, src3)) {
      console.log(TAG, "canvas.drawRect 矩阵的点在一个直线上");
      canvas.drawRect(dst);
    }
    //5.矩阵的点在一个点上
    let src4: common2D.Rect = {
      left: 500,
      top: 500,
      right: 500,
      bottom: 500
    };
    if (matrix.mapRect(dst, src4)) {
      console.log(TAG, "canvas.drawRect 矩阵的点在一个点上");
      canvas.drawRect(dst);
    } else {
      console.log(TAG, "canvas.drawRect 矩阵的点在一个点上 no");
    }
  }
}

export class FunctionMatrixConstructor extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < 9; i++) {
      console.log(TAG, "The MatrixConstructor[" + i + "] value is : " + matrix.getValue(i));
    }
  }
}

export class FunctionMatrixSetMatrix extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < 9; i++) {
      console.log(TAG, "The init Matrix[" + i + "] value is : " + matrix.getValue(i));
    }
    //1.入参列表小数
    let value1: Array<number> = [1.1, 2.2, 3.3, 4.4, 5.5, 6.6, 7.7, 8.8, 9.9];
    matrix.setMatrix(value1);
    for (let i = 0; i < 9; i++) {
      console.log(TAG, "入参列表小数 Matrix[" + i + "] value is : " + matrix.getValue(i));
    }
    //2.入参列表整数
    let value2: Array<number> = [2, 2, 2, 2, 2, 2, 2, 2, 2];
    matrix.setMatrix(value2);
    for (let i = 0; i < 9; i++) {
      console.log(TAG, "入参列表整数 Matrix[" + i + "] value is : " + matrix.getValue(i));
    }
    //3.入参列表负数
    let value3: Array<number> = [-1, -2, -3, -4, -5, -6, -7, -8, -9];
    matrix.setMatrix(value3);
    for (let i = 0; i < 9; i++) {
      console.log(TAG, "入参列表负数 Matrix[" + i + "] value is : " + matrix.getValue(i));
    }
    //4.调用matrix的各类偏移压缩等接口结合使用
    let matrix1 = new drawing.Matrix();
    matrix1.setRotation(60, 20, 50); //// 旋转 45 度，围绕点 (100, 100)
    for (let i = 0; i < 9; i++) {
      console.log(TAG, "setRotation Matrix[" + i + "] value is : " + matrix1.getValue(i));
    }
    //5.平移
    let matrix2 = new drawing.Matrix();
    matrix2.setTranslation(50, -25); // 向右平移 50 单位，向上平移 25 单位
    for (let i = 0; i < 9; i++) {
      console.log(TAG, "setTranslation Matrix[" + i + "] value is : " + matrix2.getValue(i));
    }
  }
}

export class FunctionMatrixPreConcat extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    // 创建两个 Matrix 实例
    let matrixA = new drawing.Matrix();
    let matrixB = new drawing.Matrix();
    //1.偏移
    let value2: Array<number> = [2, 2, 2, 2, 2, 2, 2, 2, 2];
    matrixA.setMatrix(value2);
    matrixB.setTranslation(50, -25); // 向右平移 50 单位，向上平移 25 单位
    matrixA.preConcat(matrixB); //将 matrixB 乘以 matrixA，并将结果赋值给 matrixA
    for (let i = 0; i < 9; i++) {
      console.log(TAG, "setTranslation preConcat Matrix[" + i + "] value is : " + matrixA.getValue(i));
    }
    //2.旋转
    matrixA.reset();
    matrixB.reset();
    matrixB.setRotation(45, 100, 200);
    matrixA.preConcat(matrixB);
    for (let i = 0; i < 9; i++) {
      console.log(TAG, "setRotation preConcat Matrix[" + i + "] value is : " + matrixA.getValue(i));
    }
    //3.压缩
    matrixA.reset();
    matrixB.reset();
    matrixB.setScale(2, -5, 50, 40);
    matrixA.preConcat(matrixB);
    for (let i = 0; i < 9; i++) {
      console.log(TAG, "setScale preConcat Matrix[" + i + "] value is : " + matrixA.getValue(i));
    }
  }
}

export class FunctionMatrixSetPolyToPoly extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    console.log("MatrixSetPolyToPoly OnTestFunction");
    let x = 100;
    let y = 100;
    let width = 100;
    let height = 100;
    let pen = new drawing.Pen();
    pen.setStrokeWidth(4);
    canvas.attachPen(pen);
    let matrix = new drawing.Matrix();
    {
      let right = x + width;
      let bottom = y + height;
      let rect = {
        left: x,
        top: y,
        right: right,
        bottom: bottom
      };
      // canvas.drawRect(rect);
      //src和dst数组相等,count传入对应的数值4
      let src = [{ x: x, y: y }, { x: right, y: y }, { x: right, y: bottom }, { x: x, y: bottom }]
      let dst = [{ x: x, y: y }, { x: right, y: y + 30 }, { x: right, y: y + 70 }, { x: x, y: bottom }]
      matrix.setPolyToPoly(src, dst, 4);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);
    }

    {
      x += 200;
      let right = x + width;
      let bottom = y + height;
      let rect = {
        left: x,
        top: y,
        right: right,
        bottom: bottom
      };
      //src和dst数组相等,count传入对应的数值1
      let src = [{ x: x, y: y }]
      let dst = [{ x: x + 30, y: y + 45 }]
      matrix.setPolyToPoly(src, dst, 1);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);
    }

    {
      x += 200;
      let right = x + width;
      let bottom = y + height;
      let rect = {
        left: x,
        top: y,
        right: right,
        bottom: bottom
      };
      //src和dst数组相等,count传入对应的数值0
      let src = [{ x: x, y: y }]
      let dst = [{ x: x + 30, y: y + 45 }]
      matrix.setPolyToPoly(src, dst, 0);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);
    }

    {
      y += 150;
      x = 100;
      let right = x + width;
      let bottom = y + height;
      let rect = {
        left: x,
        top: y,
        right: right,
        bottom: bottom
      };
      //src和dst数组不相等,count传入对应的数值,src为4个点,dst为空, count=0
      let src = [{ x: x, y: y }, { x: right, y: y }, { x: right, y: bottom }, { x: x, y: bottom }]
      let dst = []
      matrix.setPolyToPoly(src, dst, 0);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);
    }

    {
      x += 200;
      let right = x + width;
      let bottom = y + height;
      let rect = {
        left: x,
        top: y,
        right: right,
        bottom: bottom
      };
      //src和dst数组不相等,count传入对应的数值,src为4个点,dst为空count=0
      let src = []
      let dst = [{ x: x, y: y }, { x: right, y: y }, { x: right, y: bottom }, { x: x, y: bottom }]
      matrix.setPolyToPoly(src, dst, 0);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);
    }

    {
      x += 200;
      let right = x + width;
      let bottom = y + height;
      let rect = {
        left: x,
        top: y,
        right: right,
        bottom: bottom
      };
      //src和dst数组不相等,count传入对应的数值,src为1个点,dst为3个点
      let src = [{ x: x, y: y }]
      let dst = [{ x: x + 30, y: y + 45 }, { x: right, y: y }, { x: right, y: bottom }]
      matrix.setPolyToPoly(src, dst, 1);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);
    }

    {
      y += 150;
      x = 100;
      let right = x + width;
      let bottom = y + height;
      let rect = {
        left: x,
        top: y,
        right: right,
        bottom: bottom
      };
      //src和dst数组不相等,count传入对应的数值,src为3个点,dst为1个点
      let src = [{ x: x, y: y }, { x: right, y: y }, { x: right, y: bottom }];
      let dst = [{ x: x + 30, y: y + 45 }];
      matrix.setPolyToPoly(src, dst, 1);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);
    }

    canvas.detachPen();
  }
}

export class FunctionMatrixSetRectToRect extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    console.log("MatrixSetRectToRect OnTestFunction");
    let x = 50;
    let y = 50;
    let width = 100;
    let height = 100;
    let pen = new drawing.Pen();
    pen.setStrokeWidth(4);
    canvas.attachPen(pen);
    let rect = {
      left: x,
      top: y,
      right: x + width,
      bottom: y + height
    };
    canvas.drawRect(rect);
    {
      y += 150;
      let matrix = new drawing.Matrix();
      let rect = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      let rect1 = {
        left: x,
        top: y,
        right: x + width + 25,
        bottom: y + height + 10
      };
      matrix.setRectToRect(rect, rect1, drawing.ScaleToFit.FILL_SCALE_TO_FIT);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);
    }

    {
      x += width + 50;
      let matrix = new drawing.Matrix();
      let rect = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      let rect1 = {
        left: x,
        top: y,
        right: x + width + 25,
        bottom: y + height + 10
      };
      matrix.setRectToRect(rect, rect1, drawing.ScaleToFit.START_SCALE_TO_FIT);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);
    }

    {
      x += width + 50;
      let matrix = new drawing.Matrix();
      let rect = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      let rect1 = {
        left: x,
        top: y,
        right: x + width + 25,
        bottom: y + height + 10
      };
      matrix.setRectToRect(rect, rect1, drawing.ScaleToFit.CENTER_SCALE_TO_FIT);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);
    }

    {
      x += width + 50;
      let matrix = new drawing.Matrix();
      let rect = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      let rect1 = {
        left: x,
        top: y,
        right: x + width + 25,
        bottom: y + height + 10
      };
      matrix.setRectToRect(rect, rect1, drawing.ScaleToFit.END_SCALE_TO_FIT);
      canvas.setMatrix(matrix);
      canvas.drawRect(rect);
    }

    canvas.detachPen();
  }
}

export class FunctionMatrixSetRotate extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    console.log("MatrixSetRotate OnTestFunction");
    let x = 50;
    let y = 50;
    let width = 100;
    let height = 100;
    let pen = new drawing.Pen();
    pen.setStrokeWidth(4);
    canvas.attachPen(pen);
    let matrix = new drawing.Matrix();
    {
      //入参小数，入参整数
      matrix.setRotation(5.0, 10.0, 10);

      canvas.setMatrix(matrix);
      y += 110;
      x = 50;
      let rect = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      canvas.drawRect(rect);
    }

    {
      //入参负数
      matrix.setRotation(5.0, -100, -100);

      canvas.setMatrix(matrix);
      x += width + 10;
      let rect = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      canvas.drawRect(rect);

      //入参负数
      matrix.setRotation(-5.0, 10, 10);

      canvas.setMatrix(matrix);
      x += width + 10;
      let rect1 = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      canvas.drawRect(rect1);
    }

    {
      //degree入参大于360度
      matrix.setRotation(365.0, 10, 10);

      canvas.setMatrix(matrix);
      x += width + 10;
      let rect = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      canvas.drawRect(rect);
    }

    canvas.detachPen();
  }
}

export class FunctionMatrixSetTranslate extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    console.log("MatrixSetRotate OnTestFunction");
    let x = 50;
    let y = 50;
    let width = 100;
    let height = 100;
    let pen = new drawing.Pen();
    pen.setStrokeWidth(4);
    canvas.attachPen(pen);
    let rect = {
      left: x,
      top: y,
      right: x + width,
      bottom: y + height
    };
    canvas.drawRect(rect);
    let matrix = new drawing.Matrix();
    {
      //入参小数，入参整数
      matrix.setTranslation(10.0, 20.0);
      canvas.setMatrix(matrix);
      x += width + 10;
      let rect = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      canvas.drawRect(rect);
    }
    {
      //入参负数
      matrix.setTranslation(10.0, -20);
      canvas.setMatrix(matrix);
      x += width + 10;
      let rect = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      canvas.drawRect(rect);
    }
    canvas.detachPen();
  }
}

export class FunctionMatrixSetScale extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    console.log("MatrixSetRotate OnTestFunction");
    let x = 50;
    let y = 50;
    let width = 100;
    let height = 100;
    let pen = new drawing.Pen();
    pen.setStrokeWidth(4);
    canvas.attachPen(pen);
    let rect = {
      left: x,
      top: y,
      right: x + width,
      bottom: y + height
    };
    //原图
    canvas.drawRect(rect);
    let matrix = new drawing.Matrix();
    {
      //入参小数，入参整数
      matrix.setScale(1, 2.0, 10.0, y + height);
      canvas.setMatrix(matrix);
      x += width + 10;
      let rect = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      canvas.drawRect(rect);
    }

    {
      //入参负数
      matrix.setScale(1, 2.0, 10.0, -20.0);

      canvas.setMatrix(matrix);
      x += width + 10;
      let rect = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      canvas.drawRect(rect);
      //入参缩放负数，不显示
      matrix.setScale(1, -2.0, 10.0, -20.0);

      canvas.setMatrix(matrix);
      x += width + 10;
      let rect1 = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      canvas.drawRect(rect1);
    }

    canvas.detachPen();
  }
}

export class FunctionMatrixInvert extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    console.log("MatrixInvert OnTestFunction");
    let x = 50;
    let y = 50;
    let width = 100;
    let height = 100;
    let pen = new drawing.Pen();
    pen.setStrokeWidth(4);
    canvas.attachPen(pen);
    let matrix = new drawing.Matrix();
    let matrixR = new drawing.Matrix();
    {
      //对单位矩阵矩形反转
      matrix.setMatrix([1, 0, 0, 0, 1, 0, 0, 0, 1]);
      let ret = matrix.invert(matrixR);
      if (ret) {
        console.log("MatrixInvert 对单位矩阵矩形反转matrix:",
          matrixR.getAll()[0], matrixR.getAll()[1], matrixR.getAll()[2],
          matrixR.getAll()[3], matrixR.getAll()[4], matrixR.getAll()[5],
          matrixR.getAll()[6], matrixR.getAll()[7], matrixR.getAll()[8],);
        displayTestResult(canvas, true);
      } else {
        displayTestResult(canvas, false);
        console.log("MatrixInvert 对单位矩阵矩形反转 error");
      }
    }

    {
      //对非单位矩阵矩形反转
      matrix.setMatrix([1, 0, 1, 0, 1, 0, 0, 0, 1]);
      let ret = matrix.invert(matrixR);
      if (ret) {
        displayTestResult(canvas, true);
        console.log("MatrixInvert 对非单位矩阵反转matrix:",
          matrixR.getAll()[0], matrixR.getAll()[1], matrixR.getAll()[2],
          matrixR.getAll()[3], matrixR.getAll()[4], matrixR.getAll()[5],
          matrixR.getAll()[6], matrixR.getAll()[7], matrixR.getAll()[8],);
      } else {
        displayTestResult(canvas, false);
        console.log("MatrixInvert 对单位矩阵矩形反转 error");
      }
    }

    {
      //矩阵值均为0
      matrix.setMatrix([0, 0, 0, 0, 0, 0, 0, 0, 0]);
      let ret = matrix.invert(matrixR);
      if (ret) {
        displayTestResult(canvas, false);
        console.log("MatrixInvert 对非单位矩阵反转matrix:",
          matrixR.getAll()[0], matrixR.getAll()[1], matrixR.getAll()[2],
          matrixR.getAll()[3], matrixR.getAll()[4], matrixR.getAll()[5],
          matrixR.getAll()[6], matrixR.getAll()[7], matrixR.getAll()[8],);
      } else {
        displayTestResult(canvas, true);
        console.log("MatrixInvert 矩阵值均为0 error");
      }
    }

    {
      //矩阵值均为0
      matrix.setMatrix([-1, -1, -1, -2, -1, -3, -5, -5, -1]);
      let ret = matrix.invert(matrixR);
      if (ret) {
        displayTestResult(canvas, true);
        console.log("MatrixInvert 对非单位矩阵反转matrix:",
          matrixR.getAll()[0], matrixR.getAll()[1], matrixR.getAll()[2],
          matrixR.getAll()[3], matrixR.getAll()[4], matrixR.getAll()[5],
          matrixR.getAll()[6], matrixR.getAll()[7], matrixR.getAll()[8],);
      } else {
        displayTestResult(canvas, false);
        console.log("MatrixInvert 矩阵值均为0 error");
      }
    }
    canvas.detachPen();
  }
}

