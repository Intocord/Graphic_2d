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

export class FunctionBrushConstructor extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      //1.创建一个brush直接使用
      let rect: common2D.Rect = {
        left: 10,
        top: 100,
        right: 210,
        bottom: 300
      };
      let brush = new drawing.Brush();
      this.ApplyBrushStyle(brush, TestFunctionStyleType.DRAW_STYLE_TYPE_2);
      canvas.attachBrush(brush);
      canvas.drawRect(rect);
      canvas.detachBrush();
      //2.对copy出的brush，绘制效果是否和原pen效果保持一致
      let brush1 = new drawing.Brush(brush);
      this.ApplyBrushStyle(brush1, TestFunctionStyleType.DRAW_STYLE_TYPE_2);
      let rect1: common2D.Rect = {
        left: 250,
        top: 100,
        right: 450,
        bottom: 300
      };
      canvas.attachBrush(brush1);
      canvas.drawRect(rect1);
      canvas.detachBrush();
      //3.copy出的brush修改后，绘制效果验证，并验证不影响原brush效果
      let brush2 = new drawing.Brush(brush);
      this.ApplyBrushStyle(brush2, TestFunctionStyleType.DRAW_STYLE_TYPE_1);
      let rect2: common2D.Rect = {
        left: 500,
        top: 100,
        right: 700,
        bottom: 300
      };
      canvas.attachBrush(brush2);
      canvas.drawRect(rect2);
      canvas.detachBrush();
      //4.同一个brush对多个画布，结合save和canvas的变化接口使用
      let brush3 = new drawing.Brush(brush1);
      let rect3: common2D.Rect = {
        left: 250,
        top: 400,
        right: 450,
        bottom: 600
      };
      canvas.attachBrush(brush3);
      canvas.rotate(45, 450, 450); //旋转画布45°
      canvas.save();
      canvas.drawRect(rect3);
      canvas.detachBrush();
    }
  }
}

export class FunctionBrushGetAlpha extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      //1.获取画刷的透明度的默认值
      let brush = new drawing.Brush();
      brush.getAlpha();
      let rect: common2D.Rect = {
        left: 10,
        top: 100,
        right: 210,
        bottom: 300
      };
      canvas.attachBrush(brush);
      canvas.drawRect(rect);
      canvas.detachBrush();
      //2.结合set接口使用
      brush.setAlpha(10);
      brush.getAlpha();
      let rect1: common2D.Rect = {
        left: 250,
        top: 100,
        right: 450,
        bottom: 300
      };
      canvas.attachBrush(brush);
      canvas.drawRect(rect1);
      canvas.detachBrush();
    }
  }
}

export class FunctionBrushIsAntiAlias extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      //1.获取画刷是否开启抗锯齿属性默认值
      let brush = new drawing.Brush();
      if (brush.isAntiAlias()) {
        console.log("brush antialias is true ");
      } else {
        console.log("brush antialias is false ");
      }
      let pathSrc1: drawing.Path = new drawing.Path();
      pathSrc1.moveTo(0, 0);
      pathSrc1.lineTo(100, 100);
      pathSrc1.lineTo(200, 0);
      canvas.drawPath(pathSrc1);
      //2.结合set接口使用
      brush.setAntiAlias(true);
      if (brush.isAntiAlias()) {
        console.log("brush antialias is true ");
      } else {
        console.log("brush antialias is false ");
      }
      let pathSrc2: drawing.Path = new drawing.Path();
      pathSrc2.moveTo(300, 0);
      pathSrc2.lineTo(400, 100);
      pathSrc2.lineTo(500, 0);
      canvas.drawPath(pathSrc2);
    }
  }
}

export class FunctionBrushGetColor extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      //1.获取画刷是否开启抗锯齿属性默认值
      let brush = new drawing.Brush();
      brush.getColor();
      let rect: common2D.Rect = {
        left: 10,
        top: 100,
        right: 210,
        bottom: 300
      };
      canvas.attachBrush(brush);
      canvas.drawRect(rect);
      canvas.detachBrush();
      //2.结合set接口使用
      let color: common2D.Color = {
        alpha: 200,
        red: 200,
        green: 0,
        blue: 0
      };
      brush.setColor(color);
      brush.getColor();
      let rect1: common2D.Rect = {
        left: 250,
        top: 100,
        right: 450,
        bottom: 300
      };
      canvas.attachBrush(brush);
      canvas.drawRect(rect1);
      canvas.detachBrush();
    }
  }
}

export class FunctionBrushReset extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      //1.对空brush reset
      let brush = new drawing.Brush();
      brush.reset();
      let rect: common2D.Rect = {
        left: 10,
        top: 100,
        right: 210,
        bottom: 300
      };
      canvas.attachBrush(brush);
      canvas.drawRect(rect);
      canvas.detachBrush();
      //2.对有设置效果的brush reset
      let brush1 = new drawing.Brush();
      this.ApplyBrushStyle(brush1, TestFunctionStyleType.DRAW_STYLE_TYPE_2);
      let rect1: common2D.Rect = {
        left: 250,
        top: 100,
        right: 450,
        bottom: 300
      };
      canvas.attachBrush(brush1);
      canvas.drawRect(rect1);
      canvas.detachBrush();

      brush1.reset();
      let rect2: common2D.Rect = {
        left: 500,
        top: 100,
        right: 700,
        bottom: 300
      };
      canvas.attachBrush(brush1);
      canvas.drawRect(rect2);
      canvas.detachBrush();

      //3.多次调用
      brush1.reset();
      let rect3: common2D.Rect = {
        left: 10,
        top: 320,
        right: 210,
        bottom: 520
      };
      canvas.attachBrush(brush1);
      canvas.drawRect(rect3);
      canvas.detachBrush();

    }
  }
}

export class FunctionBrushSetShaderEffect extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      //1.创建具有单一颜色的着色器
      let brush = new drawing.Brush();
      const colorShader = drawing.ShaderEffect.createColorShader(0xFF00FF00); // 绿色，完全不透明;
      brush.setShaderEffect(colorShader);
      canvas.attachBrush(brush);
      canvas.drawCircle(300, 300, 200);
      canvas.detachBrush();

      //2.创建着色器，在给定圆心和半径的情况下生成径向渐变。 从起点到终点颜色从内到外进行圆形渐变（从中间向外拉）被称为径向渐变。
      let brush2 = new drawing.Brush();
      const colors2 = [0xFF0000FF, 0xFFFF0000]; // 蓝色到红色的渐变 (ARGB)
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
      brush2.setShaderEffect(gradientEffect2);
      canvas.attachBrush(brush2);
      canvas.drawCircle(300, 300, 200);
      canvas.detachBrush();
      //3.createSweepGradient
      let brush3 = new drawing.Brush();
      const colors3 = [0xFF0000FF, 0xFFFF0000]; // 蓝色到红色的渐变 (ARGB)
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
        positions3, // 默认颜色位置为空，即均匀分布
        null   // 默认矩阵为空
      );
      brush3.setShaderEffect(gradientEffect3);
      canvas.attachBrush(brush3);
      canvas.drawCircle(300, 300, 200);
      canvas.detachBrush();
      //4.createConicalGradient创建着色器，在给定两个圆之间生成渐变。
      let brush4 = new drawing.Brush();
      const startPoint: common2D.Point = { x: 50, y: 50 }; //中心点坐标
      const startRadius = 30;

      const endPoint: common2D.Point = { x: 150, y: 150 }; //中心点坐标
      const endRadius = 50;
      const colors = [0xFF0000FF, 0xFFFF0000]; // 蓝色到红色的渐变 (ARGB)
      const tileMode = drawing.TileMode.CLAMP; // 平铺模式为 CLAMP
      const positions = [0.0, 1.0];
      const gradientEffect = drawing.ShaderEffect.createConicalGradient(
        startPoint,
        startRadius,
        endPoint,
        endRadius,
        colors,
        tileMode,
        positions, // 默认颜色位置为空，即均匀分布
        null   // 默认矩阵为空
      );
      brush4.setShaderEffect(gradientEffect);
      canvas.attachBrush(brush4);
      canvas.drawCircle(50, 50, 30);
      canvas.drawCircle(150, 150, 50);
      canvas.detachBrush();
    }
  }
}