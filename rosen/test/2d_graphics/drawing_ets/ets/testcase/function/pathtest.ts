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

import { TestBase } from '../../pages/testbase';
import drawing from "@ohos.graphics.drawing";
import { common2D } from '@kit.ArkGraphics2D';
import { RectModifier } from '@kit.ArkUI';

export class FunctionPathConstructor extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    let x = 10;
    let y = 0;
    let width = 100;
    let height = 100;
    let translate_w = 150;
    let translate_h = 150;
    // 传入空path
    let path0: drawing.Path = new drawing.Path();
    let nullPath: drawing.Path = new drawing.Path(path0);
    canvas.drawPath(path0);
    canvas.translate(translate_w, y);
    canvas.drawPath(nullPath);
    // 传入闭合path
    let path1: drawing.Path = new drawing.Path();
    canvas.translate(-translate_w, translate_h);
    let rect: common2D.Rect = {
      left: 0,
      top: 0,
      right: height,
      bottom: 100
    };
    path1.addRect(rect);
    let closedPath: drawing.Path = new drawing.Path(path1);
    closedPath.addCircle(200, 50, 40);
    canvas.drawPath(path1);
    canvas.translate(translate_w, y);
    canvas.drawPath(closedPath);
    // 传入非闭合path
    canvas.translate(-translate_w, translate_h);
    let path2: drawing.Path = new drawing.Path();
    canvas.translate(-translate_w, translate_h);
    path2.moveTo(0, 0);
    path2.lineTo(100, 0);
    let notClosedPath: drawing.Path = new drawing.Path(path2);
    notClosedPath.moveTo(150, 0);
    notClosedPath.lineTo(250, 0);
    canvas.drawPath(path2);
    canvas.translate(translate_w, y);
    canvas.drawPath(notClosedPath);
    console.log('PathConstructor');
    canvas.detachPen();
  }
}

export class FunctionPathIsClosed extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let pen = new drawing.Pen();
      let path: drawing.Path = new drawing.Path();
      pen.setColor(0XFF0000FF);
      pen.setStrokeWidth(5);
      canvas.attachPen(pen);
      // 不闭合的路径
      path.moveTo(20, 20);
      path.lineTo(80, 80);
      let linePathIsClosed: boolean = path.isClosed();
      console.log('linePathIsClosed', linePathIsClosed);
      // 闭合的路径
      path.moveTo(10, 10);
      let path1: drawing.Path = new drawing.Path();
      let rect: common2D.Rect = {
        left: 110,
        top: 10,
        right: 190,
        bottom: 90
      };
      path1.addRect(rect);
      let arcPathIsClosed: boolean = path1.isClosed();
      console.log('arcPathIsClosed', arcPathIsClosed);
      canvas.drawPath(path);
      canvas.detachPen();
    }
  }
}

export class FunctionPathGetPositionAndTangent extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let path: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // 不闭合的路径 forClosed = false;
    path.moveTo(10, 10);
    path.arcTo(10, 10, 100, 100, 0, 180);
    let posPoint: common2D.Point = { x: 10, y: 10 };
    let dstPoint: common2D.Point = { x: 100, y: 100 };
    let isSuccess = path.getPositionAndTangent(true, 30, posPoint, dstPoint);
    console.log('getPositionAndTangent isSuccess', isSuccess)
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

export class FunctionPathGetMatrix extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    let x = 0;
    let y = 0;
    let translate_x = 150;
    let translate_y = 150;
    let unitMatrix: drawing.Matrix = new drawing.Matrix();
    unitMatrix.setMatrix([1, 0, 0, 0, 1, 0, 0, 0, 1]);
    // 闭合的路径 forClosed = true; distance距离起始点的距离在path的长度范围内
    canvas.translate(x, y);
    let forClosedPath0: drawing.Path = new drawing.Path();
    forClosedPath0.moveTo(0, 10);
    forClosedPath0.lineTo(80, 10);
    let forClosedPathIsMatrix0 =
      forClosedPath0.getMatrix(true, 20, unitMatrix, drawing.PathMeasureMatrixFlags.GET_POSITION_MATRIX);
    canvas.drawPath(forClosedPath0);
    console.log('getMatrix forClosed distance距离起始点的距离在path的长度范围内: ', forClosedPathIsMatrix0,
      'unitMatrix: ', unitMatrix.getAll());
    // 闭合的路径 forClosed = true; distance = 0
    canvas.translate(translate_x, y);
    let forClosedPath1: drawing.Path = new drawing.Path();
    forClosedPath1.moveTo(0, 30);
    forClosedPath1.lineTo(90, 30);
    let forClosedPathIsMatrix1 =
      forClosedPath1.getMatrix(true, 0, unitMatrix, drawing.PathMeasureMatrixFlags.GET_POSITION_MATRIX);
    canvas.drawPath(forClosedPath1);
    console.log('getMatrix forClosed distance = 0: ', forClosedPathIsMatrix1, 'unitMatrix: ', unitMatrix.getAll());
    // 闭合的路径 forClosed = true; distance等于path的长度
    canvas.translate(translate_x, y);
    let forClosedPath2: drawing.Path = new drawing.Path();
    forClosedPath2.moveTo(0, 50);
    forClosedPath2.lineTo(100, 50);
    let forClosedPathIsMatrix2 =
      forClosedPath2.getMatrix(true, 100, unitMatrix, drawing.PathMeasureMatrixFlags.GET_POSITION_MATRIX);
    canvas.drawPath(forClosedPath0);
    console.log('getMatrix forClosed distance等于path的长度: ', forClosedPathIsMatrix2, 'unitMatrix: ',
      unitMatrix.getAll());

    canvas.translate(-2 * translate_x, translate_y);
    // 实际闭合状态 forClosed = false; distance距离起始点的距离在path的长度范围内
    let notForClosedPath0: drawing.Path = new drawing.Path();
    let rect0: common2D.Rect = {
      left: 0,
      top: 0,
      right: 100,
      bottom: 90
    };
    notForClosedPath0.addRect(rect0);
    let notForClosedPathIsMatrix0 =
      notForClosedPath0.getMatrix(false, 30, unitMatrix, drawing.PathMeasureMatrixFlags.GET_POSITION_MATRIX);
    canvas.drawPath(notForClosedPath0);
    console.log('getMatrix notForClosed distance距离起始点的距离在path的长度范围内: ', notForClosedPathIsMatrix0,
      'unitMatrix: ', unitMatrix.getAll());
    canvas.translate(translate_x, y);
    // 实际闭合状态 forClosed = false; distance = 0
    let notForClosedPath1: drawing.Path = new drawing.Path();
    let rect1: common2D.Rect = {
      left: 0,
      top: 0,
      right: 80,
      bottom: 70
    };
    notForClosedPath1.addRect(rect1);
    let notForClosedPathIsMatrix1 =
      notForClosedPath1.getMatrix(false, 0, unitMatrix, drawing.PathMeasureMatrixFlags.GET_POSITION_MATRIX);
    canvas.drawPath(notForClosedPath1);
    console.log('getMatrix notForClosed distance = 0: ', notForClosedPathIsMatrix1, 'unitMatrix: ',
      unitMatrix.getAll());
    canvas.translate(translate_x, y);
    // 实际闭合状态 forClosed = false; distance等于path的长度
    let notForClosedPath2: drawing.Path = new drawing.Path();
    let rect2: common2D.Rect = {
      left: 0,
      top: 0,
      right: 60,
      bottom: 50
    };
    notForClosedPath2.addRect(rect2);
    let notForClosedPathIsMatrix2 =
      notForClosedPath2.getMatrix(false, 220, unitMatrix, drawing.PathMeasureMatrixFlags.GET_POSITION_MATRIX);
    canvas.drawPath(notForClosedPath2);
    console.log('getMatrix notForClosed distance等于path的长度: ', notForClosedPathIsMatrix2, 'unitMatrix: ',
      unitMatrix.getAll());

    canvas.translate(-2 * translate_x, translate_y);
    // distance比path稍大一些，边界值验证
    let testDistancePath0: drawing.Path = new drawing.Path();
    testDistancePath0.addRect(rect0);
    let testDistancePathIsMatrix0 =
      testDistancePath0.getMatrix(false, 400, unitMatrix, drawing.PathMeasureMatrixFlags.GET_POSITION_MATRIX);
    canvas.drawPath(testDistancePath0);
    console.log('getMatrix distance比path稍大一些', testDistancePathIsMatrix0, 'unitMatrix: ', unitMatrix.getAll());
    canvas.translate(translate_x, y);
    // distance为负数
    let testDistancePath1: drawing.Path = new drawing.Path();
    testDistancePath1.addRect(rect1);
    let testDistancePathIsMatrix1 =
      testDistancePath1.getMatrix(false, -30, unitMatrix, drawing.PathMeasureMatrixFlags.GET_POSITION_MATRIX);
    canvas.drawPath(testDistancePath1);
    console.log('getMatrix distance为负数', testDistancePathIsMatrix1, 'unitMatrix: ', unitMatrix.getAll());
    canvas.translate(translate_x, y);
    // distance极大值
    let testDistancePath2: drawing.Path = new drawing.Path();
    testDistancePath2.addRect(rect2);
    let testDistancePathIsMatrix2 =
      testDistancePath2.getMatrix(false, 10000, unitMatrix, drawing.PathMeasureMatrixFlags.GET_POSITION_MATRIX);
    canvas.drawPath(testDistancePath2);
    console.log('getMatrix distance极大值', testDistancePathIsMatrix2, 'unitMatrix: ', unitMatrix.getAll());

    canvas.translate(-2 * translate_x, translate_y);
    // Matrix为单位矩阵
    let unitMatrixPath: drawing.Path = new drawing.Path();
    unitMatrixPath.addRect(rect0);
    let unitMatrixPathIsMatrix =
      unitMatrixPath.getMatrix(false, 40, unitMatrix, drawing.PathMeasureMatrixFlags.GET_POSITION_MATRIX);
    canvas.drawPath(unitMatrixPath);
    console.log('getMatrix Matrix为单位矩阵', unitMatrixPathIsMatrix, 'unitMatrix: ', unitMatrix.getAll());
    canvas.translate(translate_x, y);
    // Matrix为非单位矩阵
    let matrixPath: drawing.Path = new drawing.Path();
    let matrix: drawing.Matrix = new drawing.Matrix();
    matrixPath.addRect(rect1);
    matrix.setMatrix([1, 0, 0, 0, 1, 0, 0, 0, 0]);
    matrix.setScale(0.5, 0.5, 0.5, 0.5);
    matrix.setTranslation(20, 50);
    let matrixPathIsMatrix =
      matrixPath.getMatrix(false, 60, matrix, drawing.PathMeasureMatrixFlags.GET_POSITION_MATRIX);
    canvas.drawPath(matrixPath);
    console.log('getMatrix Matrix为非单位矩阵', matrixPathIsMatrix, 'matrix: ', unitMatrix.getAll());
    canvas.detachPen();
  }
}

export class FunctionPathConicTo extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let path: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // ctrlX、ctrlY  控制点坐标为整数
    path.moveTo(0, 0);
    path.conicTo(0, 0, 100, 100, 1);
    // ctrlX、ctrlY  控制点坐标为小数
    path.moveTo(110.5, 10.5);
    path.conicTo(110.5, 10.5, 200, 100, 1);
    // ctrlX、ctrlY  控制点坐标为负数
    path.moveTo(-10, -10);
    path.conicTo(-10, -10, 300, 100, 1);
    // endX、endY  目标点坐标为整数
    path.moveTo(0, 200);
    path.conicTo(0, 200, 100, 300, 1);
    // endX、endY  目标点坐标为小数
    path.moveTo(100, 200);
    path.conicTo(100, 200, 190.5, 290.5, 1);
    // endX、endY  目标点坐标为负数
    path.moveTo(200, 200);
    path.conicTo(200, 200, -300, -300, 1);
    // weight = 1
    path.moveTo(0, 400);
    path.conicTo(0, 400, 100, 500, 1);
    // weight = 0
    path.moveTo(100, 400);
    path.conicTo(100, 400, 200, 500, 0);
    // weight = 0.5
    path.moveTo(200, 400);
    path.conicTo(200, 400, 300, 500, 0.5);
    console.log('PathConicTo');
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

export class FunctionPathAddRect extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let path: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // 参数2枚举值为CLOCKWISE
    let rect0: common2D.Rect = {
      left: 10,
      top: 10,
      right: 90,
      bottom: 90
    };
    path.addRect(rect0, drawing.PathDirection.CLOCKWISE);
    // 参数2枚举值为COUNTER_CLOCKWISE
    let rect1: common2D.Rect = {
      left: 110,
      top: 10,
      right: 190,
      bottom: 90
    };
    path.addRect(rect1, drawing.PathDirection.COUNTER_CLOCKWISE);
    // 可选参数不入参
    let rect2: common2D.Rect = {
      left: 210,
      top: 10,
      right: 290,
      bottom: 90
    };
    path.addRect(rect2);
    // 矩形包含负数
    let rect3: common2D.Rect = {
      left: -10,
      top: -110,
      right: 90,
      bottom: 190
    };
    path.addRect(rect3);
    // 矩形包含整数
    let rect4: common2D.Rect = {
      left: 110,
      top: 110,
      right: 190,
      bottom: 190
    };
    path.addRect(rect4);
    // 矩形包含小数
    let rect5: common2D.Rect = {
      left: 210.5,
      top: 110.5,
      right: 290.5,
      bottom: 190.5
    };
    path.addRect(rect5);
    // 矩形的左上角和右上角在一条直线上
    let rect6: common2D.Rect = {
      left: 10,
      top: 210,
      right: 10,
      bottom: 290
    };
    path.addRect(rect6);
    // 矩形的左上角和右上角是同一点
    let rect7: common2D.Rect = {
      left: 110,
      top: 210,
      right: 110,
      bottom: 210
    };
    path.addRect(rect7);
    console.log('PathAddRect');
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

export class FunctionPathAddRoundRect extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let path: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // 参数2枚举值为CLOCKWISE
    let rect0: common2D.Rect = {
      left: 10,
      top: 10,
      right: 90,
      bottom: 90
    };
    let roundRect0: drawing.RoundRect = new drawing.RoundRect(rect0, 10, 10);
    path.addRoundRect(roundRect0, drawing.PathDirection.CLOCKWISE);
    // 参数2枚举值为COUNTER_CLOCKWISE
    let rect1: common2D.Rect = {
      left: 110,
      top: 10,
      right: 190,
      bottom: 90
    };
    let roundRect1: drawing.RoundRect = new drawing.RoundRect(rect1, 10, 10);
    path.addRoundRect(roundRect1, drawing.PathDirection.COUNTER_CLOCKWISE);
    // 可选参数不入参
    let rect2: common2D.Rect = {
      left: 210,
      top: 10,
      right: 290,
      bottom: 90
    };
    let roundRect2: drawing.RoundRect = new drawing.RoundRect(rect2, 10, 10);
    path.addRoundRect(roundRect2);
    // 矩形包含负数
    let rect3: common2D.Rect = {
      left: -10,
      top: -110,
      right: 90,
      bottom: 190
    };
    let roundRect3: drawing.RoundRect = new drawing.RoundRect(rect3, 10, 10);
    path.addRoundRect(roundRect3);
    // 矩形包含整数
    let rect4: common2D.Rect = {
      left: 110,
      top: 110,
      right: 190,
      bottom: 190
    };
    let roundRect4: drawing.RoundRect = new drawing.RoundRect(rect4, 10, 10);
    path.addRoundRect(roundRect4);
    // 矩形包含小数
    let rect5: common2D.Rect = {
      left: 210.5,
      top: 110.5,
      right: 290.5,
      bottom: 190.5
    };
    let roundRect5: drawing.RoundRect = new drawing.RoundRect(rect5, 10, 10);
    path.addRoundRect(roundRect5);
    // 矩形的左上角和右上角在一条直线上
    let rect6: common2D.Rect = {
      left: 10,
      top: 210,
      right: 10,
      bottom: 290
    };
    let roundRect6: drawing.RoundRect = new drawing.RoundRect(rect6, 10, 10);
    path.addRoundRect(roundRect6);
    // 矩形的左上角和右上角是同一点
    let rect7: common2D.Rect = {
      left: 110,
      top: 210,
      right: 110,
      bottom: 210
    };
    let roundRect7: drawing.RoundRect = new drawing.RoundRect(rect7, 10, 10);
    // 半径为整数
    path.addRoundRect(roundRect7);
    let rect8: common2D.Rect = {
      left: 210,
      top: 210,
      right: 290,
      bottom: 290
    };
    let roundRect8: drawing.RoundRect = new drawing.RoundRect(rect8, 10, 10);
    path.addRoundRect(roundRect8);
    // 半径为小数
    path.addRoundRect(roundRect7);
    let rect9: common2D.Rect = {
      left: 10,
      top: 310,
      right: 90,
      bottom: 390
    };
    let roundRect9: drawing.RoundRect = new drawing.RoundRect(rect9, 10.5, 10.5);
    path.addRoundRect(roundRect9);
    console.log('PathAddRoundRect');
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

export class FunctionPathAddArc extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let path: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // 矩形包含负数
    let rect0: common2D.Rect = {
      left: -10,
      top: -10,
      right: 90,
      bottom: 90
    };
    path.addArc(rect0, 10, 50);
    // 矩形包含整数
    let rect1: common2D.Rect = {
      left: 120,
      top: 10,
      right: 205,
      bottom: 90
    };
    path.addArc(rect1, 10, 50);
    // 矩形包含小数
    let rect2: common2D.Rect = {
      left: 230.5,
      top: 10.5,
      right: 320.5,
      bottom: 90.5
    };
    path.addArc(rect2, 10, 50);
    // 矩形的左上角和右上角在一条直线上
    let rect3: common2D.Rect = {
      left: 10,
      top: 110,
      right: 10,
      bottom: 190
    };
    path.addArc(rect3, 10, 50);
    // 矩形的左上角和右上角是同一点
    let rect4: common2D.Rect = {
      left: 110,
      top: 110,
      right: 110,
      bottom: 110
    };
    path.addArc(rect4, 10, 50);
    // startAngle 在0-360度
    let rect5: common2D.Rect = {
      left: 210,
      top: 110,
      right: 300,
      bottom: 210
    };
    path.addArc(rect5, 180, 50);
    // startAngle >= 360度
    let rect6: common2D.Rect = {
      left: 10,
      top: 230,
      right: 90,
      bottom: 330
    };
    path.addArc(rect6, 480, 50);
    // startAngle <= -360度
    let rect7: common2D.Rect = {
      left: 110,
      top: 230,
      right: 200,
      bottom: 330
    };
    path.addArc(rect7, -480, 50);
    // sweepAngle 在0-360度
    let rect8: common2D.Rect = {
      left: 210,
      top: 230,
      right: 300,
      bottom: 330
    };
    path.addArc(rect8, 10, 300);
    // sweepAngle >= 360度
    let rect9: common2D.Rect = {
      left: 10,
      top: 350,
      right: 90,
      bottom: 450
    };
    path.addArc(rect9, 10, 400);
    // sweepAngle <= -360度
    let rect10: common2D.Rect = {
      left: 110,
      top: 350,
      right: 210,
      bottom: 450
    };
    path.addArc(rect10, 10, -450);
    console.log('PathAddArc');
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

export class FunctionPathContains extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let closedPath: drawing.Path = new drawing.Path();
    let notClosedPath: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // 传入闭合的路径
    let rect: common2D.Rect = {
      left: 5,
      top: 5,
      right: 90,
      bottom: 95
    };
    closedPath.addRect(rect);
    // 判断点在闭合路径内部 整数
    let inClosedPath0 = closedPath.contains(10, 10);
    // 判断点在闭合路径内部 小数
    let inClosedPath1 = closedPath.contains(10.5, 10.5);
    // 判断点在闭合路径线段上 整数
    let onClosedPath = closedPath.contains(5, 10);
    // 判断点在闭合路径外部 整数
    let outClosedPath0 = closedPath.contains(2, 2);
    // 判断点在闭合路径外部 小数
    let outClosedPath1 = closedPath.contains(0.5, 0.5);
    // 判断点在闭合路径外部 负数
    let outClosedPath2 = closedPath.contains(-10, -10);
    // 传入不闭合的路径
    notClosedPath.moveTo(120, 10);
    notClosedPath.lineTo(200, 100);
    // 判断点在闭合路径上 整数
    let onNotClosedPath = notClosedPath.contains(200, 100);
    // 判断点在闭合路径外部, 整数
    let outNotClosedPath0 = notClosedPath.contains(200, 110);
    // 判断点在闭合路径外部 小数
    let outNotClosedPath1 = notClosedPath.contains(110.5, 10.5);
    // 判断点在闭合路径外部 负数
    let outNotClosedPath2 = notClosedPath.contains(110.5, -10.5);
    console.log('PathContains closedPath', inClosedPath0, inClosedPath1, onClosedPath, outClosedPath0, outClosedPath1,
      outClosedPath2);
    console.log('PathContains notClosedPath', onNotClosedPath, outNotClosedPath0, outNotClosedPath1, outNotClosedPath2);
    canvas.drawPath(closedPath);
    canvas.drawPath(notClosedPath);
    canvas.detachPen();
  }
}

export class FunctionPathTransform extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let unitPath: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    let x = 0;
    let y = 0;
    let translate_x = 150;
    let translate_y = 150;
    // 设置单位矩阵
    canvas.translate(0, 0);
    unitPath.moveTo(0, 10);
    unitPath.lineTo(100, 10);
    let unitMatrix: drawing.Matrix = new drawing.Matrix();
    unitMatrix.setMatrix([1, 0, 0, 0, 1, 0, 0, 0, 1]);
    unitPath.transform(unitMatrix);
    canvas.drawPath(unitPath);
    console.log('pathTransform 设置单位矩阵unitMatrix: ', unitMatrix.getAll());
    // 设置非单位矩阵
    // 结合矩阵的一些接口使用
    let path: drawing.Path = new drawing.Path();
    canvas.translate(translate_x, 0);
    let rect: common2D.Rect = {
      left: 0,
      top: 10,
      right: 90,
      bottom: 100
    };
    path.addRect(rect);
    let matrix: drawing.Matrix = new drawing.Matrix();
    matrix.setScale(1.5, 2.5, 0.5, 1);
    matrix.postTranslate(50, 200);
    path.transform(matrix);
    canvas.drawPath(path);
    console.log('pathTransform 设置非单位矩阵matrix: ', matrix.getAll());
    // 矩阵为0
    canvas.translate(-translate_x, translate_y);
    let zeroPath: drawing.Path = new drawing.Path();
    canvas.translate(120, 0);
    zeroPath.addArc(rect, 50, 60);
    let zeroMatrix: drawing.Matrix = new drawing.Matrix();
    zeroMatrix.setMatrix([0, 0, 0, 0, 0, 0, 0, 0, 0]);
    matrix.setScale(0, 0, 0, 0);
    matrix.postTranslate(0, 0);
    zeroPath.transform(zeroMatrix);
    canvas.drawPath(zeroPath);
    console.log('pathTransform 设置非单位矩阵zeroMatrix: ', zeroMatrix.getAll());
    // 矩阵为负数
    canvas.translate(translate_x, y);
    let negativePath: drawing.Path = new drawing.Path();
    canvas.translate(120, 0);
    negativePath.addCircle(100, 100, 30);
    let negativeMatrix: drawing.Matrix = new drawing.Matrix();
    console.log(' negativeMatrix.getAll()', negativeMatrix.getAll())
    negativeMatrix.setTranslation(-5, -10);
    negativePath.transform(negativeMatrix);
    canvas.drawPath(negativePath);
    console.log('pathTransform 设置非单位矩阵negativeMatrix: ', negativeMatrix.getAll());
    // 矩阵为整数
    canvas.translate(translate_x, y);
    let intPath: drawing.Path = new drawing.Path();
    canvas.translate(120, 0);
    let roundRect: drawing.RoundRect = new drawing.RoundRect(rect, 10, 10);
    intPath.addRoundRect(roundRect);
    let intMatrix: drawing.Matrix = new drawing.Matrix();
    intMatrix.setMatrix([1, 0, 0, 0, 1, 0, 0, 0, 0]);
    intPath.transform(intMatrix);
    canvas.drawPath(intPath);
    console.log('pathTransform 设置非单位矩阵intMatrix: ', intMatrix.getAll());
    canvas.detachPen();
  }
}

export class FunctionPathSetFillType extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    let brush = new drawing.Brush();
    brush.setColor(0XFF00FF00);
    canvas.attachBrush(brush);
    let x = 0;
    let y = 0;
    let width = 200;
    let height = 160;
    // 参数枚举值为 WINDING
    let circlePath0: drawing.Path = new drawing.Path();
    canvas.translate(x, y);
    canvas.save();
    canvas.clipRect({
      left: x,
      top: y,
      right: width,
      bottom: height
    });
    circlePath0.addCircle(100, 100, 40, drawing.PathDirection.COUNTER_CLOCKWISE);
    circlePath0.addCircle(150, 100, 40, drawing.PathDirection.CLOCKWISE);
    circlePath0.setFillType(drawing.PathFillType.WINDING);
    canvas.drawPath(circlePath0);
    canvas.restore();
    // 参数枚举值为 EVEN_ODD
    let circlePath1: drawing.Path = new drawing.Path();
    canvas.save();
    canvas.translate(x, height + 10);
    canvas.clipRect({
      left: x,
      top: y,
      right: width,
      bottom: height
    });
    circlePath1.addCircle(100, 100, 40, drawing.PathDirection.COUNTER_CLOCKWISE);
    circlePath1.addCircle(150, 100, 40, drawing.PathDirection.CLOCKWISE);
    circlePath1.setFillType(drawing.PathFillType.EVEN_ODD);
    canvas.drawPath(circlePath1);
    canvas.restore();
    // 参数枚举值为 INVERSE_WINDING
    let circlePath2: drawing.Path = new drawing.Path();
    canvas.save();
    canvas.translate(x, 2 * (height + 10));
    canvas.clipRect({
      left: x,
      top: y,
      right: width,
      bottom: height
    });
    circlePath2.addCircle(100, 100, 40, drawing.PathDirection.COUNTER_CLOCKWISE);
    circlePath2.addCircle(150, 100, 40, drawing.PathDirection.CLOCKWISE);
    circlePath2.setFillType(drawing.PathFillType.INVERSE_WINDING);
    canvas.drawPath(circlePath2);
    canvas.restore();
    // 参数枚举值为 INVERSE_EVEN_ODD
    let circlePath3: drawing.Path = new drawing.Path();
    canvas.save();
    canvas.translate(x, 3 * (height + 10));
    canvas.clipRect({
      left: x,
      top: y,
      right: width,
      bottom: height
    });
    circlePath3.addCircle(100, 100, 40, drawing.PathDirection.COUNTER_CLOCKWISE);
    circlePath3.addCircle(150, 100, 40, drawing.PathDirection.CLOCKWISE);
    circlePath3.setFillType(drawing.PathFillType.INVERSE_EVEN_ODD);
    canvas.drawPath(circlePath3);
    canvas.restore();
    console.log('PathSetFillType');
    canvas.detachPen();
  }
}

export class FunctionPathAddOval extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let path: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // 矩形包含负数
    let rect0: common2D.Rect = {
      left: -10,
      top: -20,
      right: 90,
      bottom: 90
    };
    path.addOval(rect0, 10);
    // 矩形包含整数
    let rect1: common2D.Rect = {
      left: 120,
      top: 10,
      right: 205,
      bottom: 90
    };
    path.addOval(rect1, 10);
    // 矩形包含小数
    let rect2: common2D.Rect = {
      left: 230.5,
      top: 10.5,
      right: 320.5,
      bottom: 90.5
    };
    path.addOval(rect2, 10);
    // 矩形的左上角和右上角在一条直线上
    let rect3: common2D.Rect = {
      left: 10,
      top: 110,
      right: 10,
      bottom: 190
    };
    path.addOval(rect3, 10);
    // 矩形的左上角和右上角是同一点
    let rect4: common2D.Rect = {
      left: 110,
      top: 110,
      right: 110,
      bottom: 110
    };
    path.addOval(rect4, 10);
    // pathDirection 不入参
    let rect5: common2D.Rect = {
      left: 210,
      top: 110,
      right: 310,
      bottom: 190
    };
    path.addOval(rect5, 10);
    // pathDirection 枚举值为 CLOCKWISE
    let rect6: common2D.Rect = {
      left: 10,
      top: 210,
      right: 110,
      bottom: 290
    };
    path.addOval(rect6, 10, drawing.PathDirection.CLOCKWISE);
    // pathDirection 枚举值为 COUNTER_CLOCKWISE
    let rect7: common2D.Rect = {
      left: 120,
      top: 210,
      right: 220,
      bottom: 290
    };
    path.addOval(rect7, 10, drawing.PathDirection.COUNTER_CLOCKWISE);
    console.log('PathAddOval');
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

export class FunctionPathRMoveTo extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let path: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // 起点为负数
    path.rMoveTo(-10, -10);
    path.rLineTo(80, 30);
    // 起点为小数
    path.rMoveTo(10.5, 10.5);
    path.rLineTo(100, 10);
    // 起点为整数
    path.rMoveTo(10, 20);
    path.rLineTo(100, 20);
    // 多次使用
    for (let i = 2; i < 100; i++) {
      path.rMoveTo(-200, 7);
      path.rLineTo(200, 7);
    }
    // 起点设置大于屏幕尺寸、极大值
    path.rMoveTo(3000, 3000);
    path.rLineTo(100, 0);
    console.log('PathRMoveTo');
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

export class FunctionPathRLineTo extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let path: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // 设置为负数
    path.rMoveTo(10, 20);
    path.rLineTo(-80, -20);
    // 设置为小数
    path.rMoveTo(10, 30);
    path.rLineTo(100.5, 0.5);
    // 设置为整数
    path.rMoveTo(10, 0);
    path.rLineTo(100, 20);
    // 多次使用
    for (let i = 2; i < 100; i++) {
      path.rMoveTo(200, 7);
      path.rLineTo(-200, 7);
    }
    // 起点设置大于屏幕尺寸、极大值
    path.rMoveTo(0, 10);
    path.rLineTo(3000, 3000);
    console.log('PathRLineTo',)
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

export class FunctionPathRQuadTo extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let path: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // 控制点和目标点入参为小数
    path.rQuadTo(10.5, 0.5, 100.5, 100.5);
    // 控制点和目标点入参为整数
    path.rMoveTo(10, 10);
    path.rQuadTo(100, 100, 200, 100);
    // 控制点和目标点入参为负数
    path.rMoveTo(10, 10);
    path.rQuadTo(-60, -60, -100, -60);
    // 控制点和目标点目标点超出屏幕尺寸，极大值
    path.rMoveTo(10, 10);
    path.rQuadTo(5000, 5000, 10000, 5000);
    console.log('PathRQuadTo');
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

export class FunctionPathRConicTo extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let path: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // ctrlX、ctrlY  控制点坐标为整数
    path.rMoveTo(0, 10);
    path.rConicTo(10, 10, 100, 100, 1);
    // ctrlX、ctrlY  控制点坐标为小数
    path.rMoveTo(0, -100);
    path.rConicTo(10.5, 10.5, 100, 100, 1);
    // ctrlX、ctrlY  控制点坐标为负数
    path.rMoveTo(0, -100);
    path.rConicTo(-10, -10, 100, 100, 1);
    // endX、endY  目标点坐标为整数
    path.rMoveTo(-300, 10);
    path.rConicTo(10, 10, 100, 100, 1);
    // endX、endY  目标点坐标为小数
    path.rMoveTo(0, -100);
    path.rConicTo(0, 0, 100.5, 100.5, 1);
    // endX、endY  目标点坐标为负数
    path.rMoveTo(0, -100);
    path.rConicTo(0, 0, -100, -50, 1);
    // weight = 1
    path.rMoveTo(-100, 160);
    path.rConicTo(0, 0, 100, 100, 1);
    // weight = 0
    path.rMoveTo(0, -100);
    path.rConicTo(0, 0, 100, 100, 0);
    // weight = 0.5
    path.rMoveTo(0, -100);
    path.rConicTo(0, 0, 100, 100, 0.5);
    console.log('PathRConicTo',)
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

export class FunctionPathRCubicTo extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let path: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // ctrlX1、ctrlY1、ctrlX2、ctrlY2、endX、endY传入小数
    path.rMoveTo(0, 10);
    path.rCubicTo(10.5, 10.5, 60.5, 60.5, 100.5, 100.5);
    // ctrlX1、ctrlY1、ctrlX2、ctrlY2、endX、endY传入整数
    path.rMoveTo(0, -100);
    path.rCubicTo(10, 10, 60, 60, 100, 100);
    // 三个点相同
    path.rMoveTo(-180, 10);
    path.rCubicTo(10, 10, 10, 10, 10, 10);
    // 第一个控制点为负数
    path.rMoveTo(100, 10);
    path.rCubicTo(-20, -20, 60, 60, 100, 100);
    // 第二个控制点为负数
    path.rMoveTo(0, -100);
    path.rCubicTo(10, 10, -60, -60, 100, 100);
    // // 目标点为负数
    path.rMoveTo(-220, 100);
    path.rCubicTo(10, 10, 50, 50, -80, -80);
    // 目标点为负数且小于第一个和第二个控制点
    path.rMoveTo(100, 10);
    path.rCubicTo(20, 20, 80, 80, -10, -10);
    // 第一个控制点和目标点相同
    path.rMoveTo(100, 0);
    path.rCubicTo(10, 10, 80, 80, 10, 10);
    // 目标点和第一个控制点超出屏幕之外
    path.rMoveTo(100, 0);
    path.rCubicTo(3000, 3000, 50, 50, 5000, 5000);
    console.log('PathRCubicTo',)
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

export class FunctionPathAddPath extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // 空path
    let addNullPath: drawing.Path = new drawing.Path();
    let nullPath: drawing.Path = new drawing.Path();
    addNullPath.addPath(nullPath);
    canvas.drawPath(addNullPath);
    // 非空path
    let addPath0: drawing.Path = new drawing.Path();
    let path0: drawing.Path = new drawing.Path();
    let rect0: common2D.Rect = {
      left: 10,
      top: 10,
      right: 90,
      bottom: 90
    };
    path0.addRect(rect0);
    addPath0.addPath(path0);
    canvas.drawPath(addPath0);
    // 非单位矩阵，结合矩阵的一些接口使用
    let addPath1: drawing.Path = new drawing.Path();
    let path1: drawing.Path = new drawing.Path();
    let matrix: drawing.Matrix = new drawing.Matrix();
    matrix.setMatrix([1, 0, 0, 0, 1, 0, 0, 0, 1]);
    let rect1: common2D.Rect = {
      left: 110,
      top: 10,
      right: 190,
      bottom: 90
    };
    path1.addRect(rect1);
    addPath1.addPath(path1, matrix);
    canvas.drawPath(addPath1);
    // 非单位矩阵，结合矩阵的一些接口使用
    let addPath2: drawing.Path = new drawing.Path();
    let path2: drawing.Path = new drawing.Path();
    let unitMatrix: drawing.Matrix = new drawing.Matrix();
    unitMatrix.setTranslation(10, 100);
    let rect2: common2D.Rect = {
      left: 210,
      top: 10,
      right: 290,
      bottom: 90
    };
    path2.addRect(rect2);
    addPath2.addPath(path2, unitMatrix);
    canvas.drawPath(addPath2);
    // 参数二不传值
    let addPath3: drawing.Path = new drawing.Path();
    let path3: drawing.Path = new drawing.Path();
    let rect3: common2D.Rect = {
      left: 310,
      top: 10,
      right: 390,
      bottom: 90
    };
    path3.addRect(rect3);
    addPath3.addPath(path3);
    canvas.drawPath(addPath3);
    console.log('PathAddPath');
    canvas.detachPen();
  }
}

export class FunctionPathOffset extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // 空path
    let nullPath: drawing.Path = new drawing.Path();
    nullPath.offset(20, 200);
    // 非空path
    let path0: drawing.Path = new drawing.Path();
    path0.moveTo(10, 200);
    path0.lineTo(90, 200);
    let offsetPath0 = path0.offset(0, 100);
    canvas.drawPath(path0);
    canvas.drawPath(offsetPath0);
    // dx，dy传入负数
    let path1: drawing.Path = new drawing.Path();
    path1.moveTo(110, 200);
    path1.lineTo(190, 200);
    let offsetPath1 = path1.offset(-20, -50);
    canvas.drawPath(path1);
    canvas.drawPath(offsetPath1);
    // dx，dy传入整数
    let path2: drawing.Path = new drawing.Path();
    path2.moveTo(210, 200);
    path2.lineTo(290, 200);
    let offsetPath2 = path2.offset(0, 20);
    canvas.drawPath(path2);
    canvas.drawPath(offsetPath2);
    // // dx，dy传入小数
    let path3: drawing.Path = new drawing.Path();
    path3.moveTo(310, 200);
    path3.lineTo(390, 200);
    let offsetPath3 = path3.offset(20.5, 50.5);
    canvas.drawPath(path3);
    canvas.drawPath(offsetPath3);
    // dx，dy传入0
    let path4: drawing.Path = new drawing.Path();
    path4.moveTo(410, 200);
    path4.lineTo(490, 200);
    let offsetPath4 = path4.offset(0, 0);
    canvas.drawPath(path4);
    canvas.drawPath(offsetPath4);
    console.log('PathOffset');
    canvas.detachPen();
  }
}

export class FunctionPathAddCircle extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let path: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // x y轴坐标点 传入整数
    path.addCircle(100, 100, 50);
    // x y轴坐标点 传入负数
    path.addCircle(-200, -100, 50);
    // x y轴坐标点 传入小数
    path.addCircle(300.5, 100.5, 50);
    // 圆半径 传入整数
    path.addCircle(100, 300, 50);
    // 圆半径 传入负数
    path.addCircle(200, 300, -50);
    // 圆半径 传入小数
    path.addCircle(300, 300, 50.5);
    // 参数二 不传
    path.addCircle(100, 500, 50);
    // 参数二 pathDirection 枚举值
    path.addCircle(200, 500, 50, drawing.PathDirection.CLOCKWISE);
    // 参数二 pathDirection 枚举值
    path.addCircle(300, 500, 50, drawing.PathDirection.COUNTER_CLOCKWISE);
    console.log('PathAddCircle');
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

export class FunctionPathAddPolygon extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    let path: drawing.Path = new drawing.Path();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // 单个点
    let point: common2D.Point[] = [{ x: 100, y: 300 }];
    path.addPolygon(point, true);
    // 多个点（点入参有小数，负数，整数）
    let points: common2D.Point[] = [{ x: 300.5, y: 300.5 }, { x: 500, y: -30 }, { x: 700, y: 300 }];
    path.addPolygon(points, true);
    // close = true;
    path.addPolygon(point, true);
    // close = false;
    path.addPolygon(point, false);
    console.log('PathAddPolygon');
    canvas.drawPath(path);
    canvas.detachPen();
  }
}

export class FunctionPathGetBounds extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // 空Path
    let nullPath: drawing.Path = new drawing.Path();
    let nullPathGetBounds0 = nullPath.op(nullPath, drawing.PathOp.DIFFERENCE);
    // 非空path
    let linePath: drawing.Path = new drawing.Path();
    linePath.moveTo(0, 0);
    linePath.lineTo(150, 150);
    let bounds0 = linePath.getBounds();
    canvas.drawPath(linePath);
    canvas.translate(200, 0);
    let circlePath: drawing.Path = new drawing.Path();
    circlePath.addCircle(100, 100, 50);
    let bounds1 = circlePath.getBounds();
    canvas.drawPath(circlePath);
    canvas.translate(200, 0);
    let rectPath: drawing.Path = new drawing.Path();
    let rect0: common2D.Rect = {
      left: 50,
      top: 50,
      right: 150,
      bottom: 150
    };
    rectPath.addRect(rect0);
    let bounds2 = rectPath.getBounds();
    canvas.drawPath(rectPath);
    console.log('PathGetBounds', nullPathGetBounds0, 'bounds0', bounds0.left, bounds0.top, bounds0.right,
      bounds0.bottom,
      'bounds1', bounds1.left, bounds1.top, bounds1.right, bounds0.bottom, 'bounds2', bounds2.left, bounds2.top,
      bounds2.right, bounds2.bottom);
    canvas.detachPen();
  }
}

export class FunctionPathOp extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    let brush = new drawing.Brush();
    brush.setColor(0XFF00FF00);
    canvas.attachBrush(brush);
    // 空path
    let nullPath0: drawing.Path = new drawing.Path();
    let nullPath1: drawing.Path = new drawing.Path();
    let nullPathOp0 = nullPath1.op(nullPath0, drawing.PathOp.INTERSECT);
    // 非空path
    let rect0: common2D.Rect = {
      left: 100,
      top: 100,
      right: 150,
      bottom: 150
    };
    let x = 0;
    let y = 0;
    let width = 200;
    let height = 200;
    // pathOp 枚举值为差集 DIFFERENCE
    let path0: drawing.Path = new drawing.Path();
    let path1: drawing.Path = new drawing.Path();
    canvas.save();
    canvas.translate(x, y);
    canvas.clipRect({
      left: x,
      top: y,
      right: width,
      bottom: height
    });
    path0.addCircle(100, 100, 50);
    path1.addRect(rect0);
    let pathOp0 = path0.op(path1, drawing.PathOp.DIFFERENCE);
    canvas.drawPath(path0);
    canvas.restore();
    // pathOp 枚举值为交集 INTERSECT
    let path2: drawing.Path = new drawing.Path();
    let path3: drawing.Path = new drawing.Path();
    canvas.save();
    canvas.translate(width, y);
    canvas.clipRect({
      left: x,
      top: y,
      right: width,
      bottom: height
    });
    path2.addCircle(100, 100, 50);
    path3.addRect(rect0);
    let pathOp1 = path2.op(path3, drawing.PathOp.INTERSECT);
    canvas.drawPath(path2);
    canvas.restore();
    // pathOp 枚举值为并集 UNION
    let path4: drawing.Path = new drawing.Path();
    let path5: drawing.Path = new drawing.Path();
    canvas.save();
    canvas.translate(2 * width, y);
    canvas.clipRect({
      left: x,
      top: y,
      right: width,
      bottom: height
    });
    path4.addCircle(100, 100, 50);
    path5.addRect(rect0);
    let pathOp2 = path4.op(path5, drawing.PathOp.UNION);
    canvas.drawPath(path4);
    canvas.restore();
    // pathOp 枚举值为异或 XOR
    let path6: drawing.Path = new drawing.Path();
    let path7: drawing.Path = new drawing.Path();
    canvas.save();
    canvas.translate(x, height);
    canvas.clipRect({
      left: x,
      top: y,
      right: width,
      bottom: height
    });
    path6.addCircle(100, 100, 50);
    path7.addRect(rect0);
    let pathOp3 = path6.op(path7, drawing.PathOp.XOR);
    canvas.drawPath(path6);
    canvas.restore();
    // pathOp 枚举值为反向差集 REVERSE_DIFFERENCE
    let path8: drawing.Path = new drawing.Path();
    let path9: drawing.Path = new drawing.Path();
    canvas.save();
    canvas.translate(width, height);
    canvas.clipRect({
      left: x,
      top: y,
      right: width,
      bottom: height
    });
    path8.addCircle(100, 100, 50);
    path9.addRect(rect0);
    let pathOp4 = path8.op(path9, drawing.PathOp.REVERSE_DIFFERENCE);
    canvas.drawPath(path8);
    canvas.restore();
    console.log('PathOp', nullPathOp0, pathOp0, pathOp1, pathOp2, pathOp3, pathOp4);
    canvas.detachPen();
  }
}

export class FunctionPathGetLength extends TestBase {
  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    pen.setColor(0XFF0000FF);
    pen.setStrokeWidth(5);
    canvas.attachPen(pen);
    // forceClosed 为 true
    let forceClosedPath0: drawing.Path = new drawing.Path();
    forceClosedPath0.arcTo(10, 100, 110, 150, 30, 40);
    let forceClosedLen0 = forceClosedPath0.getLength(true);
    canvas.drawPath(forceClosedPath0);

    let forceClosedPath1: drawing.Path = new drawing.Path();
    forceClosedPath1.addCircle(200, 60, 30);
    let forceClosedLen1 = forceClosedPath1.getLength(true);
    canvas.drawPath(forceClosedPath1);
    // forceClosed 为 false
    let notForceClosedPath0: drawing.Path = new drawing.Path();
    notForceClosedPath0.moveTo(10, 200);
    notForceClosedPath0.lineTo(160, 200);
    let notForceClosedLen0 = notForceClosedPath0.getLength(false);
    canvas.drawPath(notForceClosedPath0);

    let notForceClosedPath1: drawing.Path = new drawing.Path();
    let rect: common2D.Rect = {
      left: 210,
      top: 210,
      right: 310,
      bottom: 310
    };
    notForceClosedPath1.addOval(rect, 10);
    let notForceClosedLen1 = notForceClosedPath1.getLength(false);
    canvas.drawPath(notForceClosedPath1);
    console.log('PathGetLength', 'arc true: ', forceClosedLen0, 'circle true: ', forceClosedLen1, 'line false: ',
      notForceClosedLen0, 'oval false: ', notForceClosedLen1);
    canvas.detachPen();
  }
}
