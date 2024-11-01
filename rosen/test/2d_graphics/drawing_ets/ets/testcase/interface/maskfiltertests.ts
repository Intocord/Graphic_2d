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
import common2D from "@ohos.graphics.common2D";
import { TestBase } from '../../pages/testbase';

const MAX_VALUE = 256;

export class FunctionMaskFilterCreateTableMaskFilter extends TestBase {
    public constructor() {
        super();
    }

    public OnTestFunction(canvas: drawing.Canvas) {
        let pen = new drawing.Pen();
        let color: common2D.Color = { alpha: 255, red: 0, green: 0, blue: 0 };
        pen.setColor(color);
        const uint8Array = new Uint8Array(MAX_VALUE);
        for (let i = 0; i < MAX_VALUE; i++) {
            let rand = Math.floor(Math.random() * MAX_VALUE);
            uint8Array[i] = rand;
            console.log("lkk array " + i + ":" + uint8Array[i]);
        }
        let tableFilter = drawing.MaskFilter.createTableMaskFilter(Array.from(uint8Array));
        let font = new drawing.Font();
        font.setSize(50); // textSize 20
        font.setScaleX(2); // text scaleX 2
        const textBlob = drawing.TextBlob.makeFromString("hello", font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
        canvas.drawTextBlob(textBlob, 200, 200); // coordinates x : 200, y : 200
        canvas.detachPen();
        pen.setMaskFilter(tableFilter);
        canvas.attachPen(pen);
        canvas.drawTextBlob(textBlob, 200, 400); // coordinates x : 200, y : 400
        canvas.detachPen();
        console.log("lkk array CreateTableMaskFilter OnTestFunction end");
    }
}

export class FunctionMaskFilterCreateClipTableMaskFilter extends TestBase {
    public constructor() {
        super();
    }

    public OnTestFunction(canvas: drawing.Canvas) {
        console.log("lkk array CreateClipTableMaskFilter OnTestFunction start");
        let brush = new drawing.Brush();
        let color: common2D.Color = { alpha: 255, red: 0, green: 0, blue: 0 };
        brush.setColor(color);
        let tableFilter = drawing.MaskFilter.createClipTableMaskFilter(100, 150); // min : 100, max : 150
        canvas.attachBrush(brush);
        let font = new drawing.Font();
        font.setSize(50); // textSize 50
        font.setScaleX(2); // text scaleX 2
        const textBlob = drawing.TextBlob.makeFromString("hello", font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
        canvas.drawTextBlob(textBlob, 200, 200); // coordinates x : 200, y : 200
        canvas.detachBrush();

        brush.setMaskFilter(tableFilter);
        canvas.attachBrush(brush);
        canvas.drawTextBlob(textBlob, 200, 400); // coordinates x : 200, y : 400
        canvas.detachBrush();
        console.log("lkk array CreateClipTableMaskFilter OnTestFunction end");
    }
}

export class FunctionMaskFilterCreateGammaTableMaskFilter extends TestBase {
    public constructor() {
        super();
    }

    public OnTestFunction(canvas: drawing.Canvas) {
        console.log("lkk array CreateGammaTableMaskFilter OnTestFunction start");
        let pen = new drawing.Pen();
        let color: common2D.Color = { alpha: 255, red: 0, green: 0, blue: 0 };
        pen.setColor(color);
        let tableFilter = drawing.MaskFilter.createGammaTableMaskFilter(0.1); // gamma value 0.1
        canvas.attachPen(pen);
        let font = new drawing.Font();
        font.setSize(50); // textSize 50
        font.setScaleX(2); // text scaleX 2
        const textBlob = drawing.TextBlob.makeFromString("hello", font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
        canvas.drawTextBlob(textBlob, 200, 200); // coordinates x : 200, y : 200
        canvas.detachPen();

        pen.setMaskFilter(tableFilter);
        canvas.attachPen(pen);
        canvas.drawTextBlob(textBlob, 200, 400); // coordinates x : 200, y : 400
        canvas.detachPen();
        console.log("lkk array CreateGammaTableMaskFilter OnTestFunction end");
    }
}