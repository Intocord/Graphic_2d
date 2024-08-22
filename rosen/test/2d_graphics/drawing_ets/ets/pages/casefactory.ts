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

import {TestBase, StyleType} from './testbase';
import { CanvasDrawRect, CanvasDrawLine, CanvasDrawPath, CanvasDrawPoint, CanvasDrawImage, CanvasDrawCircle, CanvasDrawTextBlob,
  CanvasDrawPixelMapMesh, CanvasDrawColor } from '../testcase/interface/canvastest';
import { CanvasSetMatrix, CanvasIsClipEmpty, CanvasClipRoundRect, CanvasClipRoundRect1,
  CanvasClipRoundRect2, CanvasClipRoundRect3, CanvasClipRoundRect4, CanvasClipRoundRect5,
  CanvasClipRoundRect6, CanvasClipRoundRect7, CanvasClipRoundRect8, CanvasClipRoundRect9,
  CanvasClipRoundRect10, CanvasClipRoundRect11 ,CanvasClipRegion, CanvasClipRegion1, CanvasClipRegion2,
  CanvasClipRegion3, CanvasDrawArc, CanvasDrawRoundRect, CanvasGetLocalClipBounds, CanvasGetTotalMatrix,
  CanvasConcatMatrix, CanvasDrawShadow, CanvasDrawBackground, CanvasDrawPoints, CanvasDrawNestedRoundRect
  } from '../testcase/function/canvastest';
import { MatrixSetPolyToPoly,MatrixSetRectToRect,MatrixSetRotate, MatrixSetTranslate, MatrixSetScale,MatrixInvert } from '../testcase/function/matrixtest';
import { FontCountText, FontSetHinting } from '../testcase/function/fonttest';


import { PathLineTo, PathArcTo, PathQuadTo, PathCubicTo,PathClose, PathReset } from '../testcase/interface/pathtest';
import { MakeFromRunBuffer } from '../testcase/interface/textblobtest'
import { MakeFromString } from '../testcase/interface/textblobtest'
import { TextBlobBounds } from '../testcase/interface/textblobtest'
import {PerformanceCanvasDrawRect, PerformanceCanvasDrawCircle, PerformanceCanvasDrawLine, PerformanceCanvasDrawTextBlob, PerformanceCanvasDrawPath,
  PerformanceCanvasPoint} from '../testcase/interface/performancetest';
import {
  ReliabilityAttachBrush,
  ReliabilityAttachBrushWorker,
  ReliabilityBrushSetColorFilter,
  ReliabilityBrushSetColorFilterWorker,
  ReliabilityBrushSetMaskFilter,
  ReliabilityBrushSetMaskFilterWorker,
  ReliabilityBrushSetShadowLayer,
  ReliabilityBrushSetShadowLayerWorker,
  ReliabilityDetachBrush,
  ReliabilityDetachBrushWorker,
} from '../testcase/reliability/reliability_brush_test';
import {
  ReliabilityAttachPen,
  ReliabilityAttachPenWorker,
  ReliabilityDetachPen,
  ReliabilityDetachPenWorker,
  ReliabilityPenSetColorFilter,
  ReliabilityPenSetColorFilterWorker,
  ReliabilityPenSetMaskFilter,
  ReliabilityPenSetMaskFilterWorker,
  ReliabilityPenSetPathEffect,
  ReliabilityPenSetPathEffectWorker,
  ReliabilityPenSetShadowLayer,
  ReliabilityPenSetShadowLayerWorker,
} from '../testcase/reliability/reliability_pen_test';
import { } from  '../testcase/reliability/reliability_common';
import { TextBlobMakeFromString,TextBlobMakeFromRunBuffer,TextBlobMakeALL,TextBlobFuncRandom } from '../testcase/stability/textblobmake';
import { FontNew,FontALl,FontRandInvoke } from  '../testcase/stability/fonttest';
import { BrushNew,BrushInvoke,BrushRandInvoke } from  '../testcase/stability/brushtest';
import { CreateBlendModeColorFilter,
  CreateComposeColorFilter,
  CreateLinearToSRGBGamma,
  CreateLumaColorFilter,
  CreateSRGBGammaToLinear } from '../testcase/stability/colorfiltertest';
import { PenAll, PenNew, PenRandomAll } from '../testcase/stability/pentest';
import { PathNew, PathInvoke, PathRandInvoke } from  '../testcase/stability/pathtest';
import { CanvasNew, CanvasInvoke, CanvasRandInvoke } from  '../testcase/stability/canvastest';
import { PenGetFillPath,PenConstructor,PenGetAlpha,PenIsAntiAlias,PenGetColor,PenGetWidth,PenSetMiterLimit,PenSetShaderEffect,PenReset } from  '../testcase/function/pentest';
import { BrushConstructor,BrushGetAlpha,BrushIsAntiAlias,BrushGetColor,BrushReset,BrushSetShaderEffect } from  '../testcase/function/brushtest';
import { MatrixGetValue,MatrixGetAll,MatrixReset,MatrixMapPoints,MatrixMapRect,MatrixConstructor,MatrixSetMatrix,MatrixPreConcat } from  '../testcase/function/matrixtest';  
import {
  PathAddArc,
  PathAddCircle,
  PathAddOval,
  PathAddPath,
  PathAddPolygon,
  PathAddRect,
  PathAddRoundRect,
  PathConicTo,
  PathConstructor,
  PathContains,
  PathGetBounds,
  PathGetLength,
  PathGetMatrix,
  PathGetPositionAndTangent,
  PathIsClosed,
  PathOffset,
  PathOp,
  PathRConicTo,
  PathRCubicTo,
  PathRLineTo,
  PathRMoveTo,
  PathRQuadTo,
  PathSetFillType,
  PathTransform } from '../testcase/function/pathtest';
const TAG = '[DrawingTest]';

export class CaseFactory {
  static FunctionMap: Map<string, Function> = new Map(
    [
      ['canvasdrawrect', () => { return new CanvasDrawRect(); }],
      ['canvasdrawcircle', () => { return new CanvasDrawCircle(); }],
      ['canvasdrawcolor', () => { return new CanvasDrawColor(); }],
      ['canvasdrawpoint', () => { return new CanvasDrawPoint(); }],
      ['canvasdrawpath', () => { return new CanvasDrawPath(); }],
      ['canvasdrawline', () => { return new CanvasDrawLine(); }],
      ['canvasdrawtextblob', () => { return new CanvasDrawTextBlob(); }],
      ['canvasdrawimage', () => { return new CanvasDrawImage(); }],

      ['penGetFillPath', () => { return new PenGetFillPath(); }],
      ['penConstructor', () => { return new PenConstructor(); }],
      ['penGetAlpha', () => { return new PenGetAlpha(); }],
      ['penIsAntiAlias', () => { return new PenIsAntiAlias(); }],
      ['penGetColor', () => { return new PenGetColor(); }],
      ['penGetWidth', () => { return new PenGetWidth(); }],
      ['penSetMiterLimit', () => { return new PenSetMiterLimit(); }],
      ['penSetShaderEffect', () => { return new PenSetShaderEffect(); }],
      ['penReset', () => { return new PenReset(); }],

      ['brushConstructor', () => { return new BrushConstructor(); }],
      ['brushGetAlpha', () => { return new BrushGetAlpha(); }],
      ['brushIsAntiAlias', () => { return new BrushIsAntiAlias(); }],
      ['brushGetColor', () => { return new BrushGetColor(); }],
      ['brushReset', () => { return new BrushReset(); }],
      ['brushSetShaderEffect', () => { return new BrushSetShaderEffect(); }],

      ['matrixGetValue', () => { return new MatrixGetValue(); }],
      ['matrixGetAll', () => { return new MatrixGetAll(); }],
      ['matrixReset', () => { return new MatrixReset(); }],
      ['matrixMapPoints', () => { return new MatrixMapPoints(); }],
      ['matrixMapRect', () => { return new MatrixMapRect(); }],
      ['matrixConstructor', () => { return new MatrixConstructor(); }],
      ['matrixSetMatrix', () => { return new MatrixSetMatrix(); }],
      ['matrixPreConcat', () => { return new MatrixPreConcat(); }],
      ['canvassetmatrix', () => { return new CanvasSetMatrix(); }],
      ['canvasIsClipEmpty', () => { return new CanvasIsClipEmpty(); }],
      ['canvasClipRoundRect', () => { return new CanvasClipRoundRect(); }],
      ['canvasClipRoundRect1', () => { return new CanvasClipRoundRect1(); }],
      ['canvasClipRoundRect2', () => { return new CanvasClipRoundRect2(); }],
      ['canvasClipRoundRect3', () => { return new CanvasClipRoundRect3(); }],
      ['canvasClipRoundRect4', () => { return new CanvasClipRoundRect4(); }],
      ['canvasClipRoundRect5', () => { return new CanvasClipRoundRect5(); }],
      ['canvasClipRoundRect6', () => { return new CanvasClipRoundRect6(); }],
      ['canvasClipRoundRect7', () => { return new CanvasClipRoundRect7(); }],
      ['canvasClipRoundRect8', () => { return new CanvasClipRoundRect8(); }],
      ['canvasClipRoundRect9', () => { return new CanvasClipRoundRect9(); }],
      ['canvasClipRoundRect10', () => { return new CanvasClipRoundRect10(); }],
      ['canvasClipRoundRect11', () => { return new CanvasClipRoundRect11(); }],
      ['canvasClipRegion', () => { return new CanvasClipRegion(); }],
      ['canvasClipRegion1', () => { return new CanvasClipRegion1(); }],
      ['canvasClipRegion2', () => { return new CanvasClipRegion2(); }],
      ['canvasClipRegion3', () => { return new CanvasClipRegion3(); }],
      ['canvasDrawArc', () => { return new CanvasDrawArc(); }],
      ['canvasDrawRoundRect', () => { return new CanvasDrawRoundRect(); }],
      ['canvasGetLocalClipBounds', () => { return new CanvasGetLocalClipBounds(); }],
      ['canvasGetTotalMatrix', () => { return new CanvasGetTotalMatrix(); }],
      ['canvasConcatMatrix', () => { return new CanvasConcatMatrix(); }],
      ['canvasDrawShadow', () => { return new CanvasDrawShadow(); }],
      ['canvasDrawBackground', () => { return new CanvasDrawBackground(); }],
      ['canvasDrawPoints', () => { return new CanvasDrawPoints(); }],
      ['canvasDrawNestedRoundRect', () => { return new CanvasDrawNestedRoundRect(); }],
      ['matrixSetPolyToPoly', () => { return new MatrixSetPolyToPoly(); }],
      ['matrixSetRectToRect', () => { return new MatrixSetRectToRect(); }],
      ['matrixSetRotate', () => { return new MatrixSetRotate(); }],
      ['matrixSetTranslate', () => { return new MatrixSetTranslate(); }],
      ['matrixSetScale', () => { return new MatrixSetScale(); }],
      ['matrixInvert', () => { return new MatrixInvert(); }],
      ['fontCountText', () => { return new FontCountText(); }],
      ['fontSetHinting', () => { return new FontSetHinting(); }],
	  
	  ['pathConstructor', () => { return new PathConstructor(); }],
      ['pathIsClosed', () => { return new PathIsClosed(); }],
      ['pathGetPositionAndTangent', () => { return new PathGetPositionAndTangent(); }],
      ['pathGetMatrix', () => { return new PathGetMatrix(); }],
      ['pathConicTo', () => { return new PathConicTo(); }],
      ['pathAddRect', () => { return new PathAddRect(); }],
      ['pathAddRoundRect', () => { return new PathAddRoundRect(); }],
      ['pathAddArc', () => { return new PathAddArc(); }],
      ['pathContains', () => { return new PathContains(); }],
      ['pathTransform', () => { return new PathTransform(); }],
      ['pathSetFillType', () => { return new PathSetFillType(); }],
      ['pathAddOval', () => { return new PathAddOval(); }],
      ['pathRMoveTo', () => { return new PathRMoveTo(); }],
      ['pathRLineTo', () => { return new PathRLineTo(); }],
      ['pathRQuadTo', () => { return new PathRQuadTo(); }],
      ['pathRConicTo', () => { return new PathRConicTo(); }],
      ['pathRCubicTo', () => { return new PathRCubicTo(); }],
      ['pathAddPath', () => { return new PathAddPath(); }],
      ['pathOffset', () => { return new PathOffset(); }],
      ['pathAddCircle', () => { return new PathAddCircle(); }],
      ['pathAddPolygon', () => { return new PathAddPolygon(); }],
      ['pathGetBounds', () => { return new PathGetBounds(); }],
      ['pathOp', () => { return new PathOp(); }],
      ['pathGetLength', () => { return new PathGetLength(); }],
      // reliablity
      ['reliabilityDetachBrush', () => { return new ReliabilityDetachBrush(); }],
      ['reliabilityAttachBrush', () => { return new ReliabilityAttachBrush(); }],
      ['reliabilityBrushSetColorFilter', () => { return new ReliabilityBrushSetColorFilter(); }],
      ['reliabilityBrushSetMaskFilter', () => { return new ReliabilityBrushSetMaskFilter(); }],
      ['reliabilityBrushSetShadowLayer', () => { return new ReliabilityBrushSetShadowLayer(); }],
      ['reliabilityDetachBrushWorker', () => { return new ReliabilityDetachBrushWorker(); }],
      ['reliabilityAttachBrushWorker', () => { return new ReliabilityAttachBrushWorker(); }],
      ['reliabilityBrushSetColorFilterWorker', () => { return new ReliabilityBrushSetColorFilterWorker(); }],
      ['reliabilityBrushSetMaskFilterWorker', () => { return new ReliabilityBrushSetMaskFilterWorker(); }],
      ['reliabilityBrushSetShadowLayerWorker', () => { return new ReliabilityBrushSetShadowLayerWorker(); }],
      ['reliabilityDetachPen', () => { return new ReliabilityDetachPen(); }],
      ['reliabilityAttachPen', () => { return new ReliabilityAttachPen(); }],
      ['reliabilityPenSetColorFilter', () => { return new ReliabilityPenSetColorFilter(); }],
      ['reliabilityPenSetMaskFilter', () => { return new ReliabilityPenSetMaskFilter(); }],
      ['reliabilityPenSetPathEffect', () => { return new ReliabilityPenSetPathEffect(); }],
      ['reliabilityPenSetShadowLayer', () => { return new ReliabilityPenSetShadowLayer(); }],
      ['reliabilityDetachPenWorker', () => { return new ReliabilityDetachPenWorker(); }],
      ['reliabilityAttachPenWorker', () => { return new ReliabilityAttachPenWorker(); }],
      ['reliabilityPenSetColorFilterWorker', () => { return new ReliabilityPenSetColorFilterWorker(); }],
      ['reliabilityPenSetMaskFilterWorker', () => { return new ReliabilityPenSetMaskFilterWorker(); }],
      ['reliabilityPenSetPathEffectWorker', () => { return new ReliabilityPenSetPathEffectWorker(); }],
      ['reliabilityPenSetShadowLayerWorker', () => { return new ReliabilityPenSetShadowLayerWorker(); }],
    ]
  );
  static PerformanceMap: Map<string, Function> = new Map(
    [
      ['canvas_drawrect', () => { return new CanvasDrawRect(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时109ms
      ['canvas_drawline', () => { return new CanvasDrawLine(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时347ms
      ['canvas_drawpath', () => { return new CanvasDrawPath(StyleType.DRAW_STYLE_COMPLEX); }], // 100次耗时506ms
      ['canvas_drawpoints', () => { return new CanvasDrawPoint(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时47ms
      ['canvas_drawbitmap', () => { return new CanvasDrawImage(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时2ms
      ['canvas_drawcircle', () => { return new CanvasDrawCircle(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时1016ms
      ['canvas_drawtextblob', () => { return new CanvasDrawTextBlob(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时125ms
      ['canvas_drawvertices', () => { return new CanvasDrawPixelMapMesh(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时261ms
      ['path_lineto', () => { return new PathLineTo(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时70ms
      ['path_arcto', () => { return new PathArcTo(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时42ms
      ['path_quadto', () => { return new PathQuadTo(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时156ms
      ['path_cubicto', () => { return new PathCubicTo(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时174ms
      ['path_close', () => { return new PathClose(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时625ms
      ['path_reset', () => { return new PathReset(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时816ms
      ['textblob_createbuilder', () => { return new MakeFromRunBuffer(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时339ms
      ['textblob_createfrom_string', () => { return new MakeFromString(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时261ms
      ['textblob_getbounds', () => { return new TextBlobBounds(StyleType.DRAW_STYLE_COMPLEX); }], // 1000次耗时365ms
      ['performance_canvas_drawRect', () => { return new PerformanceCanvasDrawRect(StyleType.DRAW_STYLE_PERFORMANCE_TEST); }],
      ['performance_canvas_drawCircle', () => { return new PerformanceCanvasDrawCircle(StyleType.DRAW_STYLE_PERFORMANCE_TEST); }],
      ['performance_canvas_drawLine', () => { return new PerformanceCanvasDrawLine(StyleType.DRAW_STYLE_PERFORMANCE_TEST); }],
      ['performance_canvas_drawTextBlob', () => { return new PerformanceCanvasDrawTextBlob(StyleType.DRAW_STYLE_PERFORMANCE_TEST); }],
      ['performance_canvas_drawPoint', () => { return new PerformanceCanvasPoint(StyleType.DRAW_STYLE_PERFORMANCE_TEST); }],
      ['performance_canvas_drawPath', () => { return new PerformanceCanvasDrawPath(StyleType.DRAW_STYLE_PERFORMANCE_TEST); }],
    ]
  );

  static StabilityMap: Map<string, Function> = new Map(
    [
      ['canvasdrawrect', () => { return new CanvasDrawRect(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_PATH_0100
      ['pathNew', () => { return new PathNew(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_PATH_0200
      ['pathInvoke', () => { return new PathInvoke(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_PATH_0300
      ['pathRandInvoke', () => { return new PathRandInvoke(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_TEXTBLOB_0100
      ['textBlobMakeFromString', () => { return new TextBlobMakeFromString(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_TEXTBLOB_0400
      ['textBlobMakeFromRunBuffer', () => { return new TextBlobMakeFromRunBuffer(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_TEXTBLOB_0200
      ['textBlobMakeALL', () => { return new TextBlobMakeALL(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_TEXTBLOB_0300
      ['textBlobFuncRandom', () => { return new TextBlobFuncRandom(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_FONT_0100
      ['fontNew', () => { return new FontNew(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_FONT_0200
      ['fontALl', () => { return new FontALl(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_FONT_0300
      ['fontRandInvoke', () => { return new FontRandInvoke(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_CANVAS_0100
      ['canvasNew', () => { return new CanvasNew(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_CANVAS_0200
      ['canvasInvoke', () => { return new CanvasInvoke(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_CANVAS_0300
      ['canvasRandInvoke', () => { return new CanvasRandInvoke(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_COLORFILTER_0100
      ['createBlendModeColorFilter', () => { return new CreateBlendModeColorFilter(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_COLORFILTER_0200
      ['createComposeColorFilter', () => { return new CreateComposeColorFilter(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_COLORFILTER_0300
      ['createLinearToSRGBGamma', () => { return new CreateLinearToSRGBGamma(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_COLORFILTER_0400
      ['createSRGBGammaToLinear', () => { return new CreateSRGBGammaToLinear(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_COLORFILTER_0500
      ['createLumaColorFilter', () => { return new CreateLumaColorFilter(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_PEN_0100
      ['penNew', () => { return new PenNew(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_PEN_0200
      ['penAll', () => { return new PenAll(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_PEN_0300
      ['penRandomAll', () => { return new PenRandomAll(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_BRUSH_0100
      ['brushNew', () => { return new BrushNew(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_BRUSH_0200
      ['brushInvoke', () => { return new BrushInvoke(); }],
      //SUB_BASIC_GRAPHICS_SPECIAL_STABLE_TS_DRAWING_BRUSH_0300
      ['brushRandInvoke', () => { return new BrushRandInvoke(); }],
    ]
  );

  static getFunctonCpuAllCase(): Map<string, Function> {
    return this.FunctionMap;
  }

   static getFunctonCpuCase(caseName: string): TestBase {
     let func:Function | undefined = this.FunctionMap.get(caseName);
     if (func == undefined || func == null) {
       console.error(TAG, 'Testcase name is invalid');
       return null;
     }
     return func();
   }

  static getPerformanceCpuCase(caseName: string): TestBase {
    let func:Function | undefined = this.PerformanceMap.get(caseName);
    if (func == undefined || func == null) {
      console.error(TAG, 'Testcase name is invalid');
      return null;
    }
    return func();
  }
  static getFunctonGpuUpScreenCase(caseName: string): TestBase {
    let func:Function | undefined = this.FunctionMap.get(caseName);
    if (func == undefined || func == null) {
      console.error(TAG, 'Testcase name is invalid');
      return null;
    }
    return func();
  }

  static getPerformanceGpuUpScreenCase(caseName: string): TestBase {
    let func:Function | undefined = this.PerformanceMap.get(caseName);
    if (func == undefined || func == null) {
      console.error(TAG, 'Testcase name is invalid');
      return null;
    }
    return func();
  }

  static getStabilityCpuAllCase(): Map<string, Function> {
    return this.StabilityMap;
  }
}