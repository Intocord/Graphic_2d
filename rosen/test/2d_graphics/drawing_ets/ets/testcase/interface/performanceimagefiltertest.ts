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

import drawing from '@ohos.graphics.drawing';
import { TestBase } from '../../pages/testbase';
import common2D from "@ohos.graphics.common2D";
import image from '@ohos.multimedia.image';

export class PerformanceImageFilterCreateComposeImageFilter extends TestBase {
  public constructor() {
    super();
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let blurSigmaX = 10.0;
    let blurSigmaY = 10.0;
    // 创建模糊图像滤镜
    let blurFilter = drawing.ImageFilter.createBlurImageFilter(blurSigmaX, blurSigmaY, drawing.TileMode.CLAMP, null);
    // 创建颜色滤波器以去掉红色
    let colorMatrix: Array<number> = [
      0, 0, 0, 0, 0, // 红色通道的输出
      0, 1, 0, 0, 0, // 绿色通道的输出保持不变
      0, 0, 1, 0, 0, // 蓝色通道的输出保持不变
      0, 0, 0, 1, 0// alpha 通道保持不变
    ]
    let redRemovalFilter = drawing.ColorFilter.createMatrixColorFilter(colorMatrix);
    let colorFilter = drawing.ImageFilter.createFromColorFilter(redRemovalFilter, null);
    for (let i = 0; i < this.testCount_; i++) {
      drawing.ImageFilter.createComposeImageFilter(colorFilter, blurFilter);
    }
  }
}

export class PerformanceImageFilterCreateOffsetImageFilter extends TestBase {
  public constructor() {
    super();
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    // 设置偏移量
    let dx = 15.0; // x 方向偏移 15 像素
    let dy = 10.0; // y 方向偏移 10 像素
    // 创建一个矩形，定义 offset 的应用区域
    let cropRect = {
      left: 200,
      top: 100,
      right: 250,
      bottom: 200
    };
    // 创建一个输入图像滤
    let blurSigmaX = 10.0;
    let blurSigmaY = 10.0;
    let inputFilter = drawing.ImageFilter.createBlurImageFilter(blurSigmaX, blurSigmaY, drawing.TileMode.CLAMP, null);
    // 创建偏移图像滤镜
    for (let i = 0; i < this.testCount_; i++) {
      drawing.ImageFilter.createOffsetImageFilter(dx, dy, inputFilter, cropRect);
    }
  }
}

export class PerformanceImageFilterCreateShaderImageFilter extends TestBase {
  public constructor() {
    super();
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let shaderEffect = drawing.ShaderEffect.createColorShader(0xFF00FF00);
    let cropRect = {
      left: 200,
      top: 100,
      right: 250,
      bottom: 200
    };
    for (let i = 0; i < this.testCount_; i++) {
      drawing.ImageFilter.createShaderImageFilter(shaderEffect, cropRect);
    }
  }
}

export class PerformanceImageFilterCreateFromBitmap extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let rect: common2D.Rect = { left: 10, top: 20, right: 30, bottom: 60 };
    let rect1: common2D.Rect = { left: 20, top: 20, right: 30, bottom: 60 };
    let pixelMap: image.PixelMap = globalThis.getInstance().getPixelMap("test_1.jpg");
    drawing.ImageFilter.createFromBitmap(pixelMap, rect, rect1);
  }
}

export class PerformanceImageFiltercreateFromBlend extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let filter = new drawing.ImageFilter();
    let filter1 = new drawing.ImageFilter();
    drawing.ImageFilter.createFromBlend(drawing.BlendMode.CLEAR, filter, filter1);
  }
}