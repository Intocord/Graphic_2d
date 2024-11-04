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
import { TestBase, StyleType } from '../../pages/testbase';
import { N, OHRandom } from '../../utils/OHRandom';

const TAG = '[BezierBench]';

function fontFuncALL(font: drawing.Font, typeface: drawing.Typeface, i: number, width: number, height: number) {
  font.enableSubpixel(i % 2 == 0);
  font.enableEmbolden(i % 2 == 0);
  font.enableLinearMetrics(i % 2 == 0);
  font.setSize(OHRandom.GetRandomNum(0, width));
  font.getSize();
  font.setTypeface(typeface);
  font.getTypeface();
  font.getMetrics();
  font.measureText("drawing", drawing.TextEncoding.TEXT_ENCODING_UTF8);
  font.measureSingleCharacter("A");
  font.setScaleX(OHRandom.GetRandomNum(0, width));
  font.setSkewX(OHRandom.GetRandomNum(0, width));
  font.setEdging(i % 3);
  font.setHinting(i % 4);
  font.countText("text");
  font.setBaselineSnap(i % 2 == 0);
  font.isBaselineSnap();
  font.setEmbeddedBitmaps(i % 2 == 0);
  font.isEmbeddedBitmaps();
  font.setForceAutoHinting(i % 2 == 0);
  font.isForceAutoHinting();
  let value: Array<number> = [OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height)];
  font.getWidths(value);
  font.textToGlyphs("text", OHRandom.GetRandomNum(0, width));
  font.isSubpixel();
  font.getSkewX();
  font.isEmbolden();
  font.getScaleX();
  font.getHinting();
  font.getEdging();
  font.isLinearMetrics();
}

function fontRandFunc(font: drawing.Font, i: number, width: number, height: number, randNumber: number) {
  console.log("fontRandFunc  randTestIndex" + randNumber)
  switch (randNumber) {
    case 0:
      font.enableSubpixel(i % 2 == 0);
      break;
    case 1:
      font.enableEmbolden(i % 2 == 0);
      break;
    case 2: {
      font.enableLinearMetrics(i % 2 == 0);
      break;
    }
    case 3: {
      font.setSize(OHRandom.GetRandomNum(0, width));
      break;
    }
    case 4: {
      font.setSize(OHRandom.GetRandomNum(0, width));
      font.getSize();
      break;
    }
    case 5: {
      font.setTypeface(new drawing.Typeface());
      break;
    }
    case 6: {
      font.getTypeface();
      break;
    }
    case 7: {
      font.getMetrics();
      break;
    }
    case 8: {
      font.measureText("drawing", drawing.TextEncoding.TEXT_ENCODING_UTF8);
      break;
    }
    case 9: {
      font.setSize(OHRandom.GetRandomNum(0, width));
      font.measureSingleCharacter("A");
      break;
    }
    case 10: {
      font.setSize(OHRandom.GetRandomNum(0, width));
      font.setScaleX(OHRandom.GetRandomNum(0, width));
      break;
    }
    case 11: {
      font.setSize(OHRandom.GetRandomNum(0, width));
      font.setSkewX(OHRandom.GetRandomNum(0, width));
      break;
    }
    case 12: {
      font.setEdging(i % 3);
      break;
    }
    case 13: {
      font.setHinting(i % 4);
      break;
    }
    case 14: {
      font.countText("text");
      break;
    }
    case 15: {
      font.setBaselineSnap(i % 2 == 0);
      break;
    }
    case 16: {
      font.isBaselineSnap();
      break;
    }
    case 17: {
      font.setEmbeddedBitmaps(i % 2 == 0);
      break;
    }
    case 18: {
      font.isEmbeddedBitmaps();
      break;
    }
    case 19: {
      font.setForceAutoHinting(i % 2 == 0);
      break;
    }
    case 20: {
      font.isForceAutoHinting();
      break;
    }
    case 21: {
      let value: Array<number> = [OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height)];
      font.getWidths(value);
      break;
    }
    case 22: {
      font.textToGlyphs("text", OHRandom.GetRandomNum(0, width));
      break;
    }
    case 23: {
      font.isSubpixel();
      break;
    }
    case 24: {
      font.getSkewX();
      break;
    }
    case 25: {
      font.isEmbolden();
      break;
    }
    case 26: {
      font.getScaleX();
      break;
    }
    case 27: {
      font.getHinting();
      break;
    }
    case 28: {
      font.getEdging();
      break;
    }
    case 29: {
      font.isLinearMetrics();
      break;
    }
  }
}

//Font new-置空循环
export class FontNew extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    for (let i = 0; i < this.testCount_; i++) {
      console.log("FontNew testIndex" + i)
      let font = new drawing.Font();
    }
  }
}

//Font new-相关接口全调用-置空循环
export class FontALl extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    let typeface = new drawing.Typeface();
    for (let i = 0; i < this.testCount_; i++) {
      let font = new drawing.Font();
      console.log("FontALl testIndex" + i)
      fontFuncALL(font, typeface, i, this.width_, this.height_);
    }
  }
}

//Font相关操作接口随机循环调用
export class FontRandInvoke extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    let font = new drawing.Font();
    const funcCount = 29;
    for (let i = 0; i < this.testCount_; i++) {
      console.log("FontRandInvoke testIndex" + i)
      fontRandFunc(font, i, this.width_, this.height_, OHRandom.GetRandomNum(0, funcCount));
    }
  }
}