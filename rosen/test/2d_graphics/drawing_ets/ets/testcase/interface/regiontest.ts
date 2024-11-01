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
import { StyleType, TestBase } from '../../pages/testbase';
import { OHRandom } from '../../utils/OHRandom';

const TAG = '[BezierBench]';

export class FunctionRegionIsComplex extends TestBase {
  public constructor() {
    super();

  }
  public OnTestFunction(canvas: drawing.Canvas) {
    {
      //如果区域包含多个矩形，则返回true
      const region1: drawing.Region = new drawing.Region();
      const region2: drawing.Region = new drawing.Region();
      region1.setRect(10, 20, 100, 50);
      region2.setRect(40, 30, 80, 70);
      let rect1: common2D.Rect = { left: 10, top: 20, right: 100, bottom: 50 };
      let rect2: common2D.Rect = { left: 30, top: 40, right: 80, bottom: 70 };
      let test: boolean = false;
      test = region1.op(region2, drawing.RegionOp.UNION);
      let flag: boolean = false;
      flag = region1.isComplex();
      console.log("区域是否含有多个矩形", flag);
    }
  }
}

export class FunctionRegionIsRect extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    canvas.attachPen(pen);
    // 无论是画布内还是画布外，一半画布外都是返回true
    // 如果是负方向，不管绘制在画布内还是画布外，一半画布外都是返回false
    let left = 0;
    let top = 0;
    let right = 200;
    let bottom = 200;

    const region: drawing.Region = new drawing.Region();
    let isRect: boolean = true;
    isRect = region.isRect(); // 未设置区域形状，返回false
    console.log("RegionIsRect Function 1", isRect);

    region.setRect(top, left, right, bottom);
    let rect: common2D.Rect = { left, top, right, bottom };
    canvas.drawRect(rect);
    isRect = region.isRect(); // 设置的区域为矩形，返回true
    console.log("RegionIsRect Function 2", isRect);

    let path = new drawing.Path();
    path.moveTo(top, left);
    path.lineTo(right, bottom);
    // 确认设置的路径
    canvas.drawPath(path);
    region.setPath(path, region);
    isRect = region.isRect(); // 设置的区域为弧形，返回false
    console.log("RegionIsRect Function 3", isRect);
    canvas.detachPen();
  }
}

export class FunctionRegionIsEmpty extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    pen.setStrokeWidth(10); //10 width
    pen.setColor({alpha:0xFF, red:0xFF, green:0x00, blue:0x00})
    canvas.attachPen(pen);

    let region = new drawing.Region();
    let isEmpty1 = false;
    isEmpty1 = region.isEmpty();
    if(isEmpty1){
      console.log("testTag isEmpty: empty region return empty");
    }else {
      console.log("testTag isEmpty: empty region return not empty")
    }
    let isEmpty2 = false;
    region.setRect(100, 100, 300, 300); // 100, 100, 300, 300 创建矩形
    isEmpty2 = region.isEmpty();
    if(isEmpty2){
      console.log("testTag isEmpty: region return empty");
    }else {
      console.log("testTag isEmpty: region return not empty");
    }
    canvas.drawRegion(region);
    canvas.detachPen();
  }
}

export class FunctionRegionSetRegion extends TestBase {

  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let pen = new drawing.Pen();
    pen.setStrokeWidth(10); //10 width
    pen.setColor({alpha:0xFF, red:0xFF, green:0x00, blue:0x00})
    canvas.attachPen(pen);

    let region = new drawing.Region();
    let regionCopy = new drawing.Region();
    let isRegion = false;
    isRegion = region.setRegion(regionCopy);
    if(isRegion){
      console.log("testTag setRegion: set empty region success");
    }else{
      console.log("testTag setRegion: set empty region fail");
    }
    regionCopy.setRect(100, 100, 300, 300); // 100, 100, 300, 300 创建矩形
    isRegion = region.setRegion(regionCopy);
    if(isRegion){
      console.log("testTag setRegion: set region success");
    }else{
      console.log("testTag setRegion: set region fail");
    }
    let isContained = region.isRegionContained(regionCopy);
    if(isContained){
      console.log("testTag setRegion: copy region success");
    }else{
      console.log("testTag setRegion: copy region fail");
    }
    canvas.drawRegion(region);
    canvas.detachPen();
  }
}

export class FunctionRegionIsEqual extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let region1 = new drawing.Region();
      let region2 = region1;
      region2.setRect(0, 0, 100, 100); // left: 0, top: 0, right:100 , bottom: 100
      if (region1.isEqual(region2)) {
        console.log("IsEqual::region1 和 region2 相等");
        canvas.drawRegion(region2);
      }
    }
    {
      let region1 = new drawing.Region();
      let region2 = new drawing.Region();
      region1.setRect(100, 100, 200, 200); // left: 100, top: 100, right:200 , bottom: 200
      region2.setRect(100, 100, 200, 200); // left: 100, top: 100, right:200 , bottom: 200
      if (region1.isEqual(region2)) {
        console.log("IsEqual::region1 和 region2 相等");
        canvas.drawRegion(region2);
      }
    }
    {
      let region1 = new drawing.Region();
      let region2 = new drawing.Region();
      region1.setRect(0, 0, 100, 100); // left: 0, top: 0, right:100 , bottom: 100
      region2.setRect(200, 200, 300, 300); // left: 200, top: 200, right:300 , bottom: 300
      if (!region1.isEqual(region2)) {
        console.log("IsEqual::region1 和 region2 不相等");
        canvas.drawRegion(region2);
      }
    }
  }
}

export class FunctionRegionGetBounds extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    region.setRect(0, 0, 100, 100); // left: 0, top: 0, right:100 , bottom: 100
    console.log("GetBounds::设置给区域的矩形 left=0, top=0, right=100, bottom=100");
    let rect = region.getBounds();
    console.log("GetBounds::区域的边界 left="+rect.left+", top="+rect.top+", right="+rect.right+", bottom="+rect.bottom);
    let ret1 = rect.left == 0;
    let ret2 = rect.top == 0;
    let ret3 = rect.right == 100; // right:100
    let ret4 = rect.bottom == 100; // bottom: 100
    if(ret1 && ret2 && ret3 && ret4) {
      canvas.drawRegion(region);
    }
  }
}

export class FunctionRegionOpWithRect extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let region1 = new drawing.Region();
      let testregion = new drawing.Region();
      region1.setRect(10, 20, 100, 50); // left: 10, top: 20, right:100 , bottom: 50
      let rect: common2D.Rect = {left: 50, top: 30, right: 150, bottom: 70};
      let other = new drawing.Region();
      other.setRect(50, 30, 150, 70); // left: 50, top: 30, right:150 , bottom: 70
      if (other.opWithRect(rect, region1, drawing.RegionOp.UNION)) {
        other.translate(0, 100, testregion); // Shift by 100 on Y-axis
        canvas.drawRegion(testregion);
      }
    }
    {
      let region1 = new drawing.Region();
      let testregion = new drawing.Region();
      region1.setRect(10, 20, 100, 50); // left: 10, top: 20, right:100 , bottom: 50
      let rect: common2D.Rect = {left: 50, top: 30, right: 150, bottom: 70};
      let other = new drawing.Region();
      other.setRect(50, 30, 150, 70); // left: 50, top: 30, right:150 , bottom: 70
      if (other.opWithRect(rect, region1, drawing.RegionOp.INTERSECT)) {
        other.translate(0, 200, testregion); // Shift by 200 on Y-axis
        canvas.drawRegion(testregion);
      }
    }
    {
      let region1 = new drawing.Region();
      let testregion = new drawing.Region();
      region1.setRect(10, 20, 100, 50); // left: 10, top: 20, right:100 , bottom: 50
      let rect: common2D.Rect = {left: 50, top: 30, right: 150, bottom: 70};
      let other = new drawing.Region();
      other.setRect(50, 30, 150, 70); // left: 50, top: 30, right:150 , bottom: 70
      if (other.opWithRect(rect, region1, drawing.RegionOp.DIFFERENCE)) {
        other.translate(0, 300, testregion); // Shift by 300 on Y-axis
        canvas.drawRegion(testregion);
      }
    }
    {
      let region1 = new drawing.Region();
      let testregion = new drawing.Region();
      region1.setRect(10, 20, 100, 50); // left: 10, top: 20, right:100 , bottom: 50
      let rect: common2D.Rect = {left: 50, top: 30, right: 150, bottom: 70};
      let other = new drawing.Region();
      other.setRect(50, 30, 150, 70); // left: 50, top: 30, right:150 , bottom: 70
      if (other.opWithRect(rect, region1, drawing.RegionOp.REVERSE_DIFFERENCE)) {
        other.translate(0, 400, testregion); // Shift by 400 on Y-axis
        canvas.drawRegion(testregion);
      }
    }
    {
      let region1 = new drawing.Region();
      let testregion = new drawing.Region();
      region1.setRect(10, 20, 100, 50); // left: 10, top: 20, right:100 , bottom: 50
      let rect: common2D.Rect = {left: 50, top: 30, right: 150, bottom: 70};
      let other = new drawing.Region();
      other.setRect(50, 30, 150, 70); // left: 50, top: 30, right:150 , bottom: 70
      if (other.opWithRect(rect, region1, drawing.RegionOp.XOR)) {
        other.translate(0, 500, testregion); // Shift by 500 on Y-axis
        canvas.drawRegion(testregion);
      }
    }
    {
      let region1 = new drawing.Region();
      let testregion = new drawing.Region();
      region1.setRect(10, 20, 100, 50); // left: 10, top: 20, right:100 , bottom: 50
      let rect: common2D.Rect = {left: 50, top: 30, right: 150, bottom: 70};
      let other = new drawing.Region();
      other.setRect(50, 30, 150, 70); // left: 50, top: 30, right:150 , bottom: 70
      if (other.opWithRect(rect, region1, drawing.RegionOp.REPLACE)) {
        other.translate(0, 600, testregion); // Shift by 600 on Y-axis
        canvas.drawRegion(testregion);
      }
    }
  }
}

export class FunctionRegionQuickContains extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let region = new drawing.Region();
      region.setRect(10, 20, 100, 50); // left: 10, top: 20, right:100 , bottom: 50
      let rect: common2D.Rect = {left: 20, top: 30, right: 90, bottom: 40};
      if (region.quickContains(rect)) {
        console.log("QuickContains::20, 30, 90, 40 完全包含在区域内");
        canvas.drawRegion(region);
      }
    }
    {
      let region = new drawing.Region();
      region.setRect(10, 20, 100, 50); // left: 10, top: 20, right:100 , bottom: 50
      let rect: common2D.Rect = {left: 5, top: 15, right: 105, bottom: 55};
      if (!region.quickContains(rect)) {
        console.log("QuickContains::5, 15, 105, 55 不完全包含在区域内");
        canvas.drawRegion(region);
      }
    }
    {
      let region = new drawing.Region();
      region.setRect(10, 20, 100, 50); // left: 10, top: 20, right:100 , bottom: 50
      let rect: common2D.Rect = {left: 80, top: 60, right: 120, bottom: 70};
      if (!region.quickContains(rect)) {
        console.log("QuickContains::8, 60, 120, 70 不完全包含在区域内");
        canvas.drawRegion(region);
      }
    }
  }
}

export class FunctionRegionQuickRejectWithRegion extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let region = new drawing.Region();
      region.setRect(10, 20, 100, 50); // left: 10, top: 20, right:100 , bottom: 50
      let other = new drawing.Region();
      other.setRect(20, 30, 90, 40); // left: 20, top: 30, right:90 , bottom: 40
      if (!region.quickRejectWithRegion(other)) {
        console.log("QuickReject::20, 30, 90, 40 与区域有交集");
        canvas.drawRegion(region);
      }
    }
    {
      let region = new drawing.Region();
      region.setRect(10, 20, 100, 50); // left: 10, top: 20, right:100 , bottom: 50
      let other = new drawing.Region();
      other.setRect(120, 60, 150, 70); // left: 120, top: 60, right:150 , bottom: 70
      if (region.quickRejectWithRegion(other)) {
        console.log("QuickReject::120, 60, 150, 70 与区域没有交集");
        canvas.drawRegion(region);
      }
    }
    {
      let region = new drawing.Region();
      region.setRect(10, 20, 100, 50); // left: 10, top: 20, right:100 , bottom: 50
      let other = new drawing.Region();
      other.setRect(0, 0, 0, 0); // left: 0, top: 0, right:0 , bottom: 0
      if (region.quickRejectWithRegion(other)) {
        console.log("QuickReject::空矩形与区域没有交集");
        canvas.drawRegion(region);
      }
    }
  }
}

export class FunctionRegionTranslate extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    region.setRect(10, 20, 210, 120); // left: 10, top: 20, right:210 , bottom: 120
    canvas.drawRegion(region);
    let other = new drawing.Region();
    region.translate(100, 100, other); // Shift by 100 on the x and y axis
    canvas.drawRegion(other);
  }
}