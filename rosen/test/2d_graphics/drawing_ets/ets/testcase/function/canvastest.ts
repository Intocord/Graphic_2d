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
import { N, OHRandom } from '../../utils/OHRandom';
import globalThis from '../../utils/globalThis'
import ArrayList from '@ohos.util.ArrayList';
import image from '@ohos.multimedia.image';
import { Point } from '@ohos.UiTest';

const TAG = '[BezierBench]';

function createRect(): ArrayList<common2D.Rect> {
  let array = new ArrayList<common2D.Rect>();
  let itemWidth = 100;
  let itemHeight = 50;
  let x = 0;
  let y = 0;
  let right = 0;
  let bottom = 0;
  {
    //左上浮点数，0，右下浮点数，整数
    x = 50.0;
    y = 0;
    right = x + itemWidth * 1.0;
    bottom = y + itemHeight;
    let rect: common2D.Rect = {
      left: x,
      top: y,
      right: right,
      bottom: bottom
    };
    array.add(rect);
  }
  {
    //左上负数，int 类型，右下整数
    x = -50;
    y = 5;
    right = x + itemWidth;
    bottom = itemHeight;
    let rect: common2D.Rect = {
      left: x,
      top: y,
      right: right,
      bottom: bottom
    };
    array.add(rect);
  }
  {
    //右下负数，0
    x = 50;
    y = 50;
    right = -50;
    bottom = 0;
    let rect: common2D.Rect = {
      left: x,
      top: y,
      right: right,
      bottom: bottom
    };
    array.add(rect);
  }
  {
    //左上和右下坐标相等
    x = 150;
    y = 25;
    right = 150;
    bottom = 25;
    let rect: common2D.Rect = {
      left: x,
      top: y,
      right: right,
      bottom: bottom
    };
    array.add(rect);
  }
  {
    //左上和右下的横坐标相等
    x = 150 + itemWidth;
    y = 0;
    right = 150 + itemWidth;
    bottom = 50;
    let rect: common2D.Rect = {
      left: x,
      top: y,
      right: right,
      bottom: bottom
    };

    array.add(rect);
  }
  {
    //左上和右下的纵坐标相等
    x = 150 + itemWidth;
    y = 25;
    right = 150 + itemWidth + itemWidth;
    bottom = 25;
    let rect: common2D.Rect = {
      left: x,
      top: y,
      right: right,
      bottom: bottom
    };
    array.add(rect);
  }
  {
    //左上大于右下
    //左上和右下的纵坐标相等
    x = 150 + itemWidth * 3;
    y = 50;
    right = 150 + itemWidth + itemWidth;
    bottom = 0;
    let rect: common2D.Rect = {
      left: x,
      top: y,
      right: right,
      bottom: bottom
    };
    array.add(rect);
  }
  return array;
}

export class FunctionCanvasDrawRect extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    console.log(TAG, 'draw performance end');
    // 保证性能测试稳定性: 绘制100，100的矩形
    let rect: common2D.Rect = {
      left: 0,
      top: 0,
      right: 100,
      bottom: 100
    };
    for (let i = 0; i < this.testCount_; i++) {
      canvas.drawRect(rect);
    }
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    {
      let rect: common2D.Rect = {
        left: 10,
        top: 10,
        right: 100,
        bottom: 100
      };
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_1)
      canvas.attachPen(pen)
      canvas.drawRect(rect)
      canvas.detachPen()
    }

    {
      let rect: common2D.Rect = {
        left: 15.5,
        top: 110.7,
        right: 235.7,
        bottom: 150.9
      };
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawRect(rect)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let rect: common2D.Rect = {
        left: 2.7,
        top: 175.7,
        right: 450.7,
        bottom: 315.9
      };
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawRect(rect)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let rect: common2D.Rect = {
        left: -150.1,
        top: 250,
        right: 2000.7,
        bottom: 2956.9
      };
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_4)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_4)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawRect(rect)
      canvas.detachPen()
      canvas.detachBrush()
    }
  }

  public async OnTestStability(canvas: drawing.Canvas) {
    for (let i = 0; i < 100000; i++) {
      let rect: common2D.Rect = {
        left: 10,
        top: 10,
        right: 100,
        bottom: 100
      };
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_1)
      canvas.attachPen(pen)
      canvas.drawRect(rect)
      canvas.detachPen()
    }
  }
}

export class FunctionCanvasDrawLine extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    // 保证性能测试稳定性: 绘制（0, 0) (100, 100)的直线
    for (let i = 0; i < this.testCount_; i++) {
      canvas.drawLine(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    }
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_1)
      canvas.attachPen(pen)
      canvas.drawLine(10, 10, 100, 100)
      canvas.detachPen()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawLine(15.5, 110.7, 235.7, 150.9)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawLine(2.7, 175.7, 450.7, 315.9)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_4)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_4)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawLine(-150.1, 250, 2000.7, 2956.9)
      canvas.detachPen()
      canvas.detachBrush()
    }
  }
}

export class FunctionCanvasDrawPath extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    // 保证性能测试稳定性: 绘制半弧的path
    let path: drawing.Path = new drawing.Path();
    path.arcTo(0, 0, 100, 100, 0, 180);
    path.close;
    for (let i = 0; i < this.testCount_; i++) {
      canvas.drawPath(path);
    }
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致

    const path = new drawing.Path();
    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_1)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_1)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)

      path.moveTo(10, 12.5)
      path.lineTo(112, 67.81)
      for (let i = 0; i < 5; i++) {
        path.lineTo(112 + i * 12, 67.81 + i * 23.4)
      }
      path.close()
      canvas.drawPath(path)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      path.reset()
      path.arcTo(323.7, 87.69, 438.3, 195.81, -81, 167.3)
      canvas.drawPath(path)
      path.reset()
      path.arcTo(469.7, 168.69, 537.41, 328.4, -127.36, 36.5)
      canvas.drawPath(path)

      path.reset()
      path.moveTo(500, 563.9)
      path.quadTo(416.3, 376.81, 515.3, 465.81)
      canvas.drawPath(path)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      path.reset()
      path.cubicTo(17.6, 168, 216.9, 316.8, 378.16, 698.4)
      canvas.drawPath(path)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_4)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_4)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      path.reset()
      path.moveTo(2136.47, 6417.4)
      path.lineTo(-57, -30.41)
      canvas.drawPath(path)
      canvas.detachPen()
      canvas.detachBrush()
    }
  }
}

export class FunctionCanvasDrawPoint extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    // 保证性能测试稳定性: 绘制 (10, 10)的点
    for (let i = 0; i < this.testCount_; i++) {
      canvas.drawPoint(10, 10);
    }
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_1)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_1)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawPoint(50, 50)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawPoint(100.6, 86.6)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawPoint(163.6, 110.6)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_4)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_4)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawPoint(-1.5, 168.6)
      canvas.detachPen()
      canvas.detachBrush()
    }
  }
}

export class FunctionCanvasDrawImage extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    // 保证性能测试稳定性: 绘制test_1图片
    let pixelMap: image.PixelMap = globalThis.getInstance().getPixelMap("test_1.jpg")
    for (let i = 0; i < this.testCount_; i++) {
      canvas.drawImage(pixelMap, 0, 0);
    }
  }

  public OnTestFunction(canvas: drawing.Canvas) {

    //接口调用，功能测试.cpu/gpu调用接口一致
    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      canvas.attachPen(pen)
      let pixelMap: image.PixelMap = globalThis.getInstance().getPixelMap("test_1.jpg")
      canvas.drawImage(pixelMap, 0, 0);
      canvas.detachPen()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      let pixelMap: image.PixelMap = globalThis.getInstance().getPixelMap("test_2.jpg")
      canvas.drawImage(pixelMap, 100, 150);
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      let pixelMap: image.PixelMap = globalThis.getInstance().getPixelMap("test_3.jpg")
      canvas.drawImage(pixelMap, 200, 233.97);
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_4)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_4)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      let pixelMap: image.PixelMap = globalThis.getInstance().getPixelMap("test_4.jpg")
      canvas.drawImage(pixelMap, 140, 17.8);
      canvas.detachPen()
      canvas.detachBrush()
    }
  }
}

export class FunctionCanvasDrawCircle extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    // 保证性能测试稳定性: 绘制圆心（200, 200）半径100的圆
    for (let i = 0; i < this.testCount_; i++) {
      canvas.drawCircle(200, 200, 100);
    }
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_1)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_1)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawCircle(10, 10, 50)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawCircle(102.6, 67.6, 60.8)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawCircle(350.6, 238.6, 265.8)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_4)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_4)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawCircle(50.6, 496.6, 67.8)
      canvas.detachPen()
      canvas.detachBrush()
    }
  }
}

export class FunctionCanvasDrawTextBlob extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    // 保证性能测试稳定性: 绘制'textblob'文字
    let text: string = 'textblob';
    const font: drawing.Font = new drawing.Font();
    font.setSize(20);
    const textBlob = drawing.TextBlob.makeFromString(text, font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
    for (let i = 0; i < this.testCount_; i++) {
      canvas.drawTextBlob(textBlob, 0, 0);
    }
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    {
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_1)
      canvas.attachBrush(brush)
      let font: drawing.Font = new drawing.Font();
      let text: string = 'Hello World, This is test code!';
      font.setTypeface(new drawing.Typeface());
      font.enableSubpixel(true);
      let blob: drawing.TextBlob = drawing.TextBlob.makeFromString(text, font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
      canvas.drawTextBlob(blob, 500, 50);
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      let font: drawing.Font = new drawing.Font();
      let text: string = '你好呀,这是测试代码!';
      font.setTypeface(new drawing.Typeface());
      font.enableSubpixel(true)
      font.enableEmbolden(true)
      font.setSize(10)
      let blob: drawing.TextBlob = drawing.TextBlob.makeFromString(text, font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
      canvas.drawTextBlob(blob, 100, 100);
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)

      let font: drawing.Font = new drawing.Font();
      let text: string = 'Hello World,这是测试代码!';
      font.setTypeface(new drawing.Typeface());
      font.enableSubpixel(false)
      font.enableEmbolden(false)
      font.enableLinearMetrics(false)
      font.setSize(30)
      let blob: drawing.TextBlob = drawing.TextBlob.makeFromString(text, font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
      canvas.drawTextBlob(blob, 183.15, 238);

      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_4)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_4)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)

      let font: drawing.Font = new drawing.Font();
      let text: string = 'Hello World,这是测试代码!';
      font.setTypeface(new drawing.Typeface());
      font.enableSubpixel(false)
      font.enableEmbolden(false)
      font.enableLinearMetrics(false)
      font.setSize(5)
      let blob: drawing.TextBlob = drawing.TextBlob.makeFromString(text, font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
      canvas.drawTextBlob(blob, 183.15, 379.4);

      canvas.detachPen()
      canvas.detachBrush()
    }
  }
}

export class FunctionCanvasDrawPixelMapMesh extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    // 保证性能测试稳定性: 绘制1*1PixelMapMesh
    let pixelMap: image.PixelMap = globalThis.getInstance().getPixelMap("test_1.jpg")
    const brush = new drawing.Brush();
    canvas.attachBrush(brush);
    let verts: Array<number> = [100, 100, 200, 100, 150, 200, 200, 200];
    let colors: Array<number> = [0x00ff0088, 0x00ff0088, 0x00ff0088, 0x00ff0088];
    for (let i = 0; i < this.testCount_; i++) {
      canvas.drawPixelMapMesh(pixelMap, 1, 1, verts, 0, null, 0);
    }
    canvas.detachBrush();
  }
}

export class FunctionCanvasDrawColor extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();

  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致

    {
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_2)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawCircle(102.6, 67.6, 60.8)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let rect: common2D.Rect = {
        left: 2.7,
        top: 175.7,
        right: 450.7,
        bottom: 315.9
      };
      let pen = new drawing.Pen();
      this.ApplyPenStyle(pen, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_3)
      canvas.attachPen(pen)
      canvas.attachBrush(brush)
      canvas.drawRect(rect)
      canvas.detachPen()
      canvas.detachBrush()
    }

    {
      let color: common2D.Color = {
        alpha: 255,
        red: 168,
        green: 48,
        blue: 176
      };
      canvas.drawColor(color, drawing.BlendMode.MULTIPLY)
    }

  }
}

export class FunctionCanvasSetMatrix extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();

  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    //单位矩阵
    console.log("CanvasSetMatrix OnTestFunction");
    const itemWidth = 50;
    const itemHeight = 20;
    let x = 100;
    let y = 100;
    let pen = new drawing.Pen();
    let matrix = new drawing.Matrix();
    matrix.setMatrix([1, 0, 0, 0, 1, 0, 0, 0, 1]);
    canvas.setMatrix(matrix);
    canvas.attachPen(pen);

    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });
    //矩阵乘法
    let matrix1 = new drawing.Matrix();
    matrix1.setMatrix([1, 0, 0, 0, 2, 0, 0, 0, 1]);
    let matrix2 = new drawing.Matrix();
    matrix2.setMatrix([1, 0, 0, 0, 1.5, 0, 0, 0, 1]);
    matrix2.preConcat(matrix);
    canvas.setMatrix(matrix2);
    pen.setColor(0xFF, 0xFF, 0x00, 0xFF);
    canvas.attachPen(pen);
    // x += itemWidth;
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });

    //矩阵重置为单位矩阵
    canvas.resetMatrix();
    x += itemWidth;
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });

    x += itemWidth;
    matrix.setRotation(45, 0, 0);
    canvas.setMatrix(matrix);
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });

    x += itemWidth;
    matrix.setScale(2, 1, 0, 0);
    canvas.setMatrix(matrix);
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });

    x += itemWidth;
    matrix.setTranslation(0, 20);
    canvas.setMatrix(matrix);
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });
    canvas.detachPen();
  }
}

export class FunctionCanvasIsClipEmpty extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();

  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    console.log("CanvasIsClipEmpty OnTestFunction");
    canvas.isClipEmpty();
    console.log("CanvasIsClipEmpty ", canvas.isClipEmpty() == false ? "符合预期为false" : "不符合预期为true");

    canvas.clipRect({
      left: 0,
      top: 0,
      right: 0,
      bottom: 0
    });
    canvas.isClipEmpty();
    console.log("CanvasIsClipEmpty ", canvas.isClipEmpty() == true ? "符合预期为true" : "不符合预期为false");

  }
}

export class FunctionCanvasClipRoundRect1 extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    //左上角浮点数，右下角浮点数，左上右下左边相等
    const itemWidth = 50;
    const itemHeight = 20;
    let x = 100.0;
    let y = 100.0;
    console.log("CanvasClipRoundRect OnTestFunction");
    let rect = {
      left: x,
      top: y,
      right: x,
      bottom: y
    };
    let xRadii = 0;
    let yRadii = 0;
    let roundRect = new drawing.RoundRect(rect, xRadii, yRadii);
    canvas.clipRoundRect(roundRect);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRoundRect2 extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    //左上角= 0，右下角浮点数，左上右下不左边相等
    const itemWidth = 50;
    const itemHeight = 20;
    let x = 0;
    let y = 0;
    console.log("CanvasClipRoundRect OnTestFunction");
    let rect = {
      left: x,
      top: y,
      right: x + itemWidth,
      bottom: y + itemHeight
    };
    let xRadii = -1.5;
    let yRadii = -1;
    let roundRect = new drawing.RoundRect(rect, xRadii, yRadii);
    canvas.clipRoundRect(roundRect);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRoundRect3 extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // 左上角= 负数，右下角负数，左上右下不左边相等
    const itemWidth = 50;
    const itemHeight = 20;
    let x = -5;
    let y = 0;
    console.log("CanvasClipRoundRect OnTestFunction");
    let rect = {
      left: x,
      top: y,
      right: x + itemWidth,
      bottom: y + itemHeight
    };
    let xRadii = 0;
    let yRadii = 0;
    let roundRect = new drawing.RoundRect(rect, xRadii, yRadii);
    canvas.clipRoundRect(roundRect);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRoundRect4 extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // 左上角= int类型，右下角负数，左上右下不左边相等
    const itemWidth = 50;
    const itemHeight = 20;
    let x = 50;
    let y = 20;
    console.log("CanvasClipRoundRect OnTestFunction");
    let rect = {
      left: x,
      top: y,
      right: -itemWidth,
      bottom: -itemHeight
    };
    let xRadii = 0;
    let yRadii = 0;
    let roundRect = new drawing.RoundRect(rect, xRadii, yRadii);
    canvas.clipRoundRect(roundRect);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRoundRect5 extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // 左上右下相等
    let x = 50;
    let y = 20;
    console.log("CanvasClipRoundRect OnTestFunction");
    let rect = {
      left: x,
      top: y,
      right: x,
      bottom: y
    };
    let xRadii = 0;
    let yRadii = 0;
    let roundRect = new drawing.RoundRect(rect, xRadii, yRadii);
    canvas.clipRoundRect(roundRect);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRoundRect6 extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // ，左上大于右下
    let x = 50;
    let y = 20;
    console.log("CanvasClipRoundRect OnTestFunction");
    let rect = {
      left: x,
      top: y,
      right: x - 10,
      bottom: y - 10
    };
    let xRadii = 0;
    let yRadii = 0;
    let roundRect = new drawing.RoundRect(rect, xRadii, yRadii);
    canvas.clipRoundRect(roundRect);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRoundRect7 extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // ，xrad,yrad 浮点数
    let x = 50;
    let y = 20;
    console.log("CanvasClipRoundRect OnTestFunction");
    let rect = {
      left: x,
      top: y,
      right: x + 100,
      bottom: y + 50
    };
    let xRadii = 5.0;
    let yRadii = 10.0;
    let roundRect = new drawing.RoundRect(rect, xRadii, yRadii);
    canvas.clipRoundRect(roundRect);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRoundRect8 extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // xrad 负数,yrad 大于矩形的高
    let x = 50;
    let y = 20;
    console.log("CanvasClipRoundRect OnTestFunction");
    let rect = {
      left: x,
      top: y,
      right: x + 100,
      bottom: y + 50
    };
    let xRadii = -3;
    let yRadii = y + 5;
    let roundRect = new drawing.RoundRect(rect, xRadii, yRadii);
    canvas.clipRoundRect(roundRect);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRoundRect9 extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // xrad 大于矩形的高,yrad 负数
    let x = 50;
    let y = 20;
    console.log("CanvasClipRoundRect OnTestFunction");
    let rect = {
      left: x,
      top: y,
      right: x + 100,
      bottom: y + 50
    };
    let xRadii = x + 10;
    let yRadii = -5;
    let roundRect = new drawing.RoundRect(rect, xRadii, yRadii);
    canvas.clipRoundRect(roundRect);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRoundRect10 extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // clip INTERSECT
    let x = 50;
    let y = 20;
    console.log("CanvasClipRoundRect OnTestFunction");
    let rect = {
      left: x,
      top: y,
      right: x + 100,
      bottom: y + 50
    };
    let xRadii = 4;
    let yRadii = 2;
    let roundRect = new drawing.RoundRect(rect, xRadii, yRadii);
    canvas.clipRoundRect(roundRect, drawing.ClipOp.INTERSECT);
    x += 30;
    y += 5;
    let rect1 = {
      left: x,
      top: y,
      right: x + 100,
      bottom: y + 50
    };
    let roundRect1 = new drawing.RoundRect(rect1, xRadii, yRadii);
    canvas.clipRoundRect(roundRect1, drawing.ClipOp.INTERSECT);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRoundRect11 extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // clip DIFFERENCE
    let x = 50;
    let y = 20;
    console.log("CanvasClipRoundRect OnTestFunction");
    let rect = {
      left: x,
      top: y,
      right: x + 100,
      bottom: y + 50
    };
    let xRadii = 4;
    let yRadii = 2;
    let roundRect = new drawing.RoundRect(rect, xRadii, yRadii);
    canvas.clipRoundRect(roundRect, drawing.ClipOp.INTERSECT);
    x += 30;
    y += 5;
    let rect1 = {
      left: x,
      top: y,
      right: x + 100,
      bottom: y + 50
    };
    let roundRect1 = new drawing.RoundRect(rect1, xRadii, yRadii);
    canvas.clipRoundRect(roundRect1, drawing.ClipOp.DIFFERENCE);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRoundRect extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // clip DIFFERENCE
    let x = 50;
    let y = 20;
    console.log("CanvasClipRoundRect OnTestFunction");
    let rect = {
      left: x,
      top: y,
      right: x + 100,
      bottom: y + 50
    };
    let xRadii = 4;
    let yRadii = 2;
    let roundRect = new drawing.RoundRect(rect, xRadii, yRadii);
    canvas.clipRoundRect(roundRect, drawing.ClipOp.INTERSECT, true);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRegion1 extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // clip region ,空region
    console.log("CanvasClipRegion OnTestFunction");
    let region = new drawing.Region();
    canvas.clipRegion(region);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRegion2 extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // clip region
    let x = 50;
    let y = 20;
    console.log("CanvasClipRegion OnTestFunction");
    let region = new drawing.Region();
    region.setRect(x, y, x + 100, y + 50);
    canvas.clipRegion(region, drawing.ClipOp.DIFFERENCE);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRegion3 extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // clip region
    let x = 50;
    let y = 20;
    console.log("CanvasClipRegion OnTestFunction");
    let region = new drawing.Region();
    region.setRect(x, y, x + 100, y + 50);
    canvas.clipRegion(region, drawing.ClipOp.INTERSECT);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasClipRegion extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // clip region
    let x = 50;
    let y = 20;
    console.log("CanvasClipRegion OnTestFunction");
    let region = new drawing.Region();
    region.setRect(x, y, x + 100, y + 50);
    canvas.clipRegion(region);
    let brush = new drawing.Brush();
    canvas.drawBackground(brush);
  }
}

export class FunctionCanvasDrawArc extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // clip region
    let x = 50;
    let y = 20;
    console.log("CanvasDrawArc OnTestFunction");
    let rects = createRect();
    let startAngle = [50.0, 0, -50, 100, 360];
    let sweepAngle = [15.0, 0, -15, 30, 360];
    canvas.attachPen(new drawing.Pen());
    for (let j = 0; j < rects.length; j++) {
      canvas.drawArc(rects[j], startAngle[0], sweepAngle[0]);
    }
    //浮点数，0，负数，int（startAngle大于sweepAngle角度），角度360（startAngle与sweepAngle角度相等）
    for (let j = 0; j < startAngle.length; j++) {
      let rect: common2D.Rect = {
        left: 100 + 50 * j,
        top: 250,
        right: 150 + 50 * j,
        bottom: 300
      };
      canvas.drawArc(rect, startAngle[j], sweepAngle[3]);
    }
    //浮点数，0，负数，int，角度360
    for (let j = 0; j < startAngle.length; j++) {
      let rect: common2D.Rect = {
        left: 100 + 50 * j,
        top: 300,
        right: 150 + 50 * j,
        bottom: 350
      };
      canvas.drawArc(rect, startAngle[0], sweepAngle[j]);
    }
  }
}

export class FunctionCanvasDrawRoundRect extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // clip region
    let x = 50;
    let y = 20;
    console.log("CanvasDrawRoundRect OnTestFunction");
    let rects = createRect();

    let xRadii = [10.0, 0, -10, 10, 50];
    let yRadii = [10.0, 0, -10, 10, 50];
    // canvas.attachPen(new drawing.Pen());
    for (let j = 0; j < rects.length; j++) {
      let roundRect = new drawing.RoundRect(rects[j], xRadii[0], yRadii[0]);
      canvas.drawRoundRect(roundRect);
    }
    //浮点数，0，负数，int类型，大于/等于矩形的宽
    for (let j = 0; j < xRadii.length; j++) {
      let rect: common2D.Rect = {
        left: 100 + 50 * j,
        top: 250,
        right: 150 + 50 * j,
        bottom: 300
      };
      let roundRect = new drawing.RoundRect(rect, xRadii[j], yRadii[0]);
      canvas.drawRoundRect(roundRect);
    }
    //浮点数，0，负数，int类型，大于/等于矩形的高
    for (let j = 0; j < yRadii.length; j++) {
      let rect: common2D.Rect = {
        left: 100 + 50 * j,
        top: 300,
        right: 150 + 50 * j,
        bottom: 350
      };
      let roundRect = new drawing.RoundRect(rect, xRadii[0], yRadii[j]);
      canvas.drawRoundRect(roundRect);
    }
  }
}

export class FunctionCanvasGetLocalClipBounds extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一
    // clip region
    console.log("CanvasGetLocalClipBounds OnTestFunction");
    let rect = canvas.getLocalClipBounds();
    let rects = createRect();
    console.log("CanvasGetLocalClipBounds default rect" + rect.left, rect.top, rect.right, rect.bottom);
    for (let j = 0; j < rects.length; j++) {
      canvas.save();
      canvas.clipRect(rects[j]);
      rect = canvas.getLocalClipBounds();
      canvas.restore();
      console.log("CanvasGetLocalClipBounds,rect:" + rects[j].left, rects[j].top, rects[j].right,
        rects[j].bottom + "," +
          "resultRect:" + rect.left, rect.top, rect.right, rect.bottom);
    }
  }
}

export class FunctionCanvasGetTotalMatrix extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();

  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    //单位矩阵
    console.log("CanvasGetTotalMatrix OnTestFunction");
    const itemWidth = 50;
    const itemHeight = 20;
    let x = 100;
    let y = 100;
    let pen = new drawing.Pen();
    let matrix = new drawing.Matrix();
    matrix.setMatrix([1, 0, 0, 0, 1, 0, 0, 0, 1]);
    canvas.setMatrix(matrix);
    let matrixR = canvas.getTotalMatrix();
    console.log("CanvasGetTotalMatrix setMatrix:", matrix.getAll()[0], matrix.getAll()[1], matrix.getAll()[2],
      matrix.getAll()[3], matrix.getAll()[4], matrix.getAll()[5], matrix.getAll()[6], matrix.getAll()[7],
      matrix.getAll()[8]);
    if (matrixR != undefined) {
      matrixR.reset();
      console.log("CanvasGetTotalMatrix getMatrix 1111");
      console.log("CanvasGetTotalMatrix getMatrix", matrixR.getValue(0));
    } else {
      console.log("CanvasGetTotalMatrix getMatrix failed");
    }

    canvas.attachPen(pen);

    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });
    //矩阵乘法
    let matrix1 = new drawing.Matrix();
    matrix1.setMatrix([1, 0, 0, 0, 2, 0, 0, 0, 1]);
    matrix.setMatrix([1, 0, 0, 0, 1.5, 0, 0, 0, 1]);
    matrix.preConcat(matrix1);
    canvas.setMatrix(matrix);
    matrixR = canvas.getTotalMatrix();
    console.log("CanvasGetTotalMatrix setMatrix:", matrix.getAll()[0], matrix.getAll()[1], matrix.getAll()[2],
      matrix.getAll()[3], matrix.getAll()[4], matrix.getAll()[5], matrix.getAll()[6], matrix.getAll()[7],
      matrix.getAll()[8]);
    console.log("CanvasGetTotalMatrix getMatrix", matrixR.getAll()[0], matrixR.getAll()[1], matrixR.getAll()[2],
      matrixR.getAll()[3],
      matrixR.getAll()[4], matrixR.getAll()[5], matrixR.getAll()[6], matrixR.getAll()[7], matrixR.getAll()[8]);
    pen.setColor(0xFF, 0xFF, 0x00, 0xFF);
    canvas.attachPen(pen);
    // x += itemWidth;
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });

    //矩阵重置为单位矩阵
    canvas.resetMatrix();
    matrixR = canvas.getTotalMatrix();
    console.log("CanvasGetTotalMatrix 单位矩阵 getMatrix", matrixR[0], matrixR[1], matrixR[2], matrixR[3], matrixR[4],
      matrixR[5], matrixR[6], matrixR[7], matrixR[8]);
    x += itemWidth;
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });

    x += itemWidth;
    matrix.setRotation(45, 0, 0);
    canvas.setMatrix(matrix);
    matrixR = canvas.getTotalMatrix();
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });
    console.log("CanvasGetTotalMatrix setMatrix:", matrix.getAll()[0], matrix.getAll()[1], matrix.getAll()[2],
      matrix.getAll()[3], matrix.getAll()[4], matrix.getAll()[5], matrix.getAll()[6], matrix.getAll()[7],
      matrix.getAll()[8]);
    console.log("CanvasGetTotalMatrix getMatrix", matrixR.getAll()[0], matrixR.getAll()[1], matrixR.getAll()[2],
      matrixR.getAll()[3],
      matrixR.getAll()[4], matrixR.getAll()[5], matrixR.getAll()[6], matrixR.getAll()[7], matrixR.getAll()[8]);
    x += itemWidth;
    matrix.setScale(2, 1, 0, 0);
    canvas.setMatrix(matrix);
    matrixR = canvas.getTotalMatrix();
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });
    console.log("CanvasGetTotalMatrix setMatrix:", matrix.getAll()[0], matrix.getAll()[1], matrix.getAll()[2],
      matrix.getAll()[3], matrix.getAll()[4], matrix.getAll()[5], matrix.getAll()[6], matrix.getAll()[7],
      matrix.getAll()[8]);
    console.log("CanvasGetTotalMatrix getMatrix", matrixR.getAll()[0], matrixR.getAll()[1], matrixR.getAll()[2],
      matrixR.getAll()[3],
      matrixR.getAll()[4], matrixR.getAll()[5], matrixR.getAll()[6], matrixR.getAll()[7], matrixR.getAll()[8]);
    x += itemWidth;
    matrix.setTranslation(0, 20);
    canvas.setMatrix(matrix);
    matrixR = canvas.getTotalMatrix();
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });
    console.log("CanvasGetTotalMatrix setMatrix:", matrix.getAll()[0], matrix.getAll()[1], matrix.getAll()[2],
      matrix.getAll()[3], matrix.getAll()[4], matrix.getAll()[5], matrix.getAll()[6], matrix.getAll()[7],
      matrix.getAll()[8]);
    console.log("CanvasGetTotalMatrix getMatrix", matrixR.getAll()[0], matrixR.getAll()[1], matrixR.getAll()[2],
      matrixR.getAll()[3],
      matrixR.getAll()[4], matrixR.getAll()[5], matrixR.getAll()[6], matrixR.getAll()[7], matrixR.getAll()[8]);
    canvas.detachPen();
  }
}

export class FunctionCanvasConcatMatrix extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();

  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    //单位矩阵
    console.log("CanvasConcatMatrix OnTestFunction");
    const itemWidth = 50;
    const itemHeight = 20;
    let x = 100;
    let y = 100;
    let pen = new drawing.Pen();
    let matrix = new drawing.Matrix();
    matrix.setMatrix([1, 0, 0, 0, 1, 0, 0, 0, 1]);
    canvas.setMatrix(matrix);

    canvas.attachPen(pen);
    //为了与下面（//canvas本身是单位矩阵,单位矩阵）保持一点区别
    canvas.drawRect({
      left: x - 5,
      top: y - 5,
      right: itemWidth + x,
      bottom: itemHeight + y
    });

    //canvas本身是单位矩阵,单位矩阵
    canvas.concatMatrix(matrix);
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });

    //canvas本身是单位矩阵,非单位矩阵结合矩阵的接口一起使用
    canvas.resetMatrix();
    let matrix1 = new drawing.Matrix();
    matrix1.setTranslation(100, 0);
    canvas.concatMatrix(matrix1);

    pen.setColor(0xFF, 0xFF, 0x00, 0xFF);
    canvas.attachPen(pen);
    // x += itemWidth;
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });

    y = 200;
    canvas.setMatrix(matrix);
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });
    //矩阵重置为非单位矩阵
    canvas.setMatrix(matrix1);
    canvas.concatMatrix(matrix);
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });

    canvas.setMatrix(matrix1);
    canvas.concatMatrix(matrix1);
    canvas.drawRect({
      left: x,
      top: y,
      right: itemWidth + x,
      bottom: itemHeight + y
    });
    canvas.detachPen();
  }
}

function createPath(): ArrayList<drawing.Path> {
  let arrayList = new ArrayList<drawing.Path>();
  let x = 100;
  let y = 100;
  let width = 100;
  let height = 100;
  let space = 10;
  {
    let path = new drawing.Path();
    path.moveTo(x, y);
    path.lineTo(x + width, y + height);
    arrayList.add(path);
    x += width + space;
  }
  {
    let path = new drawing.Path();
    path.moveTo(x, y);
    path.quadTo(110, 120, 130, 140);
    arrayList.add(path);
    x += width + space;
  }

  {
    let path = new drawing.Path();
    path.moveTo(x, y);
    path.addCircle(x, y, 10);
    arrayList.add(path);
    x += width + space;
  }
  return arrayList;

}

export class FunctionCanvasDrawShadow extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();

  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    console.log("CanvasDrawShadow OnTestFunction");
    let x = 100;
    let y = 100;
    let pen = new drawing.Pen();
    canvas.attachPen(pen);
    let paths = createPath();

    let offsetZ = [3.0, 10, -5];

    let position = [3.0, 10, -5];
    let positions = new ArrayList<common2D.Point3d>();
    for (let j = 0; j < offsetZ.length; j++) {
      let p: common2D.Point3d = { x: 100, y: 100, z: position[j] };
      positions.add(p);
    }
    let lightRadius = [3.0, 10, -5, 0];
    let ambientColor: common2D.Color = {
      alpha: 0xFF,
      red: 0xF1,
      green: 0xF1,
      blue: 0x00
    };
    let spotColor = {
      alpha: 0xFF,
      red: 0xF1,
      green: 0xF1,
      blue: 0x00
    };

    let flags = [drawing.ShadowFlag.NONE, drawing.ShadowFlag.TRANSPARENT_OCCLUDER, drawing.ShadowFlag.GEOMETRIC_ONLY,
      drawing.ShadowFlag.ALL];
    for (let j = 0; j < paths.length; j++) {
      canvas.drawPath(paths[j]);
      let offset: common2D.Point3d = { x: x - 100, y: y, z: offsetZ[0] };
      canvas.drawShadow(paths[j], offset, positions[0], lightRadius[0], ambientColor, spotColor, flags[0]);
    }
    x = 0;
    y = 200;
    for (let j = 0; j < offsetZ.length; j++) {
      let path = new drawing.Path();
      path.moveTo(x, y);
      path.quadTo((x += 110), y + 30, (x += 40), y + 60);
      canvas.drawPath(path);
      let offset: common2D.Point3d = { x: 100, y: y, z: offsetZ[j] };
      canvas.drawShadow(path, offset, positions[0], lightRadius[0], ambientColor, spotColor, flags[0]);
    }

    x = 0;
    y = 300;
    for (let j = 0; j < position.length; j++) {
      let path = new drawing.Path();
      path.moveTo(x, y);
      path.quadTo((x += 110), y + 30, (x += 40), y + 60);
      canvas.drawPath(path);
      let offset: common2D.Point3d = { x: x, y: y, z: offsetZ[j] };
      let p: common2D.Point3d = { x: x - 100, y: y, z: offsetZ[j] };

      canvas.drawShadow(path, offset, p, lightRadius[0], ambientColor, spotColor, flags[0]);
    }

    x = 0;
    y = 400;
    for (let j = 0; j < lightRadius.length; j++) {
      let path = new drawing.Path();
      path.moveTo(x, y);
      path.quadTo((x += 110), y + 30, (x += 40), y + 60);
      canvas.drawPath(path);
      let offset: common2D.Point3d = { x: x, y: y, z: offsetZ[0] };
      let p: common2D.Point3d = { x: x - 100, y: y, z: offsetZ[0] };

      canvas.drawShadow(path, offset, p, lightRadius[j], ambientColor, spotColor, flags[0]);
    }

    x = 0;
    y = 500;
    for (let j = 0; j < flags.length; j++) {
      let path = new drawing.Path();
      path.moveTo(x, y);
      path.quadTo((x += 110), y + 30, (x += 40), y + 60);
      canvas.drawPath(path);
      let offset: common2D.Point3d = { x: x, y: y, z: offsetZ[0] };
      let p: common2D.Point3d = { x: x - 100, y: y, z: offsetZ[0] };

      canvas.drawShadow(path, offset, p, lightRadius[0], ambientColor, spotColor, flags[j]);
    }
  }
}

export class FunctionCanvasDrawBackground extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();

  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    console.log("CanvasDrawBackground OnTestFunction");
    let x = 0;
    let y = 0;
    let width = 100;
    let height = 100;
    let brush = new drawing.Brush();
    canvas.save();
    canvas.clipRect({
      left: x,
      top: y,
      right: (x += width + 10),
      bottom: y + height
    });
    canvas.drawBackground(brush);
    canvas.restore();
    canvas.save();
    canvas.clipRect({
      left: x,
      top: y,
      right: (x += width + 10),
      bottom: y + height
    });
    brush.setColor(0xFF, 0xFF, 0xFF, 0);
    canvas.drawBackground(brush);
    canvas.restore();
    canvas.save();
    let colors = [0xFF0000FF, 0xFF000000];
    let pos = [0.1, 1.0];
    let shadowEffect =
      drawing.ShaderEffect.createRadialGradient({ x: x + 50, y: y + 50 }, 50, colors, drawing.TileMode.CLAMP, pos);
    brush.setShaderEffect(shadowEffect);
    canvas.clipRect({
      left: x,
      top: y,
      right: (x += width + 10),
      bottom: y + height
    });
    canvas.drawBackground(brush);
    canvas.restore();
  }
}

export class FunctionCanvasDrawPoints extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();

  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    console.log("CanvasDrawPoints OnTestFunction");
    let x = 50;
    let y = 50;
    let width = 100;
    let height = 100;
    let pts: Array<common2D.Point> = new Array();
    let pen = new drawing.Pen();
    pen.setStrokeWidth(4);
    canvas.attachPen(pen);
    //数组为空
    canvas.drawPoints(pts);
    pts = new Array(1);
    pts[0] = { x: x, y: y };
    //数组中传入一个点
    canvas.drawPoints(pts);
    y += height;
    x = 0;
    //数组中传入多个点,mode不传参验证
    pts = [{ x: x += width, y: y }, { x: x += width, y: y }, { x: x += width, y: y }, { x: x += width, y: y },
      { x: x += width, y: y }];
    canvas.drawPoints(pts);
    let modes = [drawing.PointMode.POINTS, drawing.PointMode.LINES, drawing.PointMode.POLYGON];
    //mode,枚举值覆盖验证
    for (let j = 0; j < modes.length; j++) {
      y += height;
      x = 0;
      pts = [{ x: x += width, y: y }, { x: x += width, y: y }, { x: x += width, y: y }, { x: x += width, y: y },
        { x: x += width, y: y }];
      canvas.drawPoints(pts, modes[j]);
    }
    canvas.detachPen();
  }
}

export class FunctionCanvasDrawNestedRoundRect extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();

  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    console.log("CanvasDrawNestedRoundRect OnTestFunction");
    let pen = new drawing.Pen();
    pen.setStrokeWidth(4);
    canvas.attachPen(pen);
    let x = 50;
    let y = 50;
    let width = 100;
    let height = 100;
    let rects = createRect();
    for (let j = 0; j < rects.length; j++) {
      let roundRect = new drawing.RoundRect(rects[j], 5, 4);
      canvas.drawNestedRoundRect(roundRect, roundRect);
    }
    {
      //outer 为空
      y += 100;
      x = 50;
      let rect = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      let rect1 = {
        left: 0,
        top: 0,
        right: 0,
        bottom: 0
      };
      let roundOutRect = new drawing.RoundRect(rect1, 5, 4);
      let roundRect = new drawing.RoundRect(rect, 5, 4);
      canvas.drawNestedRoundRect(roundOutRect, roundRect);
    }
    {
      //outer 和inner相等
      y += 110;
      x = 50;
      let rect = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      let roundRect = new drawing.RoundRect(rect, 5, 4);
      let roundOutRect = new drawing.RoundRect(rect, 5, 4);
      canvas.drawNestedRoundRect(roundOutRect, roundRect);
    }

    {
      //outer和inner不相等
      y += 110;
      x = 50;
      let rect = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      x += 5;
      let rect1 = {
        left: x,
        top: y,
        right: x + width,
        bottom: y + height
      };
      let roundRect = new drawing.RoundRect(rect, 5, 4);
      let roundOutRect = new drawing.RoundRect(rect1, 5, 4);
      canvas.drawNestedRoundRect(roundOutRect, roundRect);
    }
    canvas.detachPen();
  }
}

