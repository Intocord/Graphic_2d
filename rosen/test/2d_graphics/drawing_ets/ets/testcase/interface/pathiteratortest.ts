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

export class FunctionPathIteratorConstructor extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let path: drawing.Path = new drawing.Path();
      let iter: drawing.PathIterator = new drawing.PathIterator(path);
      console.log("PathIteratorConstructor: iter create success with path");
    }
  }
}

export class FunctionPathIteratorNext extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let path: drawing.Path = new drawing.Path();
      path.moveTo(0, 0);
      let iter: drawing.PathIterator = new drawing.PathIterator(path);
      let points: Array<common2D.Point> = [{ x: 0, y: 0 }, { x: 0, y: 0 }, { x: 0, y: 0 }, { x: 0, y: 0 }];
      let verb = iter.next(points, 0);
      console.log("PathIteratorNext: verb = ", verb);
    }
  }
}

export class FunctionPathIteratorPeek extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let path: drawing.Path = new drawing.Path();
      path.moveTo(0, 0);
      let iter: drawing.PathIterator = new drawing.PathIterator(path);
      let verb = iter.peek();
      console.log("PathIteratorPeek: verb = ", verb);
    }
  }
}

export class FunctionPathIteratorHasNext extends TestBase {
  public constructor() {
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    {
      let path: drawing.Path = new drawing.Path();
      path.moveTo(0, 0);
      let iter: drawing.PathIterator = new drawing.PathIterator(path);
      let points: Array<common2D.Point> = [{ x: 0, y: 0 }, { x: 0, y: 0 }, { x: 0, y: 0 }, { x: 0, y: 0 }];
      let verb = iter.next(points, 0);
      let hasNext = iter.hasNext();
      console.log("PathIteratorHasNext: hasNext = ", hasNext);
    }
  }
}
