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

export class PerformancePathIteratorConstructorWidthPath extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let path = new drawing.Path();
    for (let i = 0; i < this.testCount_; i++) {
      let pathIterator: drawing.PathIterator = new drawing.PathIterator(path);
    }
  }
}

export class PerformancePathIteratorNext extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let path = new drawing.Path();
    let pathIterator: drawing.PathIterator = new drawing.PathIterator(path);
    let points: Array<common2D.Point> = [{ x: 200, y: 20 }, { x: 200, y: 60 }]; // 点坐标 200,20 200,60
    for (let i = 0; i < this.testCount_; i++) {
      pathIterator.next(points, 0);
    }
  }
}

export class PerformancePathIteratorPeek extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let path = new drawing.Path();
    let pathIterator: drawing.PathIterator = new drawing.PathIterator(path);
    for (let i = 0; i < this.testCount_; i++) {
      pathIterator.peek();
    }
  }
}

export class PerformancePathIteratorHasNext extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let path = new drawing.Path();
    let pathIterator: drawing.PathIterator = new drawing.PathIterator(path);
    for (let i = 0; i < this.testCount_; i++) {
      pathIterator.hasNext();
    }
  }
}



