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
import { N, OHRandom, W } from '../../utils/OHRandom';
import { image } from '@kit.ImageKit';
import { MakeFromString } from '../interface/textblobtest';

const TAG = '[BezierBench]';

async function createPixelsMap(width: number, height: number): Promise<image.PixelMap> {
  const color: ArrayBuffer = new ArrayBuffer(width * height * 4); //需要创建的像素buffer大小，取值为：height * width *4
  let opts: image.InitializationOptions = {
    editable: true,
    pixelFormat: 3,
    size: { height: height, width: width },
    alphaType: image.AlphaType.PREMUL,
    scaleMode: image.ScaleMode.FIT_TARGET_SIZE,
    srcPixelFormat: image.PixelMapFormat.BGRA_8888
  }
  let pixelsMap = await image.createPixelMap(color, opts);
  if (pixelsMap == null || pixelsMap == undefined) {
    console.log("canvas: createPixelMapSync failed")
  }
  return pixelsMap;
}

function canvasFunc(canvas: drawing.Canvas, font: drawing.Font, pixelsMap: image.PixelMap, i: number, width: number, height: number) {
  let rect: common2D.Rect = {
    left: OHRandom.GetRandomNum(0, width),
    right: OHRandom.GetRandomNum(0, width),
    top: OHRandom.GetRandomNum(0, height),
    bottom: OHRandom.GetRandomNum(0, height)
  };
  canvas.drawRect(rect);
  canvas.drawRect(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, width),
    OHRandom.GetRandomNum(0, height));

  let roundRect: drawing.RoundRect =
    new drawing.RoundRect(rect, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  canvas.drawRoundRect(roundRect);
  let outRoundRect: drawing.RoundRect =
    new drawing.RoundRect(rect, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  canvas.drawNestedRoundRect(outRoundRect, roundRect);
  let brush = new drawing.Brush();
  canvas.drawBackground(brush);
  let path = new drawing.Path();
  canvas.drawShadow(path,
    { x: OHRandom.GetRandomNum(0, width), y: OHRandom.GetRandomNum(0, height), z: OHRandom.GetRandomNum(0, width) },
    { x: OHRandom.GetRandomNum(0, width), y: OHRandom.GetRandomNum(0, height), z: OHRandom.GetRandomNum(0, width) },
    OHRandom.GetRandomNum(0, height),
    {
      alpha: OHRandom.GetRandomNum(0, 0xFF),
      red: OHRandom.GetRandomNum(0, 0xFF),
      green: OHRandom.GetRandomNum(0, 0xFF),
      blue: OHRandom.GetRandomNum(0, 0xFF)
    },
    {
      alpha: OHRandom.GetRandomNum(0, 0xFF),
      red: OHRandom.GetRandomNum(0, 0xFF),
      green: OHRandom.GetRandomNum(0, 0xFF),
      blue: OHRandom.GetRandomNum(0, 0xFF)
    },
    i % (drawing.ShadowFlag.ALL + 1));
  canvas.drawCircle(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height),
    OHRandom.GetRandomNum(0, height));
  // let pixelsMap = createPixelsMap(width,height);
  let samplingOptions = new drawing.SamplingOptions(i % (drawing.FilterMode.FILTER_MODE_LINEAR + 1));
  canvas.drawImage(pixelsMap, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  canvas.drawImage(pixelsMap, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height), samplingOptions);
  canvas.drawImageRect(pixelsMap, {
    left: OHRandom.GetRandomNum(0, width),
    top: OHRandom.GetRandomNum(0, height),
    right: OHRandom.GetRandomNum(0, width),
    bottom: OHRandom.GetRandomNum(0, height)
  });
  canvas.drawImageRect(pixelsMap, {
    left: OHRandom.GetRandomNum(0, width),
    top: OHRandom.GetRandomNum(0, height),
    right: OHRandom.GetRandomNum(0, width),
    bottom: OHRandom.GetRandomNum(0, height)
  }, samplingOptions);
  canvas.drawImageRectWithSrc(pixelsMap, {
    left: OHRandom.GetRandomNum(0, width),
    top: OHRandom.GetRandomNum(0, height),
    right: OHRandom.GetRandomNum(0, width),
    bottom: OHRandom.GetRandomNum(0, height)
  },
    {
      left: OHRandom.GetRandomNum(0, width),
      top: OHRandom.GetRandomNum(0, height),
      right: OHRandom.GetRandomNum(0, width),
      bottom: OHRandom.GetRandomNum(0, height)
    });
  canvas.drawImageRectWithSrc(pixelsMap, {
    left: OHRandom.GetRandomNum(0, width),
    top: OHRandom.GetRandomNum(0, height),
    right: OHRandom.GetRandomNum(0, width),
    bottom: OHRandom.GetRandomNum(0, height)
  },
    {
      left: OHRandom.GetRandomNum(0, width),
      top: OHRandom.GetRandomNum(0, height),
      right: OHRandom.GetRandomNum(0, width),
      bottom: OHRandom.GetRandomNum(0, height)
    }, samplingOptions);
  canvas.drawImageRectWithSrc(pixelsMap, {
    left: OHRandom.GetRandomNum(0, width),
    top: OHRandom.GetRandomNum(0, height),
    right: OHRandom.GetRandomNum(0, width),
    bottom: OHRandom.GetRandomNum(0, height)
  },
    {
      left: OHRandom.GetRandomNum(0, width),
      top: OHRandom.GetRandomNum(0, height),
      right: OHRandom.GetRandomNum(0, width),
      bottom: OHRandom.GetRandomNum(0, height)
    }, samplingOptions, i % (drawing.SrcRectConstraint.FAST + 1));
  canvas.drawColor({
    alpha: OHRandom.GetRandomNum(0, 0xFF),
    red: OHRandom.GetRandomNum(0, 0xFF),
    green: OHRandom.GetRandomNum(0, 0xFF),
    blue: OHRandom.GetRandomNum(0, 0xFF)
  });
  canvas.drawColor({
    alpha: OHRandom.GetRandomNum(0, 0xFF),
    red: OHRandom.GetRandomNum(0, 0xFF),
    green: OHRandom.GetRandomNum(0, 0xFF),
    blue: OHRandom.GetRandomNum(0, 0xFF)
  }, i % (drawing.BlendMode.LUMINOSITY + 1));
  canvas.drawColor(OHRandom.GetRandomNum(0, 0xFF), OHRandom.GetRandomNum(0, 0xFF),
    OHRandom.GetRandomNum(0, 0xFF), OHRandom.GetRandomNum(0, 0xFF));
  canvas.drawColor(OHRandom.GetRandomNum(0, 0xFF), OHRandom.GetRandomNum(0, 0xFF),
    OHRandom.GetRandomNum(0, 0xFF), OHRandom.GetRandomNum(0, 0xFF), i % (drawing.BlendMode.LUMINOSITY + 1));
  console.log("0000011111111111111111111111111111111111");
  canvas.drawOval(rect);
  console.log("00000222222222222222222222222222222222222222");
  canvas.drawArc(rect, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, width));
  console.log("0000033333333333333333333333333333333333333");
  canvas.drawPoint(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  console.log("0000044444444444444444444444444444444444444444");
  let points: Array<common2D.Point> = new Array;
  //canvas.drawPoints(points);
  console.log("0000055555555555555555555555555555555555555");
  points.push({ x: OHRandom.GetRandomNum(0, width), y: OHRandom.GetRandomNum(0, height) });
  console.log("0000066666666666666666666666666666666666");
  canvas.drawPoints(points);
  canvas.drawPoints(points, i % (drawing.PointMode.POLYGON + 1));
  canvas.drawPath(path);
  canvas.drawLine(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, width),
    OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, height));
  //let font = new drawing.Font();
  canvas.drawSingleCharacter("中",
    font, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));

  let textBlob = drawing.TextBlob.makeFromString("ni好 @￥#……！*@！（）！#*￥~——+{}“：《？》~!@#$%^&*()_+{}:<>?",
    font, i % (drawing.TextEncoding.TEXT_ENCODING_GLYPH_ID + 1));
  canvas.drawTextBlob(textBlob, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));

  let meshWidth = 2;
  let meshHeight = 2;
  let vertOffset = 0;
  let vertices: Array<number> = new Array(((meshWidth + 1) * (meshHeight + 1) + vertOffset) * 2);
  for (let j = 0; j < vertices.length; j++) {
    vertices[j] = OHRandom.GetRandomNum(0, width);
    console.log("1111111111111111111111111" + j);
  }
  let colorOffset = 0;
  let colors: Array<number> = new Array((meshWidth + 1) * (meshHeight + 1) + colorOffset);
  for (let j = 0; j < colors.length; j++) {
    colors[j] = OHRandom.GetRandomNum(0, width);
    console.log("222222222222222222222222222" + j);
  }
  let brush1 = new drawing.Brush();
  canvas.attachBrush(brush1);
  canvas.drawPixelMapMesh(pixelsMap, meshWidth, meshHeight,
    vertices, vertOffset, colors, colorOffset);
  let region = new drawing.Region();
  let right = OHRandom.GetRandomNum(0, width);
  let bottom = OHRandom.GetRandomNum(0, height);
  region.setRect(OHRandom.GetRandomNum(0, right), OHRandom.GetRandomNum(0, bottom), right, bottom);
  canvas.drawRegion(region);
  let pen = new drawing.Pen();
  canvas.attachPen(pen);
  let brush2 = new drawing.Brush();
  canvas.attachBrush(brush2);
  canvas.detachPen();
  canvas.detachBrush();
  let depth = canvas.save();
  let brush3 = new drawing.Brush();
  canvas.saveLayer();
  canvas.saveLayer(rect);
  canvas.saveLayer(rect, brush3);
  canvas.clear({
    alpha: OHRandom.GetRandomNum(0, 0xFF),
    red: OHRandom.GetRandomNum(0, 0xFF),
    green: OHRandom.GetRandomNum(0, 0xFF),
    blue: OHRandom.GetRandomNum(0, 0xFF)
  });
  canvas.restore();
  canvas.restoreToCount(depth);
  canvas.getWidth();
  canvas.getHeight();
  canvas.getLocalClipBounds();
  canvas.getTotalMatrix();
  canvas.scale(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  canvas.skew(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  canvas.rotate(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  canvas.translate(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  let path2 = new drawing.Path();
  canvas.clipPath(path2);
  canvas.clipPath(path2, i % (drawing.ClipOp.INTERSECT + 1));
  canvas.clipPath(path2, i % (drawing.ClipOp.INTERSECT + 1), i % 2 == 0);
  canvas.clipRect(rect);
  canvas.clipRect(rect, i % (drawing.ClipOp.INTERSECT + 1));
  canvas.clipRect(rect, i % (drawing.ClipOp.INTERSECT + 1), i % 2 == 0);
  let matrix = new drawing.Matrix();
  const matrixLength = 9;
  let array = new Array(matrixLength);
  for (let j = 0; j < matrixLength; j++) {
    array[j] = OHRandom.GetRandomNum(0, width);
    console.log("33333333333333333333333333333333" + j);
  }
  matrix.setMatrix(array);
  canvas.concatMatrix(matrix);
  canvas.clipRegion(region);
  canvas.clipRegion(region, i % (drawing.ClipOp.INTERSECT + 1));
  let roundRect1: drawing.RoundRect =
    new drawing.RoundRect(rect, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
  canvas.clipRoundRect(roundRect1);
  canvas.clipRoundRect(roundRect1, i % (drawing.ClipOp.INTERSECT + 1));
  canvas.clipRoundRect(roundRect1, i % (drawing.ClipOp.INTERSECT + 1), i % 2 == 0);
  canvas.isClipEmpty();
  canvas.setMatrix(matrix);
  canvas.resetMatrix();
}

function canvasRandFunc(canvas: drawing.Canvas, font: drawing.Font, pixelsMap: image.PixelMap,
  i: number, width: number, height: number, randNumber: number) {
  console.log("CanvasRandInvoke  randTestIndex" + randNumber)
  switch (randNumber) {
    case 0: {
      let rect: common2D.Rect = {
        left: OHRandom.GetRandomNum(0, width),
        right: OHRandom.GetRandomNum(0, width),
        top: OHRandom.GetRandomNum(0, height),
        bottom: OHRandom.GetRandomNum(0, height)
      };
      canvas.drawRect(rect);
      break;
    }
    case 1: {
      canvas.drawRect(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height),
        OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 2: {
      let rect: common2D.Rect = {
        left: OHRandom.GetRandomNum(0, width),
        right: OHRandom.GetRandomNum(0, width),
        top: OHRandom.GetRandomNum(0, height),
        bottom: OHRandom.GetRandomNum(0, height)
      };
      let roundRect: drawing.RoundRect =
        new drawing.RoundRect(rect, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      canvas.drawRoundRect(roundRect);
      break;
    }
    case 3: {
      let rect: common2D.Rect = {
        left: OHRandom.GetRandomNum(0, width),
        right: OHRandom.GetRandomNum(0, width),
        top: OHRandom.GetRandomNum(0, height),
        bottom: OHRandom.GetRandomNum(0, height)
      };
      let roundRect: drawing.RoundRect =
        new drawing.RoundRect(rect, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      let outRoundRect: drawing.RoundRect =
        new drawing.RoundRect(rect, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      canvas.drawNestedRoundRect(outRoundRect, roundRect);
      break;
    }
    case 4: {
      let brush = new drawing.Brush();
      canvas.drawBackground(brush);
      break;
    }
    case 5: {
      let path = new drawing.Path();
      canvas.drawShadow(path,
        { x: OHRandom.GetRandomNum(0, width), y: OHRandom.GetRandomNum(0, height), z: OHRandom.GetRandomNum(0, width) },
        { x: OHRandom.GetRandomNum(0, width), y: OHRandom.GetRandomNum(0, height), z: OHRandom.GetRandomNum(0, width) },
        OHRandom.GetRandomNum(0, height),
        {
          alpha: OHRandom.GetRandomNum(0, 0xFF),
          red: OHRandom.GetRandomNum(0, 0xFF),
          green: OHRandom.GetRandomNum(0, 0xFF),
          blue: OHRandom.GetRandomNum(0, 0xFF)
        },
        {
          alpha: OHRandom.GetRandomNum(0, 0xFF),
          red: OHRandom.GetRandomNum(0, 0xFF),
          green: OHRandom.GetRandomNum(0, 0xFF),
          blue: OHRandom.GetRandomNum(0, 0xFF)
        },
        i % (drawing.ShadowFlag.ALL + 1));
      break;
    }
    case 6: {
      canvas.drawCircle(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height),
        OHRandom.GetRandomNum(0, height));
      break;
    }
    case 7: {
      let samplingOptions = new drawing.SamplingOptions(i % (drawing.FilterMode.FILTER_MODE_LINEAR + 1));
      canvas.drawImage(pixelsMap, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      canvas.drawImage(pixelsMap, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height), samplingOptions);
      break;
    }
    case 8: {
      let samplingOptions = new drawing.SamplingOptions(i % (drawing.FilterMode.FILTER_MODE_LINEAR + 1));
      canvas.drawImageRect(pixelsMap, {
        left: OHRandom.GetRandomNum(0, width),
        top: OHRandom.GetRandomNum(0, height),
        right: OHRandom.GetRandomNum(0, width),
        bottom: OHRandom.GetRandomNum(0, height)
      });
      canvas.drawImageRect(pixelsMap, {
        left: OHRandom.GetRandomNum(0, width),
        top: OHRandom.GetRandomNum(0, height),
        right: OHRandom.GetRandomNum(0, width),
        bottom: OHRandom.GetRandomNum(0, height)
      }, samplingOptions);
      break;
    }
    case 9: {
      let samplingOptions = new drawing.SamplingOptions(i % (drawing.FilterMode.FILTER_MODE_LINEAR + 1));
      canvas.drawImageRectWithSrc(pixelsMap, {
        left: OHRandom.GetRandomNum(0, width),
        top: OHRandom.GetRandomNum(0, height),
        right: OHRandom.GetRandomNum(0, width),
        bottom: OHRandom.GetRandomNum(0, height)
      },
        {
          left: OHRandom.GetRandomNum(0, width),
          top: OHRandom.GetRandomNum(0, height),
          right: OHRandom.GetRandomNum(0, width),
          bottom: OHRandom.GetRandomNum(0, height)
        });
      canvas.drawImageRectWithSrc(pixelsMap, {
        left: OHRandom.GetRandomNum(0, width),
        top: OHRandom.GetRandomNum(0, height),
        right: OHRandom.GetRandomNum(0, width),
        bottom: OHRandom.GetRandomNum(0, height)
      },
        {
          left: OHRandom.GetRandomNum(0, width),
          top: OHRandom.GetRandomNum(0, height),
          right: OHRandom.GetRandomNum(0, width),
          bottom: OHRandom.GetRandomNum(0, height)
        }, samplingOptions);
      canvas.drawImageRectWithSrc(pixelsMap, {
        left: OHRandom.GetRandomNum(0, width),
        top: OHRandom.GetRandomNum(0, height),
        right: OHRandom.GetRandomNum(0, width),
        bottom: OHRandom.GetRandomNum(0, height)
      },
        {
          left: OHRandom.GetRandomNum(0, width),
          top: OHRandom.GetRandomNum(0, height),
          right: OHRandom.GetRandomNum(0, width),
          bottom: OHRandom.GetRandomNum(0, height)
        }, samplingOptions, i % (drawing.SrcRectConstraint.FAST + 1));
      break;
    }
    case 10: {
      canvas.drawColor({
        alpha: OHRandom.GetRandomNum(0, 0xFF),
        red: OHRandom.GetRandomNum(0, 0xFF),
        green: OHRandom.GetRandomNum(0, 0xFF),
        blue: OHRandom.GetRandomNum(0, 0xFF)
      });
      canvas.drawColor({
        alpha: OHRandom.GetRandomNum(0, 0xFF),
        red: OHRandom.GetRandomNum(0, 0xFF),
        green: OHRandom.GetRandomNum(0, 0xFF),
        blue: OHRandom.GetRandomNum(0, 0xFF)
      }, i % (drawing.BlendMode.LUMINOSITY + 1));
      canvas.drawColor(OHRandom.GetRandomNum(0, 0xFF), OHRandom.GetRandomNum(0, 0xFF),
        OHRandom.GetRandomNum(0, 0xFF), OHRandom.GetRandomNum(0, 0xFF));
      canvas.drawColor(OHRandom.GetRandomNum(0, 0xFF), OHRandom.GetRandomNum(0, 0xFF),
        OHRandom.GetRandomNum(0, 0xFF), OHRandom.GetRandomNum(0, 0xFF), i % (drawing.BlendMode.LUMINOSITY + 1));
      break;
    }
    case 11: {
      let rect: common2D.Rect = {
        left: OHRandom.GetRandomNum(0, width),
        right: OHRandom.GetRandomNum(0, width),
        top: OHRandom.GetRandomNum(0, height),
        bottom: OHRandom.GetRandomNum(0, height)
      };
      canvas.drawOval(rect);
      break;
    }
    case 12: {
      let rect: common2D.Rect = {
        left: OHRandom.GetRandomNum(0, width),
        right: OHRandom.GetRandomNum(0, width),
        top: OHRandom.GetRandomNum(0, height),
        bottom: OHRandom.GetRandomNum(0, height)
      };
      canvas.drawArc(rect, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, width));
      break;
    }
    case 13: {
      canvas.drawPoint(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 14: {
      let points: Array<common2D.Point> = new Array;
      canvas.drawPoints(points);
      points.push({ x: OHRandom.GetRandomNum(0, width), y: OHRandom.GetRandomNum(0, height) });
      canvas.drawPoints(points);
      canvas.drawPoints(points, i % (drawing.PointMode.POLYGON + 1));
      break;
    }
    case 15: {
      let path = new drawing.Path();
      canvas.drawPath(path);
      break;
    }
    case 16: {
      canvas.drawLine(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, width),
        OHRandom.GetRandomNum(0, height), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 17: {
      //let font = new drawing.Font();
      canvas.drawSingleCharacter("中",
        font, 100, 100);
      break;
    }
    case 18: {
      //let font = new drawing.Font();
      let textBlob = drawing.TextBlob.makeFromString("ni好 @￥#……！*@！（）！#*￥~——+{}“：《？》~!@#$%^&*()_+{}:<>?",
        font, i % (drawing.TextEncoding.TEXT_ENCODING_GLYPH_ID + 1));
      canvas.drawTextBlob(textBlob, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 19: {
      let meshWidth = 2;
      let meshHeight = 2;
      let vertOffset = 0;
      let vertices: Array<number> = new Array(((meshWidth + 1) * (meshHeight + 1) + vertOffset) * 2);
      for (let j = 0; j < vertices.length; j++) {
        vertices[j] = OHRandom.GetRandomNum(0, width);
      }
      let colorOffset = 0;
      let colors: Array<number> = new Array((meshWidth + 1) * (meshHeight + 1) + colorOffset);
      for (let j = 0; j < colors.length; j++) {
        colors[j] = OHRandom.GetRandomNum(0, width);
      }
      let brush1 = new drawing.Brush();
      canvas.attachBrush(brush1);
      canvas.drawPixelMapMesh(pixelsMap, meshWidth, meshHeight,
        vertices, vertOffset, colors, colorOffset);
      break;
    }
    case 20: {
      let region = new drawing.Region();
      let right = OHRandom.GetRandomNum(0, width);
      let bottom = OHRandom.GetRandomNum(0, height);
      region.setRect(OHRandom.GetRandomNum(0, right), OHRandom.GetRandomNum(0, bottom), right, bottom);
      canvas.drawRegion(region);
      break;
    }
    case 21: {
      let pen = new drawing.Pen();
      canvas.attachPen(pen);
      break;
    }
    case 22: {
      let brush2 = new drawing.Brush();
      canvas.attachBrush(brush2);
      break;
    }
    case 23: {
      canvas.detachPen();
      break;
    }
    case 24: {
      canvas.detachBrush();
      break;
    }
    case 25: {
      canvas.save();
      break;
    }
    case 26: {
      let rect: common2D.Rect = {
        left: OHRandom.GetRandomNum(0, width),
        right: OHRandom.GetRandomNum(0, width),
        top: OHRandom.GetRandomNum(0, height),
        bottom: OHRandom.GetRandomNum(0, height)
      };
      let brush3 = new drawing.Brush();
      canvas.saveLayer();
      canvas.saveLayer(rect);
      canvas.saveLayer(rect, brush3);
      break;
    }
    case 27: {
      canvas.clear({
        alpha: OHRandom.GetRandomNum(0, 0xFF),
        red: OHRandom.GetRandomNum(0, 0xFF),
        green: OHRandom.GetRandomNum(0, 0xFF),
        blue: OHRandom.GetRandomNum(0, 0xFF)
      });
      break;
    }
    case 28: {
      canvas.restore();
      break;
    }
    case 29: {
      let depth = canvas.save();
      canvas.restoreToCount(depth);
      break;
    }
    case 30: {
      canvas.getWidth();
      break;
    }
    case 31: {
      canvas.getHeight();
      break;
    }
    case 32: {
      canvas.getLocalClipBounds();
      break;
    }
    case 33: {
      canvas.getTotalMatrix();
      break;
    }
    case 34: {
      canvas.scale(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 35: {
      canvas.skew(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 36: {
      canvas.rotate(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 37: {
      canvas.translate(OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      break;
    }
    case 38: {
      let path2 = new drawing.Path();
      canvas.clipPath(path2);
      canvas.clipPath(path2, i % (drawing.ClipOp.INTERSECT + 1));
      canvas.clipPath(path2, i % (drawing.ClipOp.INTERSECT + 1), i % 2 == 0);
      break;
    }
    case 39: {
      let rect: common2D.Rect = {
        left: OHRandom.GetRandomNum(0, width),
        right: OHRandom.GetRandomNum(0, width),
        top: OHRandom.GetRandomNum(0, height),
        bottom: OHRandom.GetRandomNum(0, height)
      };
      canvas.clipRect(rect);
      canvas.clipRect(rect, i % (drawing.ClipOp.INTERSECT + 1));
      canvas.clipRect(rect, i % (drawing.ClipOp.INTERSECT + 1), i % 2 == 0);
      break;
    }
    case 40: {
      let matrix = new drawing.Matrix();
      const matrixLength = 9;
      let array = new Array(matrixLength);
      for (let j = 0; j < matrixLength; j++) {
        array[j] = OHRandom.GetRandomNum(0, width);
      }
      matrix.setMatrix(array);
      canvas.concatMatrix(matrix);
      break;
    }
    case 41: {
      let region = new drawing.Region();
      let right = OHRandom.GetRandomNum(0, width);
      let bottom = OHRandom.GetRandomNum(0, height);
      region.setRect(OHRandom.GetRandomNum(0, right), OHRandom.GetRandomNum(0, bottom), right, bottom);
      canvas.clipRegion(region);
      canvas.clipRegion(region, i % (drawing.ClipOp.INTERSECT + 1));
      break;
    }
    case 42: {
      let rect: common2D.Rect = {
        left: OHRandom.GetRandomNum(0, width),
        right: OHRandom.GetRandomNum(0, width),
        top: OHRandom.GetRandomNum(0, height),
        bottom: OHRandom.GetRandomNum(0, height)
      };
      let roundRect1: drawing.RoundRect =
        new drawing.RoundRect(rect, OHRandom.GetRandomNum(0, width), OHRandom.GetRandomNum(0, height));
      canvas.clipRoundRect(roundRect1);
      canvas.clipRoundRect(roundRect1, i % (drawing.ClipOp.INTERSECT + 1));
      canvas.clipRoundRect(roundRect1, i % (drawing.ClipOp.INTERSECT + 1), i % 2 == 0);
      break;
    }
    case 43: {
      canvas.isClipEmpty();
      break;
    }
    case 44: {
      let matrix = new drawing.Matrix();
      const matrixLength = 9;
      let array = new Array(matrixLength);
      for (let j = 0; j < matrixLength; j++) {
        array[j] = OHRandom.GetRandomNum(0, width);
      }
      matrix.setMatrix(array);
      canvas.setMatrix(matrix);
      break;
    }
    case 45: {
      canvas.resetMatrix();
      break;
    }
  }
}

//Canvas new-置空循环
export class CanvasNew extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {

    let pixelsMap = await createPixelsMap(this.width_, this.height_);
    for (let i = 0; i < this.testCount_; i++) {
      console.log("CanvasNew testIndex" + i)
      let canvas = new drawing.Canvas(pixelsMap);
    }
  }
}

//Canvas new-相关接口全调用-置空循环
export class CanvasInvoke extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    console.log("CanvasInvoke 111")

    let pixelsMap = await createPixelsMap(this.width_, this.height_);
    let pixelsMap1 = await createPixelsMap(this.width_, this.height_);
    let font = new drawing.Font();
    for (let i = 0; i < this.testCount_; i++) {
      let canvasNew = new drawing.Canvas(pixelsMap);
      console.log("CanvasInvoke testIndex" + i)
      canvasFunc(canvasNew, font, pixelsMap1, i, this.width_, this.height_);
    }
  }
}

//Canvas相关操作接口随机循环调用
export class CanvasRandInvoke extends TestBase {
  public async OnTestStability(canvas: drawing.Canvas) {
    let pixelsMap = await createPixelsMap(this.width_, this.height_);
    let pixelsMap1 = await createPixelsMap(this.width_, this.height_);
    const funcCount = 45;
    let font = new drawing.Font();
    for (let i = 0; i < this.testCount_; i++) {
      let canvasNew = new drawing.Canvas(pixelsMap);
      console.log("CanvasRandInvoke testIndex" + i)
      canvasRandFunc(canvasNew, font, pixelsMap1, i, this.width_, this.height_, 17);
    }
  }
}