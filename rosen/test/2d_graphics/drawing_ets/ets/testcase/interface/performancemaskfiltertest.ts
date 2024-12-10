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
import {TestBase, StyleType} from '../../pages/testbase';
const MAX_VALUE = 256;
const MATH_FOUR = 4;

export class PerformanceTypeFaceCreateBlurMaskFilter extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE){
    super();
    this.styleType_ = styleType;
  }
  public OnTestPerformance(canvas: drawing.Canvas) {
    this.StartPerformanceCaculate();
    for (let i = 0; i < this.testCount_; i++) {
      drawing.MaskFilter.createBlurMaskFilter(drawing.BlurType.OUTER, 10);
    }
  }
}

export class PerformanceMaskFilterCreateTableMaskFilter extends TestBase {
    public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
        super();
        this.styleType_ = styleType;
    }
    public OnTestPerformance(canvas: drawing.Canvas) {
        const uint8Array = new Uint8Array(MAX_VALUE);
        for (let i = 0; i < MAX_VALUE; i++) {
            let rand = Math.floor(Math.random() * MAX_VALUE);
            uint8Array[i] = rand;
            console.log("lkk array " + i + ":" + uint8Array[i]);
        }
        for (let i = 0; i < this.testCount_; i++) {
            drawing.MaskFilter.createTableMaskFilter(Array.from(uint8Array));
        }
    }
}

export class PerformanceMaskFilterCreateClipTableMaskFilter extends TestBase {
    public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
        super();
        this.styleType_ = styleType;
    }
    public OnTestPerformance(canvas: drawing.Canvas) {
        for (let i = 0; i < this.testCount_; i++) {
            drawing.MaskFilter.createClipTableMaskFilter(100, 140); // min : 100 , max : 140
        }
    }
}

export class PerformanceMaskFilterCreateGammaTableMaskFilter extends TestBase {
    public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
        super();
        this.styleType_ = styleType;
    }
    public OnTestPerformance(canvas: drawing.Canvas) {
        for (let i = 0; i < this.testCount_; i++) {
            drawing.MaskFilter.createGammaTableMaskFilter(MATH_FOUR);
        }
    }
}