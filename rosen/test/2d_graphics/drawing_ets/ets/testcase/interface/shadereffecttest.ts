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
import image from '@ohos.multimedia.image';
import { BusinessError } from '@kit.BasicServicesKit';

const TAG = '[BezierBench]';

export class FunctionShaderEffectCreateBlendShader extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    pen.setStrokeWidth(20); // 设置画笔宽度 20
    // 创建渐变的起点和终点
    const startPoint: common2D.Point = { x: 0, y: 0 };
    const endPoint: common2D.Point = { x: 400, y: 400 }; // 终点坐标 400,400
    const colors = [0xFF0000FF, 0xFFFF0000]; // 蓝色和红色
    const positions = [0.0, 1.0]; // 均匀分布
    const tileMode = drawing.TileMode.REPEAT;
    let srcShader = drawing.ShaderEffect.createLinearGradient(startPoint, endPoint, colors, tileMode, positions);
    let dstShader = drawing.ShaderEffect.createColorShader(0xFF00FF00); // 绿色，完全不透明;
    let shader = drawing.ShaderEffect.createBlendShader(dstShader, srcShader, drawing.BlendMode.SRC);
    pen.setShaderEffect(shader);
    canvas.attachPen(pen);
    let pathSrc: drawing.Path = new drawing.Path();
    pathSrc.moveTo(0, 0);
    pathSrc.lineTo(500, 500); // 画一条线 500,500
    canvas.drawPath(pathSrc);
    canvas.detachPen();
  }
}

export class FunctionShaderEffectCreateImageShader extends TestBase {
  private pixelMapPromise: Promise<image.PixelMap | null> | null = null;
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
      color[i * 4 + 1] = 255;   // G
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
        let options = new drawing.SamplingOptions(drawing.FilterMode.FILTER_MODE_NEAREST);
        let matrix = new drawing.Matrix();
        let color: common2D.Color = { alpha: 255, red: 255, green: 0, blue: 0 };
        let rect: common2D.Rect = { left: 10, top: 10, right: 80, bottom: 80 };
        brush.setColor(color);
        canvas.attachBrush(brush);
        canvas.drawRect(rect);
        canvas.detachBrush();
        let shaderEffect = drawing.ShaderEffect.createImageShader(pixelMap,
          drawing.TileMode.REPEAT, drawing.TileMode.MIRROR, options, matrix);
        // let shaderEffect = drawing.ShaderEffect.createImageShader(pixelMap,
        //   drawing.TileMode.REPEAT, drawing.TileMode.MIRROR, options);
        brush.setShaderEffect(shaderEffect);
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