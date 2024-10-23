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
import { StyleType, TestBase } from '../../pages/testbase';
import common2D from "@ohos.graphics.common2D";

export class PerformanceRectUtilsJoin extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let rect: common2D.Rect = {
      left: 100.2,
      top: 100.3,
      right: 200.8,
      bottom: 300.6
    };
    let rect2: common2D.Rect = {
      left: 100.2,
      top: 100.3,
      right: 200.8,
      bottom: 300.6
    };
    for (let i = 0; i < this.testCount_; i++) {
      drawing.RectUtils.join(rect, rect2);
    }
  }
}

export class PerformanceRectUtilsRound extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let rect: common2D.Rect = {
      left: 100.2,
      top: 100.3,
      right: 200.8,
      bottom: 300.6
    };
    for (let i = 0; i < this.testCount_; i++) {
      drawing.RectUtils.round(rect);
    }
  }
}

export class PerformanceRectUtilsRoundOut extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let rect: common2D.Rect = {
      left: 100.2,
      top: 100.3,
      right: 200.8,
      bottom: 300.6
    };
    for (let i = 0; i < this.testCount_; i++) {
      drawing.RectUtils.roundOut(rect);
    }
  }
}

export class PerformanceRectUtilsIsEmpty extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let rect: common2D.Rect = {
      left: 100.2,
      top: 100.3,
      right: 200.8,
      bottom: 300.6
    };
    for (let i = 0; i < this.testCount_; i++) {
      drawing.RectUtils.isEmpty(rect);
    }
  }
}

export class PerformanceRectUtilsGetWidth extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let rect: common2D.Rect = {
      left: 100.2,
      top: 100.3,
      right: 200.8,
      bottom: 300.6
    };
    for (let i = 0; i < this.testCount_; i++) {
      drawing.RectUtils.getWidth(rect);
    }
  }
}

export class PerformanceRectUtilsGetHeight extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let rect: common2D.Rect = {
      left: 100.2,
      top: 100.3,
      right: 200.8,
      bottom: 300.6
    };
    for (let i = 0; i < this.testCount_; i++) {
      drawing.RectUtils.getHeight(rect);
    }
  }
}

export class PerformanceRectUtilsOffSet extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let rect: common2D.Rect = {
      left: 100.2,
      top: 100.3,
      right: 200.8,
      bottom: 300.6
    };
    for (let i = 0; i < this.testCount_; i++) {
      drawing.RectUtils.offset(rect, 100.2, 100.3);
    }
  }
}

export class PerformanceRectUtilsIntersect extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let rect: common2D.Rect = {
      left: 100.2,
      top: 100.3,
      right: 200.8,
      bottom: 300.6
    };
    let rect2: common2D.Rect = {
      left: 50.2,
      top: 50.3,
      right: 200.8,
      bottom: 200.6
    };
    for (let i = 0; i < this.testCount_; i++) {
      drawing.RectUtils.intersect(rect, rect2);
    }
  }
}

export class PerformanceRectUtilsSort extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let rect: common2D.Rect = {
      left: 100.2,
      top: 100.3,
      right: 200.8,
      bottom: 300.6
    };
    for (let i = 0; i < this.testCount_; i++) {
      drawing.RectUtils.sort(rect);
    }
  }
}

export class PerformanceRectUtilsTestCreateRect extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE){
    super();
    this.styleType_ = styleType;
  }
  public OnTestPerformance(canvas: drawing.Canvas) {
    for (let i = 0; i < this.testCount_; i++) {
      drawing.RectUtils.createRect(10, 200, 100, 300); // 10, 200, 100, 300 创建矩形
    }
  }
}

export class PerformanceRectTestIsEquals extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE){
    super();
    this.styleType_ = styleType;
  }
  public OnTestPerformance(canvas: drawing.Canvas) {
    let rect = new drawing.Rect();
    let rect2: common2D.Rect = { left: 110, top: 160, right: 200, bottom: 250 };
    let rect3: common2D.Rect = { left: 110, top: 160, right: 250, bottom: 250 };
    for (let i = 0; i < this.testCount_; i++) {
      rect.isEquals(rect2, rect3);
    }

  }
}