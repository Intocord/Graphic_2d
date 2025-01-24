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

export class FunctionRectUtilsIsEmpty extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    const rect: common2D.Rect = {
      left: 100,
      top: 100,
      right: 200,
      bottom: 300
    };
    let isEmpty = drawing.RectUtils.isEmpty(rect);
    console.info("first get rect isEmpty: ", isEmpty);
    const rect2: common2D.Rect = {
      left: 200,
      top: 100,
      right: 100,
      bottom: 300
    };
    let isEmpty2 = drawing.RectUtils.isEmpty(rect2);
    console.info("second get rect isEmpty: ", isEmpty2);
  }
}

export class FunctionRectUtilsOffset extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    const rect: common2D.Rect = {
      left: 100,
      top: 100,
      right: 400,
      bottom: 300
    };
    console.info("before get rect getLeft: ", rect.left);
    console.info("before get rect getTop: ", rect.top);
    console.info("before get rect getRight: ", rect.right);
    console.info("before get rect getBottom: ", rect.bottom);
    drawing.RectUtils.offset(rect, 30, 50);
    console.info("after get rect getLeft: ", rect.left);
    console.info("after get rect getTop: ", rect.top);
    console.info("after get rect getRight: ", rect.right);
    console.info("after get rect getBottom: ", rect.bottom);
  }
}

export class FunctionRectUtilsSort extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    const rect: common2D.Rect = {
      left: 320,
      top: 420,
      right: 100,
      bottom: 50
    };
    console.info("before get rect getLeft: ", rect.left);
    console.info("before get rect getTop: ", rect.top);
    console.info("before get rect getRight: ", rect.right);
    console.info("before get rect getBottom: ", rect.bottom);
    drawing.RectUtils.sort(rect);
    console.info("after get rect getLeft: ", rect.left);
    console.info("after get rect getTop: ", rect.top);
    console.info("after get rect getRight: ", rect.right);
    console.info("after get rect getBottom: ", rect.bottom);
  }
}

export class FunctionRectUtilsIntersect extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    const rect: common2D.Rect = {
      left: 100,
      top: 100,
      right: 200,
      bottom: 200
    };
    const otherRect: common2D.Rect = {
      left: 150,
      top: 150,
      right: 300,
      bottom: 300
    };
    console.info("before get rect getLeft: ", rect.left);
    console.info("before get rect getTop: ", rect.top);
    console.info("before get rect getRight: ", rect.right);
    console.info("before get rect getBottom: ", rect.bottom);
    let isIntersect = drawing.RectUtils.intersect(rect, otherRect);
    if (isIntersect) {
      console.info("after get rect getLeft: ", rect.left);
      console.info("after get rect getTop: ", rect.top);
      console.info("after get rect getRight: ", rect.right);
      console.info("after get rect getBottom: ", rect.bottom);
    } else {
      console.info("get rect is not isIntersect otherRect");
    }
  }
}

export class FunctionRectUtilsGetHeight extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    const rect: common2D.Rect = {
      left: 100,
      top: 100,
      right: 300,
      bottom: 400
    };
    console.info("get rect getHeight: ", drawing.RectUtils.getHeight(rect));
  }
}

export class FunctionRectUtilsGetWidth extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    const rect: common2D.Rect = {
      left: 100,
      top: 100,
      right: 300,
      bottom: 400
    };
    console.info("get rect getWidth: ", drawing.RectUtils.getWidth(rect));
  }
}

export class FunctionRectUtilsJoin extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let rect: common2D.Rect = {
      left: 100.3,
      top: 100.4,
      right: 500.8,
      bottom: 300.6
    };
    let rect2: common2D.Rect = {
      left: 50,
      top: 50,
      right: 300,
      bottom: 300
    };
    drawing.RectUtils.join(rect, rect2);
    console.info("get rect getLeft: ", rect.left);
    console.info("get rect getTop: ", rect.top);
    console.info("get rect getRight: ", rect.right);
    console.info("get rect getBottom: ", rect.bottom);
  }
}

export class FunctionRectUtilsRound extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    const rect: common2D.Rect = {
      left: 100.3,
      top: 100.4,
      right: 500.8,
      bottom: 300.6
    };
    drawing.RectUtils.round(rect);
    console.info("get rect getLeft: ", rect.left);
    console.info("get rect getTop: ", rect.top);
    console.info("get rect getRight: ", rect.right);
    console.info("get rect getBottom: ", rect.bottom);
  }
}

export class FunctionRectUtilsRoundOut extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    const rect: common2D.Rect = {
      left: 100.3,
      top: 100.4,
      right: 500.8,
      bottom: 300.6
    };
    let otherRect: common2D.Rect = drawing.RectUtils.roundOut(rect);
    console.info("get rect getLeft: ", otherRect.left);
    console.info("get rect getTop: ", otherRect.top);
    console.info("get rect getRight: ", otherRect.right);
    console.info("get rect getBottom: ", otherRect.bottom);
    console.info("get rect getLeft: ", rect.left);
    console.info("get rect getTop: ", rect.top);
    console.info("get rect getRight: ", rect.right);
    console.info("get rect getBottom: ", rect.bottom);
  }
}

export class FunctionRectUtilstCreateRect extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let rect = drawing.RectUtils.createRect(10, 20, 30, 40); // 10, 20, 30, 40 创建矩形
    if (rect.left == 10) {
      console.info("create ok.");
    } else {
      console.info("create fail.");
    }
  }
}

export class FunctionRectUtilsIsEquals extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    let rect: common2D.Rect = { left: 10, top: 20, right: 30, bottom: 60 };
    let rect1: common2D.Rect = { left: 10, top: 20, right: 30, bottom: 60 };
    let isEqual = false;
    console.info("before get rect is equal: " , isEqual);
    isEqual = drawing.RectUtils.isEqual(rect, rect1);
    console.info("after get rect is equal: " , isEqual);
  }
}