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
import { N, OHRandom, W } from '../../utils/OHRandom';
import { image } from '@kit.ImageKit';
import { MakeFromString } from '../interface/textblobtest';

const TAG = '[BezierBench]';

function brushFunc(brush: drawing.Brush, i: number, width: number, height: number) {
  brush.setColor({
    alpha: OHRandom.GetRandomNum(0, 0xFF),
    red: OHRandom.GetRandomNum(0, 0xFF),
    green: OHRandom.GetRandomNum(0, 0xFF),
    blue: OHRandom.GetRandomNum(0, 0xFF)
  });
  brush.setColor(OHRandom.GetRandomNum(0, 0xFF), OHRandom.GetRandomNum(0, 0xFF),
    OHRandom.GetRandomNum(0, 0xFF), OHRandom.GetRandomNum(0, 0xFF));
  brush.setColor(100);
  brush.getColor();
  brush.setAntiAlias(i % 2 == 0);
  brush.isAntiAlias();
  brush.setAlpha(OHRandom.GetRandomNum(0, 0xFF));
  brush.getAlpha();
  let colorFilter = drawing.ColorFilter.createBlendModeColorFilter({
    alpha: OHRandom.GetRandomNum(0, 0xFF),
    red: OHRandom.GetRandomNum(0, 0xFF),
    green: OHRandom.GetRandomNum(0, 0xFF),
    blue: OHRandom.GetRandomNum(0, 0xFF)
  }, i % (drawing.BlendMode.LUMINOSITY + 1));
  brush.setColorFilter(colorFilter);
  brush.getColorFilter();
  colorFilter = drawing.ColorFilter.createBlendModeColorFilter({
    alpha: OHRandom.GetRandomNum(0, 0xFF),
    red: OHRandom.GetRandomNum(0, 0xFF),
    green: OHRandom.GetRandomNum(0, 0xFF),
    blue: OHRandom.GetRandomNum(0, 0xFF)
  }, i % (drawing.BlendMode.LUMINOSITY + 1));
  let imageFilter = drawing.ImageFilter.createFromColorFilter(colorFilter);
  brush.setImageFilter(imageFilter);

  // try {
  let maskFilter =
    drawing.MaskFilter.createBlurMaskFilter(i % (drawing.BlurType.INNER + 1), OHRandom.GetRandomNum(1, 0xFFFFFFFF));
  brush.setMaskFilter(maskFilter);
  // } catch (error) {
  //   console.log("brushtest"+error);
  // }


  let min = Math.min(width, height);
  let shadowLayer = drawing.ShadowLayer.create(OHRandom.GetRandomNum(1, min / 2), OHRandom.GetRandomNum(0, width),
    OHRandom.GetRandomNum(0, height), {
      alpha: OHRandom.GetRandomNum(0, 0xFF),
      red: OHRandom.GetRandomNum(0, 0xFF),
      green: OHRandom.GetRandomNum(0, 0xFF),
      blue: OHRandom.GetRandomNum(0, 0xFF)
    });
  brush.setShadowLayer(shadowLayer);
  //1.创建具有单一颜色的着色器
  const colorShader = drawing.ShaderEffect.createColorShader(0xFF00FF00); // 绿色，完全不透明;
  brush.setShaderEffect(colorShader);
  //2.创建着色器，在给定圆心和半径的情况下生成径向渐变。 从起点到终点颜色从内到外进行圆形渐变（从中间向外拉）被称为径向渐变。
  brush.reset();
  //color的三种方式
  const colors2 = [0xFF0000FF, 0xFFFF0000]; // 1蓝色到红色的渐变 (ARGB)
  //const colors2 = [4278190095, 4278190080]; // 蓝色到红色的渐变 (ARGB)
  //const colors2 = [{ alpha: 255, red: 0, green: 0, blue: 255 },{ alpha: 255, red: 255, green: 0, blue: 0 }];// 蓝色到红色的渐变 (ARGB)
  const centerPoint2: common2D.Point = { x: 300, y: 300 }; //中心点坐标
  const radius2 = 200; // 半径为 100
  const tileMode2 = drawing.TileMode.REPEAT;
  const positions2 = [0.0, 1.0];
  const gradientEffect2 = drawing.ShaderEffect.createRadialGradient(
    centerPoint2,
    radius2,
    colors2,
    tileMode2,
    positions2,
    null
  );
  brush.setShaderEffect(gradientEffect2);
  //3.createSweepGradient
  brush.reset();
  //color的三种方式
  const colors3 = [0xFF0000FF, 0xFFFF0000]; // 1蓝色到红色的渐变 (ARGB)
  //const colors3 = [4278190095, 4278190080]; // 蓝色到红色的渐变 (ARGB)
  //const colors3 = [{ alpha: 255, red: 0, green: 0, blue: 255 },{ alpha: 255, red: 255, green: 0, blue: 0 }];// 蓝色到红色的渐变 (ARGB)
  const centerPoint3: common2D.Point = { x: 300, y: 300 }; //中心点坐标
  const tileMode3 = drawing.TileMode.REPEAT;
  const startAngle = 0; // 开始角度
  const endAngle = 360; // 结束角度
  const positions3 = [0.0, 1.0];
  const gradientEffect3 = drawing.ShaderEffect.createSweepGradient(
    centerPoint3,
    colors3,
    tileMode3,
    startAngle,
    endAngle,
    positions3,
    null
  );
  brush.setShaderEffect(gradientEffect3);
  //4.createConicalGradient创建着色器，在给定两个圆之间生成渐变。
  brush.reset();
  const startPoint: common2D.Point = { x: 50, y: 50 }; //中心点坐标
  const startRadius = 30;

  const endPoint: common2D.Point = { x: 150, y: 150 }; //中心点坐标
  const endRadius = 50;
  //color的三种方式
  const colors = [0xFF0000FF, 0xFFFF0000]; // 1蓝色到红色的渐变 (ARGB)
  //const colors = [4278190095, 4278190080]; // 蓝色到红色的渐变 (ARGB)
  //const colors = [{ alpha: 255, red: 0, green: 0, blue: 255 },{ alpha: 255, red: 255, green: 0, blue: 0 }];// 蓝色到红色的渐变 (ARGB)
  const tileMode = drawing.TileMode.CLAMP; // 平铺模式为 CLAMP
  const positions = [0.0, 1.0];
  const gradientEffect = drawing.ShaderEffect.createConicalGradient(
    startPoint,
    startRadius,
    endPoint,
    endRadius,
    colors,
    tileMode,
    positions,
    null
  );
  brush.setShaderEffect(gradientEffect);
  brush.setBlendMode(i % 29);
}

function brushRandFunc(brush: drawing.Brush, i: number, width: number, height: number, randNumber: number) {
  console.log("brushRandFunc  randTestIndex" + randNumber)
  switch (randNumber) {
    case 0: {
      brush.setColor({
        alpha: OHRandom.GetRandomNum(0, 0xFF),
        red: OHRandom.GetRandomNum(0, 0xFF),
        green: OHRandom.GetRandomNum(0, 0xFF),
        blue: OHRandom.GetRandomNum(0, 0xFF)
      });
      break;
    }
    case 1: {
      brush.setColor(OHRandom.GetRandomNum(0, 0xFF), OHRandom.GetRandomNum(0, 0xFF),
        OHRandom.GetRandomNum(0, 0xFF), OHRandom.GetRandomNum(0, 0xFF));
      break;
    }
    case 2: {
      brush.setColor(OHRandom.GetRandomNum(0, 0xFFFFFFFF));
      break;
    }
    case 3: {
      brush.getColor();
      break;
    }
    case 4: {
      brush.setAntiAlias(i % 2 == 0);
      break;
    }
    case 5: {
      brush.isAntiAlias();
      break;
    }
    case 6: {
      brush.setAlpha(OHRandom.GetRandomNum(0, 0xFF));
      break;
    }
    case 7: {
      brush.getAlpha();
      break;
    }
    case 8: {
      let colorFilter = drawing.ColorFilter.createBlendModeColorFilter({
        alpha: OHRandom.GetRandomNum(0, 0xFF),
        red: OHRandom.GetRandomNum(0, 0xFF),
        green: OHRandom.GetRandomNum(0, 0xFF),
        blue: OHRandom.GetRandomNum(0, 0xFF)
      }, i % (drawing.BlendMode.LUMINOSITY + 1));
      brush.setColorFilter(colorFilter);
      break;
    }
    case 9: {
      brush.getColorFilter();
      break;
    }
    case 10: {
      let colorFilter = drawing.ColorFilter.createBlendModeColorFilter({
        alpha: OHRandom.GetRandomNum(0, 0xFF),
        red: OHRandom.GetRandomNum(0, 0xFF),
        green: OHRandom.GetRandomNum(0, 0xFF),
        blue: OHRandom.GetRandomNum(0, 0xFF)
      }, i % (drawing.BlendMode.LUMINOSITY + 1));
      let imageFilter = drawing.ImageFilter.createFromColorFilter(colorFilter);
      brush.setImageFilter(imageFilter);
      break;
    }
    case 11: {
      let maskFilter =
        drawing.MaskFilter.createBlurMaskFilter(i % (drawing.BlurType.INNER + 1), OHRandom.GetRandomNum(1, 0xFFFFFFFF));
      brush.setMaskFilter(maskFilter);
      break;
    }
    case 12: {
      let min = Math.min(width, height);
      let shadowLayer = drawing.ShadowLayer.create(OHRandom.GetRandomNum(1, min / 2), OHRandom.GetRandomNum(0, width),
        OHRandom.GetRandomNum(0, height), {
          alpha: OHRandom.GetRandomNum(0, 0xFF),
          red: OHRandom.GetRandomNum(0, 0xFF),
          green: OHRandom.GetRandomNum(0, 0xFF),
          blue: OHRandom.GetRandomNum(0, 0xFF)
        });
      brush.setShadowLayer(shadowLayer);
      break;
    }
    case 13: {
      //1.创建具有单一颜色的着色器
      const colorShader = drawing.ShaderEffect.createColorShader(0xFF00FF00); // 绿色，完全不透明;
      brush.setShaderEffect(colorShader);
      break;
    }
    case 14: {
      //2.创建着色器，在给定圆心和半径的情况下生成径向渐变。 从起点到终点颜色从内到外进行圆形渐变（从中间向外拉）被称为径向渐变。
      brush.reset();
      const colors2 = [0xFF0000FF, 0xFFFF0000]; // 1蓝色到红色的渐变 (ARGB)
      //const colors2 = [4278190095, 4278190080]; // 蓝色到红色的渐变 (ARGB)
      //const colors2 = [{ alpha: 255, red: 0, green: 0, blue: 255 },{ alpha: 255, red: 255, green: 0, blue: 0 }];// 蓝色到红色的渐变 (ARGB)
      const centerPoint2: common2D.Point =
        { x: OHRandom.GetRandomNum(0, width), y: OHRandom.GetRandomNum(0, height) }; //中心点坐标
      const radius2 = OHRandom.GetRandomNum(0, width / 2);
      const tileMode2 = drawing.TileMode.REPEAT;
      const positions2 = [0.0, 1.0];
      const gradientEffect2 = drawing.ShaderEffect.createRadialGradient(
        centerPoint2,
        radius2,
        colors2,
        tileMode2,
        positions2,
        null
      );
      brush.setShaderEffect(gradientEffect2);
      break;
    }
    case 15: {
      //3.createSweepGradient
      brush.reset();
      const colors3 = [0xFF0000FF, 0xFFFF0000]; // 1蓝色到红色的渐变 (ARGB)
      //const colors3 = [4278190095, 4278190080]; // 蓝色到红色的渐变 (ARGB)
      //const colors3 = [{ alpha: 255, red: 0, green: 0, blue: 255 },{ alpha: 255, red: 255, green: 0, blue: 0 }];// 蓝色到红色的渐变 (ARGB)
      const centerPoint3: common2D.Point =
        { x: OHRandom.GetRandomNum(0, width), y: OHRandom.GetRandomNum(0, height) }; //中心点坐标
      const tileMode3 = drawing.TileMode.REPEAT;
      const startAngle = OHRandom.GetRandomNum(0, 360); // 开始角度
      const endAngle = OHRandom.GetRandomNum(0, 360); // 结束角度
      const positions3 = [0.0, 1.0];
      const gradientEffect3 = drawing.ShaderEffect.createSweepGradient(
        centerPoint3,
        colors3,
        tileMode3,
        startAngle,
        endAngle,
        positions3,
        null
      );
      brush.setShaderEffect(gradientEffect3);
      break;
    }
    case 16: {
      //4.createConicalGradient创建着色器，在给定两个圆之间生成渐变。
      brush.reset();
      const startPoint: common2D.Point =
        { x: OHRandom.GetRandomNum(0, width), y: OHRandom.GetRandomNum(0, height) }; //中心点坐标
      const startRadius = OHRandom.GetRandomNum(0, 360);
      const endPoint: common2D.Point =
        { x: OHRandom.GetRandomNum(0, width), y: OHRandom.GetRandomNum(0, height) }; //中心点坐标
      const endRadius = OHRandom.GetRandomNum(0, 360);
      const colors = [0xFF0000FF, 0xFFFF0000]; // 1蓝色到红色的渐变 (ARGB)
      //const colors = [4278190095, 4278190080]; // 蓝色到红色的渐变 (ARGB)
      //const colors = [{ alpha: 255, red: 0, green: 0, blue: 255 },{ alpha: 255, red: 255, green: 0, blue: 0 }];// 蓝色到红色的渐变 (ARGB)
      const tileMode = drawing.TileMode.CLAMP; // 平铺模式为 CLAMP
      const positions = [0.0, 1.0];
      const gradientEffect = drawing.ShaderEffect.createConicalGradient(
        startPoint,
        startRadius,
        endPoint,
        endRadius,
        colors,
        tileMode,
        positions,
        null
      );
      brush.setShaderEffect(gradientEffect);
      break;
    }
    case 17: {
      brush.setBlendMode(i % 29);
      break;
    }
    case 18: {
      brush.reset();
      break;
    }
  }
}

//Brush new-置空循环
export class BrushNew extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    for (let i = 0; i < this.testCount_; i++) {
      let brush = new drawing.Brush();
      let brush1 = new drawing.Brush(brush);
      console.log("BrushNew testIndex" + i)
    }
  }
}

//Brush new-相关接口全调用-置空循环
export class BrushInvoke extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    console.log("BrushInvoke test")
    for (let i = 0; i < this.testCount_; i++) {
      let brush = new drawing.Brush();
      console.log("BrushInvoke testIndex" + i)
      brushFunc(brush, i, this.width_, this.height_);
    }
  }
}

//Brush相关操作接口随机循环调用
export class BrushRandInvoke extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    const funcCount = 18;
    for (let i = 0; i < this.testCount_; i++) {
      let brush = new drawing.Brush();
      console.log("BrushRandInvoke testIndex" + i)
      brushRandFunc(brush, i, this.width_, this.height_, OHRandom.GetRandomNum(0, funcCount));
    }
  }
}