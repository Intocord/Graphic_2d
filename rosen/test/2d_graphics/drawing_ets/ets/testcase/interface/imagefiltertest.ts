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
import image from '@ohos.multimedia.image';

const TAG = '[BezierBench]';

function setPen(color: common2D.Color, width:number) {
  let pen = new drawing.Pen();
  pen.setAntiAlias(true);
  pen.setColor(color); // 设置笔的颜色
  pen.setStrokeWidth(width); // 设置笔的宽度
  pen.setJoinStyle(drawing.JoinStyle.ROUND_JOIN); // 设置线的连接样式为圆角
  return pen;
}

function setPath(startX:number, startY:number) {
  const path = new drawing.Path();
  path.moveTo(startX, startY);
  path.lineTo(startX + 50, startY); // 矩形宽度的一半
  path.lineTo(startX + 50, startY + 100);
  path.lineTo(startX, startY + 100);
  path.close(); // 关闭路径
  return path;
}

export class FunctionImageFilterCreateComposeImageFilter extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas) {
    let blurSigmaX = 10.0;
    let blurSigmaY = 10.0;

    // 创建模糊图像滤镜
    let blurFilter = drawing.ImageFilter.createBlurImageFilter(blurSigmaX, blurSigmaY, drawing.TileMode.CLAMP, null);

    // 创建颜色滤波器以去掉红色
    let colorMatrix:Array<number> = [
      0, 0, 0, 0, 0,  // 红色通道的输出
      0, 1, 0, 0, 0,  // 绿色通道的输出保持不变
      0, 0, 1, 0, 0,  // 蓝色通道的输出保持不变
      0, 0, 0, 1, 0   // alpha 通道保持不变
    ]

    let redRemovalFilter = drawing.ColorFilter.createMatrixColorFilter(colorMatrix);
    let colorFilter = drawing.ImageFilter.createFromColorFilter(redRemovalFilter, null);

    // 设置组合滤波器
    let composedImageFilter = drawing.ImageFilter.createComposeImageFilter(colorFilter, blurFilter);
    if (!composedImageFilter) {
      console.log("ImageFilterCreateComposeImageFilter::OnTestFunction: Failed to create composed filter");
      return;
    }
    let color: common2D.Color = { alpha: 0xFF, red: 0x00, green: 0x00, blue: 0x00 };
    // 创建画笔
    let blackPen = setPen(color, 2); // 黑色
    let redBrush = new drawing.Brush();
    redBrush.setColor(0xFF, 0xFF, 0x00, 0x00); // 红色
    let greenBrush =  new drawing.Brush();
    greenBrush.setColor(0xFF, 0x00, 0xFF, 0x00); // 绿色

    // 创建路径
    let startX = 50;
    let startY= 50;
    let initialRedPath = setPath(startX, startY);
    let initialGreenPath = setPath(startX + 50, startY); // 绿色矩形的起始位置

    // 画原始矩形（红色和绿色）
    canvas.attachBrush(redBrush);
    canvas.attachPen(blackPen);
    canvas.drawPath(initialRedPath);
    canvas.attachBrush(greenBrush);
    canvas.drawPath(initialGreenPath);

    // 为了对比比较直观,需要对红绿色部分都应用组合滤波器
    let startX2 = 200;
    let startY2 = 50;
    let blurredRedPath = setPath(startX2, startY);// 红色矩形的起始位置
    redBrush.setImageFilter(composedImageFilter); // 对红色部分应用组合滤波器
    canvas.attachBrush(redBrush);
    canvas.attachPen(blackPen);
    canvas.drawPath(blurredRedPath);

    let unchangedGreenPath = setPath(startX2 + 50, startY); // 绿色矩形的起始位置
    greenBrush.setImageFilter(composedImageFilter);// 对绿色部分应用组合滤波器
    canvas.attachBrush(greenBrush);
    canvas.drawPath(unchangedGreenPath);
  }
}

export class FunctionImageFilterCreateOffsetImageFilter extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    // 设置偏移量
    let dx = 15.0; // x 方向偏移 15 像素
    let dy = 10.0; // y 方向偏移 10 像素

    // 创建一个矩形，定义 offset 的应用区域
    let cropRect = {left:200,  top: 100, right:250,  bottom:200};
    // 创建一个输入图像滤
    let blurSigmaX = 10.0;
    let blurSigmaY = 10.0;
    let inputFilter = drawing.ImageFilter.createBlurImageFilter(blurSigmaX, blurSigmaY, drawing.TileMode.CLAMP, null);
    // 创建偏移图像滤镜
    let offsetFilter = drawing.ImageFilter.createOffsetImageFilter(dx, dy, inputFilter, cropRect);
    // 检查滤镜是否创建成功
    if (offsetFilter == null) {
      console.log("ImageFilterCreateOffsetImageFilter::OnTestFunction: Failed to create render effect");
      return;
    }

    // 创建画笔
    let color:common2D.Color ={ alpha: 0xFF, red: 0x00, green: 0x00, blue: 0x00 };
    let blackPen = setPen(color, 2); // 黑色
    let redBrush = new drawing.Brush();
    redBrush.setColor(0xFF, 0xFF, 0x00, 0x00);// 红色

    // 创建路径
    let startX = 50, startY = 100;
    let redPath = setPath(startX, startY);

    // 在画布上绘制原始矩形（红色）
    canvas.attachBrush(redBrush);
    canvas.attachPen(blackPen);
    canvas.drawPath(redPath);

    // 应用偏移滤镜并绘制结果
    // 画一个同大小的矩形
    let startX2 = 200;
    let startY2 = 100;
    let otherPath = setPath(startX2, startY2);

    redBrush.setImageFilter(offsetFilter);// 对红色矩形应用偏移图像滤波器
    canvas.attachBrush(redBrush);
    canvas.attachPen(blackPen);
    canvas.drawPath(otherPath);
  }
}

export class FunctionImageFilterCreateShaderImageFilter extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //红色的矩形通过绿色渲染的手段变成红色
    //创建绿色的图像滤镜
    let shaderEffect = drawing.ShaderEffect.createColorShader(0xFF00FF00);

    // 创建一个矩形，定义 Shader 的应用区域
    let cropRect = {left:200,  top: 100, right:250,  bottom:200};

    // 创建一个 RenderEffect
    let renderEffect =  drawing.ImageFilter.createShaderImageFilter(shaderEffect, cropRect);
    // 检查 RenderEffect 是否创建成功
    if (!renderEffect) {
      console.log("ImageFilterCreateShaderImageFilter::OnTestFunction: Failed to create render effect");
      return;
    }

    // 创建画笔
    let colorPen: common2D.Color = { alpha: 0xFF, red: 0x00, green: 0x00, blue: 0x00 };
    let blackPen = setPen(colorPen, 2); // 黑色
    let redBrush = new drawing.Brush();

    redBrush.setColor(0xFF, 0xFF, 0x00, 0x00); // 红色

    // 创建路径
    let startX = 50;
    let startY = 100;
    let redPath = setPath(startX, startY);

    // 画原始矩形（红色）
    canvas.attachBrush(redBrush);
    canvas.attachPen(blackPen);
    canvas.drawPath(redPath);

    // 画一个同大小的矩形
    let startX2 = 200;
    let startY2 = 100;
    let otherPath = setPath(startX2, startY2);
    redBrush.setImageFilter(renderEffect);// 对红色矩形应用绿色图像滤波器
    canvas.attachBrush(redBrush);
    canvas.attachPen(blackPen);
    canvas.drawPath(otherPath);
  }
}

export class FunctionImageFilterCreateFromBitmap extends TestBase {
  public constructor() {
    super();
  }

  async GetPixmap() {
    const width = 100;
    const height = 100;
    const color = new Uint8Array(width * height * 4); // 使用 Uint8Array 来处理字节

    // 填充颜色数据
    for (let i = 0; i < width * height; i++) {
      color[i * 4] = 0;     // R
      color[i * 4 + 1] = 0;   // G
      color[i * 4 + 2] = 0;   // B
      color[i * 4 + 3] = 255; // A, 完全不透明
    }

    // 设置 PixelMap 的初始化选项
    let opts = {
      editable: true,
      pixelFormat: 3, // 假设 3 代表 RGBA 格式
      size: { height: height, width: width }
    };

    // 创建 PixelMap
    let pixelMap = image.createPixelMapSync(color.buffer, opts); // 使用 color.buffer 传递 ArrayBuffer
    return pixelMap;
  }

  public async OnTestFunction(canvas) {
    try {
      let pixelMap = await this.GetPixmap();
      if (pixelMap) {
        let brush = new drawing.Brush();
        let color: common2D.Color = { alpha: 255, red: 255, green: 0, blue: 0 };
        let rect: common2D.Rect = { left: 10, top: 10, right: 80, bottom: 80 };
        brush.setColor(color);
        canvas.attachBrush(brush);
        canvas.drawRect(rect);
        canvas.detachBrush();
        let bitmapImageFilter = drawing.ImageFilter.createFromBitmap(pixelMap);
        if (bitmapImageFilter) {
          console.log("bitmapImageFilter 创建成功！");
        } else {
          console.log("bitmapImageFilter 创建失败！");
        }
        brush.setImageFilter(bitmapImageFilter);
        canvas.attachBrush(brush);
        canvas.drawRect(rect);
        canvas.detachBrush();

        let srcRect: common2D.Rect = { left: 10, top: 10, right: 80, bottom: 80 };
        let dstRect: common2D.Rect = { left: 200, top: 200, right: 400, bottom: 400 };
        let bitmapWithRectImageFilter = drawing.ImageFilter.createFromBitmap(pixelMap, srcRect, dstRect);
        if (bitmapWithRectImageFilter) {
          console.log("bitmapWithRectImageFilter 创建成功！");
        } else {
          console.log("bitmapWithRectImageFilter 创建失败！");
        }
        brush.setImageFilter(bitmapWithRectImageFilter);
        canvas.attachBrush(brush);
        canvas.drawRect(rect);
        canvas.detachBrush();
      } else {
        console.log("pixelMap 创建失败或为空！");
      }
    } catch (error) {
      console.error("等待 pixelMap 创建时发生错误：", error);
    }
  }
}

export class FunctionImageFilterCreateFromBlend extends TestBase {
  public constructor() {
    super();
  }

  async GetPixmap() {
    const width = 100;
    const height = 100;
    const color = new Uint8Array(width * height * 4); // 使用 Uint8Array 来处理字节

    // 填充颜色数据
    for (let i = 0; i < width * height; i++) {
      color[i * 4] = 0;     // R
      color[i * 4 + 1] = 0;   // G
      color[i * 4 + 2] = 0;   // B
      color[i * 4 + 3] = 255; // A, 完全不透明
    }

    // 设置 PixelMap 的初始化选项
    let opts = {
      editable: true,
      pixelFormat: 3, // 假设 3 代表 RGBA 格式
      size: { height: height, width: width }
    };

    // 创建 PixelMap
    let pixelMap = image.createPixelMapSync(color.buffer, opts); // 使用 color.buffer 传递 ArrayBuffer
    return pixelMap;
  }

  public async OnTestFunction(canvas) {
    try {
      let pixelMap = await this.GetPixmap();
      if (pixelMap) {
        let bgImageFilter = drawing.ImageFilter.createFromBitmap(pixelMap);
        let fgImageFilter = drawing.ImageFilter.createFromBitmap(pixelMap);
        let blendImageFilter = drawing.ImageFilter.createFromBlend(drawing.BlendMode.SRC_IN, bgImageFilter, fgImageFilter);
        if (blendImageFilter) {
          console.log("blendImageFilter 创建成功");
        } else {
          console.log("blendImageFilter 创建失败");
        }
        let brush = new drawing.Brush();
        let rect: common2D.Rect = { left: 10, top: 10, right: 80, bottom: 80 };
        brush.setImageFilter(blendImageFilter);
        canvas.attachBrush(brush);
        canvas.drawRect(rect);
        canvas.detachBrush();
      }
    } catch (error) {
      console.error("等待 pixelMap 创建时发生错误：", error);
    }
  }
}