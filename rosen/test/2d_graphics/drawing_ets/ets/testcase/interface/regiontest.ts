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

export class RegionIsComplex extends TestBase {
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
