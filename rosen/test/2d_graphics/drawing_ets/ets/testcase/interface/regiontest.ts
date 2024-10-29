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
import common2D from '@ohos.graphics.common2D';
import { StyleType, TestBase } from '../../pages/testbase';

export class RegionIsEqual extends TestBase {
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

export class RegionGetBounds extends TestBase {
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

export class RegionOpWithRect extends TestBase {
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

export class RegionQuickContains extends TestBase {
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

export class RegionQuickRejectWithRegion extends TestBase {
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

export class RegionTranslate extends TestBase {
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