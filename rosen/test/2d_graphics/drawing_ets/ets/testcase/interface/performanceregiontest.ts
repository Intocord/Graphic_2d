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

export class PerformanceRegionIsEqual extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    let region2 = region;
    for (let i = 0; i < this.testCount_; i++) {
      region.isEqual(region2);
    }
  }
}

export class PerformanceRegionGetBounds extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    for (let i = 0; i < this.testCount_; i++) {
      region.getBounds();
    }
  }
}

export class PerformanceRegionOpWithRect extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    let rect: common2D.Rect = {left: 0, top: 0, right: 100, bottom: 100};
    let other = new drawing.Region();
    for (let i = 0; i < this.testCount_; i++) {
      region.opWithRect(rect, other, drawing.RegionOp.REPLACE);
    }
  }
}

export class PerformanceRegionQuickContains extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    let rect: common2D.Rect = {left: 0, top: 0, right: 100, bottom: 100};
    for (let i = 0; i < this.testCount_; i++) {
      region.quickContains(rect);
    }
  }
}

export class PerformanceRegionQuickRejectWithRegion extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    let other = new drawing.Region();
    for (let i = 0; i < this.testCount_; i++) {
      region.quickRejectWithRegion(other);
    }
  }
}

export class PerformanceRegionTranslate extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    let other = new drawing.Region();
    for (let i = 0; i < this.testCount_; i++) {
      region.translate(100, 100, other); // Shift by 100 on the x and y axis
    }
  }
}