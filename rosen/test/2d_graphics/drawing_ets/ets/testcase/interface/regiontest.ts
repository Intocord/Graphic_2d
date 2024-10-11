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
import {TestBase, TestFunctionStyleType} from '../../pages/testbase';
import { OHRandom } from '../../utils/OHRandom';

const TAG = '[BezierBench]';

export class RegionIsEqual extends TestBase {
  public constructor() {
    super();
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    let region2 = region;
    region2.setRect(0, 0, 100, 100);
    let ret;
    for (let i = 0; i < this.testCount_; i++) {
      ret = region.isEqual(region2);
    }
    if(ret) {
      canvas.drawRegion(region2);
    }
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    let region2 = region;
    region2.setRect(0, 0, 100, 100);
    if(region.isEqual(region2)) {
      canvas.drawRegion(region2);
    }
  }
}

export class RegionGetBounds extends TestBase {
  public constructor() {
    super();
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    region.setRect(0, 0, 100, 100);
    let rect: common2D.Rect = {left: 0, top: 0, right: 0, bottom: 0};
    for (let i = 0; i < this.testCount_; i++) {
      rect = region.getBounds();
    }
    let ret1 = rect.left == 0;
    let ret2 = rect.top == 0;
    let ret3 = rect.right == 100;
    let ret4 = rect.bottom == 100;
    if(ret1 && ret2 && ret3 && ret4) {
      canvas.drawRegion(region);
    }
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    region.setRect(0, 0, 100, 100);
    let rect = region.getBounds();
    let ret1 = rect.left == 0;
    let ret2 = rect.top == 0;
    let ret3 = rect.right == 100;
    let ret4 = rect.bottom == 100;
    if(ret1 && ret2 && ret3 && ret4) {
      canvas.drawRegion(region);
    }
  }
}

export class RegionQuickContains extends TestBase {
  public constructor() {
    super();
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    region.setRect(0, 0, 100, 100);
    let rect: common2D.Rect = {left: 0, top: 0, right: 100, bottom: 100};
    let ret;
    for (let i = 0; i < this.testCount_; i++) {
      ret = region.quickContains(rect);
    }
    if(ret) {
      canvas.drawRegion(region);
    }
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    region.setRect(0, 0, 100, 100);
    let rect: common2D.Rect = {left: 0, top: 0, right: 100, bottom: 100};
    if(region.quickContains(rect)) {
      canvas.drawRegion(region);
    }
  }
}

export class RegionQuickReject extends TestBase {
  public constructor() {
    super();
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    region.setRect(0, 0, 100, 100);
    let other = new drawing.Region();
    other.setRect(200, 200, 300, 300);
    let ret;
    for (let i = 0; i < this.testCount_; i++) {
      ret = region.quickRejectWithRegion(other);
    }
    if(ret) {
      canvas.drawRegion(region);
    }
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    region.setRect(0, 0, 100, 100);
    let other = new drawing.Region();
    other.setRect(200, 200, 300, 300);
    if(region.quickRejectWithRegion(other)) {
      canvas.drawRegion(region);
    }
  }
}

export class RegionOpWithRect extends TestBase {
  public constructor() {
    super();
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    region.setRect(0, 0, 100, 100);
    let rect: common2D.Rect = {left: 0, top: 0, right: 100, bottom: 100};
    let other = new drawing.Region();
    other.setRect(0, 0, 300, 300);
    let ret;
    for (let i = 0; i < this.testCount_; i++) {
      ret = region.opWithRect(rect, other, drawing.RegionOp.REPLACE);
    }
    if(ret) {
      canvas.drawRegion(region);
    }
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    region.setRect(0, 0, 100, 100);
    let rect: common2D.Rect = {left: 0, top: 0, right: 100, bottom: 100};
    let other = new drawing.Region();
    other.setRect(0, 0, 300, 300);
    if(region.opWithRect(rect, other, drawing.RegionOp.REPLACE)) {
      canvas.drawRegion(region);
    }
  }
}

export class RegionTranslate extends TestBase {
  public constructor() {
    super();
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    region.setRect(0, 0, 100, 100);
    let other = new drawing.Region();
    for (let i = 0; i < this.testCount_; i++) {
      region.translate(100, 100, other);
    }
    canvas.drawRegion(other);
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let region = new drawing.Region();
    region.setRect(0, 0, 100, 100);
    let other = new drawing.Region();
    region.translate(100, 100, other);
    canvas.drawRegion(other);
  }
}
