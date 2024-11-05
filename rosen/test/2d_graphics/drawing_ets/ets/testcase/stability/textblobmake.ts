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

function TextBlobRandFunc(canvas: drawing.Canvas, font: drawing.Font, width: number, height: number,
  randNumber: number) {
  switch (randNumber) {
    case 0: {
      let numberx = OHRandom.GetRandomNum(0, width);
      let numbery = OHRandom.GetRandomNum(0, height);
      const textblob = drawing.TextBlob.makeFromString("drawing" + "你好" + ",.%&^*@#$", font,
        drawing.TextEncoding.TEXT_ENCODING_UTF8);
      canvas.drawTextBlob(textblob, numberx, numbery);
      break;
    }
    case 1: {
      let number1 = OHRandom.GetRandomNum(0, width);
      let number2 = OHRandom.GetRandomNum(0, height);
      let glypha = OHRandom.GetRandomNum(0, width);
      let glyphb = OHRandom.GetRandomNum(0, height);
      let positionxa = OHRandom.GetRandomNum(0, width);
      let positionya = OHRandom.GetRandomNum(0, height);
      let positionxb = OHRandom.GetRandomNum(0, width);
      let positionyb = OHRandom.GetRandomNum(0, height);
      let runBuffer: Array<drawing.TextBlobRunBuffer> = [
        { glyph: glypha, positionX: positionxa, positionY: positionya },
        { glyph: glyphb, positionX: positionxb, positionY: positionyb }
      ];
      const textBlob = drawing.TextBlob.makeFromRunBuffer(runBuffer, font, null);
      canvas.drawTextBlob(textBlob, number1, number2);
      break;
    }
    case 2: {
      //makeFromPosText
      let numberx = OHRandom.GetRandomNum(0, width);
      let numbery = OHRandom.GetRandomNum(0, height);
      let text = "drawing" + "你好" + ",.%&^*@#$";
      let points = [];
      for (let i = 0; i < text.length; i++) {
        const position: common2D.Point = { x: i * 20, y: 50 };
        points.push(position); // 每个字符横向间隔20像素
      }
      const textBlob2 = drawing.TextBlob.makeFromPosText(text, text.length, points, font);
      canvas.drawTextBlob(textBlob2, numberx, numbery);
      break;
    }
    case 3: {
      let textBlob = new drawing.TextBlob();
      textBlob.bounds();
      break;
    }
    case 4: {
      let textBlob = new drawing.TextBlob();
      textBlob.uniqueID();
      break;
    }
  }
}

//TextBlob make-置空循环
export class TextBlobMakeFromString extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    const brush = new drawing.Brush();
    brush.setColor({
      alpha: 255,
      red: 255,
      green: 0,
      blue: 0
    });
    const font = new drawing.Font();
    font.setSize(20);
    canvas.attachBrush(brush);
    for (let i = 0; i < this.testCount_; i++) {
      let numberx = OHRandom.GetRandomNum(0, this.width_);
      let numbery = OHRandom.GetRandomNum(0, this.height_);
      const textBlob = drawing.TextBlob.makeFromString("drawing" + "你好" + ",.%&^*@#$", font,
        drawing.TextEncoding.TEXT_ENCODING_UTF8);
      canvas.drawTextBlob(textBlob, numberx, numbery);
      console.log("TextBlobMakeFromString testIndex:" + i + "x:" + numberx + "y:" + numbery)
    }
    canvas.detachBrush();
  }
}

//TextBlob make-置空循环
export class TextBlobMakeFromRunBuffer extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    const font = new drawing.Font();
    font.setSize(20);
    const brush = new drawing.Brush();
    brush.setColor({
      alpha: 255,
      red: 255,
      green: 0,
      blue: 0
    });
    canvas.attachBrush(brush);
    for (let i = 0; i < this.testCount_; i++) {
      console.log("TextBlobMakeFromRunBuffer testIndex" + i)
      let numberx = OHRandom.GetRandomNum(0, this.width_);
      let numbery = OHRandom.GetRandomNum(0, this.height_);
      let glypha = OHRandom.GetRandomNum(0, this.width_);
      let glyphb = OHRandom.GetRandomNum(0, this.height_);
      let positionxa = OHRandom.GetRandomNum(0, this.width_);
      let positionya = OHRandom.GetRandomNum(0, this.height_);
      let positionxb = OHRandom.GetRandomNum(0, this.width_);
      let positionyb = OHRandom.GetRandomNum(0, this.height_);
      let runBuffer: Array<drawing.TextBlobRunBuffer> = [
        { glyph: glypha, positionX: positionxa, positionY: positionya },
        { glyph: glyphb, positionX: positionxb, positionY: positionyb }
      ];
      const textBlob = drawing.TextBlob.makeFromRunBuffer(runBuffer, font, null);
      canvas.drawTextBlob(textBlob, numberx, numbery);
    }
    canvas.detachBrush();
  }
}

//TextBlob make-相关接口全调用-置空循环
export class TextBlobMakeALL extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    const brush = new drawing.Brush();
    brush.setColor({
      alpha: 255,
      red: 0,
      green: 255,
      blue: 0
    });
    const font = new drawing.Font();
    font.setSize(20);
    for (let i = 0; i < this.testCount_; i++) {
      console.log("TextBlobMakeALL testIndex" + i)
      let numberx = OHRandom.GetRandomNum(0, this.width_);
      let numbery = OHRandom.GetRandomNum(0, this.height_);
      let glypha = OHRandom.GetRandomNum(0, this.width_);
      let glyphb = OHRandom.GetRandomNum(0, this.height_);
      let positionxa = OHRandom.GetRandomNum(0, this.width_);
      let positionya = OHRandom.GetRandomNum(0, this.height_);
      let positionxb = OHRandom.GetRandomNum(0, this.width_);
      let positionyb = OHRandom.GetRandomNum(0, this.height_);
      //makeFromString
      const textBlob1 = drawing.TextBlob.makeFromString("drawing" + "你好" + ",.%&^*@#$", font,
        drawing.TextEncoding.TEXT_ENCODING_UTF8);
      canvas.drawTextBlob(textBlob1, numberx, numbery);
      //makeFromRunBuffer
      let runBuffer: Array<drawing.TextBlobRunBuffer> = [
        { glyph: glypha, positionX: positionxa, positionY: positionya },
        { glyph: glyphb, positionX: positionxb, positionY: positionyb }
      ];
      const textBlob = drawing.TextBlob.makeFromRunBuffer(runBuffer, font, null);
      canvas.drawTextBlob(textBlob, numberx, numbery);
      //makeFromPosText
      let text = "drawing" + "你好" + ",.%&^*@#$";
      let points = [];
      for (let i = 0; i < text.length; i++) {
        const position: common2D.Point =
          { x: OHRandom.GetRandomNum(0, this.width_), y: OHRandom.GetRandomNum(0, this.height_) };
        points.push(position); // 每个字符横向间隔20像素
      }
      const textBlob2 = drawing.TextBlob.makeFromPosText(text, text.length, points, font);
      canvas.drawTextBlob(textBlob2, numberx, numbery);
    }
    canvas.detachBrush();
  }
}

//TextBlob相关操作接口随机循环调用
export class TextBlobFuncRandom extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    const brush = new drawing.Brush();
    brush.setColor({
      alpha: 255,
      red: 255,
      green: 0,
      blue: 0
    });
    const font = new drawing.Font();
    font.setSize(20);
    canvas.attachBrush(brush);
    const funcCount = 4;
    for (let i = 0; i < this.testCount_; i++) {
      console.log("TextBlobFuncRandom testIndex" + i)
      TextBlobRandFunc(canvas, font, this.width_, this.height_, OHRandom.GetRandomNum(0, funcCount));
    }
    canvas.detachBrush();
  }
}