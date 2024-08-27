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
import { TestBase, StyleType } from '../../pages/testbase';
import { N, OHRandom } from '../../utils/OHRandom';

const TAG = '[BezierBench]';

function displayTestResult(canvas: drawing.Canvas, isPassed: Boolean) {
  let testResult: string = isPassed ? "PASSED" : "FAILED. Please check the console logs";
  let font: drawing.Font = new drawing.Font();
  font.setSize(50);
  let blob: drawing.TextBlob =
    drawing.TextBlob.makeFromString(testResult, font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
  canvas.drawTextBlob(blob, 10, 100);
}

export class FunctionFontCountText extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    console.log("FontCountText OnTestFunction");
    let x = 50;
    let y = 50;
    let width = 100;
    let height = 100;
    let pen = new drawing.Pen();
    pen.setStrokeWidth(4);
    canvas.attachPen(pen);
    let font = new drawing.Font();
    {
      //简体中文
      let res = font.countText("你好");
      console.log("FontCountText.countText(你好):" + res);
      displayTestResult(canvas, res == 2);
      //繁体中文
      res = font.countText("後面豊覆");
      console.log("FontCountText.countText(後面豊覆):" + res);
      displayTestResult(canvas, res == 4);
      //生僻字
      res = font.countText("貔貅");
      console.log("FontCountText.countText(貔貅):" + res);
      displayTestResult(canvas, res == 2);
      //英文，数字，符号，空格
      res = font.countText("abc123 @@");
      console.log("FontCountText.countText(abc123 @@):" + res);
      displayTestResult(canvas, res == 9);
      //空字符串
      res = font.countText("");
      console.log("FontCountText.countText():" + res);
      displayTestResult(canvas, res == 0);
    }

    {
      //自定义字体文件
      //font.setTypeface(drawing.Typeface.makeFromFile("11"));
      //简体中文
      // let res = font.countText("你好");
      // console.log("FontCountText.countText(你好):"+res);
      // displayTestResult(canvas,res == 2);
      // //繁体中文
      // res = font.countText("後面豊覆");
      // console.log("FontCountText.countText(後面豊覆):"+res);
      // displayTestResult(canvas,res == 4);
      // //生僻字
      // res = font.countText("貔貅");
      // console.log("FontCountText.countText(貔貅):"+res);
      // displayTestResult(canvas,res == 2);
      // //英文，数字，符号，空格
      // res = font.countText("abc123 @@");
      // console.log("FontCountText.countText(abc123 @@):"+res);
      // displayTestResult(canvas,res == 9);
      // //空字符串
      // res = font.countText("");
      // console.log("FontCountText.countText():"+res);
      // displayTestResult(canvas,res == 0);
    }
  }
}

export class FunctionFontSetHinting extends TestBase {
  public constructor() {
    // 根据需求，如果与默认值不一样，请继承重写
    super();
  }

  public OnTestFunction(canvas: drawing.Canvas) {
    //接口调用，功能测试.cpu/gpu调用接口一致
    console.log("FontCountText OnTestFunction");
    let x = 50;
    let y = 50;
    let width = 100;
    let height = 100;
    let pen = new drawing.Pen();
    pen.setStrokeWidth(4);
    canvas.attachPen(pen);
    let font = new drawing.Font();
    font.setSize(16);

    {
      //NONE
      font.setHinting(drawing.FontHinting.NONE);
      let blob: drawing.TextBlob =
        drawing.TextBlob.makeFromString("drawing.FontHinting.NONE", font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
      canvas.drawTextBlob(blob, 10, 200);
      displayTestResult(canvas, font.getHinting() == drawing.FontHinting.NONE);
    }
    {
      //SLIGHT
      font.setHinting(drawing.FontHinting.SLIGHT);
      let blob: drawing.TextBlob =
        drawing.TextBlob.makeFromString("drawing.FontHinting.SLIGHT", font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
      canvas.drawTextBlob(blob, 10, 250);
      displayTestResult(canvas, font.getHinting() == drawing.FontHinting.SLIGHT);
    }

    {
      //NORMAL
      font.setHinting(drawing.FontHinting.NORMAL);
      let blob: drawing.TextBlob =
        drawing.TextBlob.makeFromString("drawing.FontHinting.NORMAL", font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
      canvas.drawTextBlob(blob, 10, 300);
      displayTestResult(canvas, font.getHinting() == drawing.FontHinting.NORMAL);
    }

    {
      //FULL
      font.setHinting(drawing.FontHinting.FULL);
      let blob: drawing.TextBlob =
        drawing.TextBlob.makeFromString("drawing.FontHinting.FULL", font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
      canvas.drawTextBlob(blob, 10, 350);
      displayTestResult(canvas, font.getHinting() == drawing.FontHinting.FULL);
    }
  }
}
