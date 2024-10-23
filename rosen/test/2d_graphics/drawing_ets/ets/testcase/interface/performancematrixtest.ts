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

export class PerformanceMatrixIsAffine extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < this.testCount_; i++) {
      matrix.isAffine();
    }
  }
}

export class PerformanceMatrixRectStaysRect extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < 1; i++) {
      matrix.rectStaysRect();
    }
  }
}

export class PerformanceMatrixSetSinCos extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < 1; i++) {
      matrix.setSinCos(0.5, 0.5, 10.0, 10.0);
    }
  }
}

export class PerformanceMatrixSetSkew extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < 1; i++) {
      matrix.setSkew(0.5, 0.5, 10.0, 10.0);
    }
  }
}

export class PerformanceMatrixPreSkew extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < 1; i++) {
      matrix.preSkew(0.5, 0.5, 10.0, 10.0);
    }
  }
}

export class PerformanceMatrixSetConcat extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    let matrixA = new drawing.Matrix();
    let matrixB = new drawing.Matrix();
    for (let i = 0; i < 1; i++) {
      matrix.setConcat(matrixA, matrixB);
    }
  }
}

export class PerformanceMatrixPostConcat extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    let other = new drawing.Matrix();
    for (let i = 0; i < 1; i++) {
      matrix.postConcat(other);
    }
  }
}

export class PerformanceMatrixMapRadius extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < 1; i++) {
      matrix.mapRadius(10);
    }
  }
}

export class PerformanceMatrixPostSkew extends TestBase {
  public constructor(styleType: number = StyleType.DRAW_STYLE_NONE) {
    super();
    this.styleType_ = styleType;
  }

  public OnTestPerformance(canvas: drawing.Canvas) {
    let matrix = new drawing.Matrix();
    for (let i = 0; i < 1; i++) {
      matrix.postSkew(0.5, 0.5, 10.0, 10.0);
    }
  }
}