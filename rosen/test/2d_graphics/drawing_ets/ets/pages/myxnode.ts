import {CaseFactory} from './casefactory';
import drawing from "@ohos.graphics.drawing";
import {NodeController} from '@kit.ArkUI'
import {RenderNode} from '@kit.ArkUI'
import { FrameNode, DrawContext } from '@kit.ArkUI'
import {PrintCallback} from "./printcallback";
import image from '@ohos.multimedia.image';
import { request } from '@kit.BasicServicesKit';
import { Size } from '@ohos/hypium/src/main/Constant';
import { TestBase } from './testbase';
import display from '@ohos.display';

const TAG = '[DrawingTest]';
let printCallback: PrintCallback;


export class MyRenderNode extends RenderNode {
  testType: string = 'function';
  drawingType: string = 'cpu';
  caseNameStr: string  = 'drawrect';
  testCount: number = 0;
  clear:boolean = false;
  pixelMap: image.PixelMap = null;

  async draw(context: DrawContext) {
    if (this.clear) {
      printCallback('Clear XNode');
      return;
    }

    console.log(TAG, 'MyRenderNode draw');
    const canvas = context.canvas;
    if (this.testType == 'function') {
      console.log(TAG, 'MyRenderNode draw function');
      this.TestFunctionGpuUpScreen(canvas);
    } else if (this.testType == 'function') {
      console.log(TAG, 'MyRenderNode draw performance');
      this.TestPerformanceGpuUpScreen(canvas);
    } else if (this.testType == 'stability') {
      console.log(TAG, 'MyRenderNode draw stability');
      this.TestStabilityUpScreen(canvas);
    }
  }

  TestFunctionGpuUpScreen(canvas: drawing.Canvas) {
    console.info(TAG, 'MyRenderNode TestFunctionGpuUpScreen', this.caseNameStr);
    let test:TestBase = CaseFactory.getFunctonCpuCase(this.caseNameStr);
    if (test == null || test == undefined) {
      printCallback('Testcase name is invalid');
      return;
    }
    test.TestFunctionGpuUpScreen(canvas);
    printCallback('TestFunctionGpuUpScreen end');
  }

  TestPerformanceGpuUpScreen(canvas: drawing.Canvas) {
    console.info(TAG, 'MyRenderNode TestPerformanceGpuUpScreen');
    let test:TestBase = CaseFactory.getPerformanceCpuCase(this.caseNameStr);
    if (test == null || test == undefined) {
      printCallback('Testcase name is invalid');
      return;
    }

    test.SetTestCount(this.testCount);
    let time = test.TestPerformanceGpuUpScreen(canvas);
    printCallback('Count: ' + this.testCount.toString() + ', used: ' + time.toString() + 'ms');
  }

  TestStabilityUpScreen(canvas: drawing.Canvas) {
    canvas.drawImage(this.pixelMap, 0, 0)
  }
}

export class MyNodeController extends NodeController  {

  private rootNode: FrameNode | null = null;
  myRenderNode = new MyRenderNode();

  makeNode(uiContext): FrameNode {
    console.info(TAG, 'MyNodeController makeNode');
    this.rootNode = new FrameNode(uiContext);
    if (this.rootNode === null) {
      console.error(TAG, 'failed to new FrameNode')
      return this.rootNode
    }

    const renderNode = this.rootNode.getRenderNode();
    if (renderNode !== null) {
      this.myRenderNode.backgroundColor = 0xffffffff;
      this.myRenderNode.frame = { x: 0, y: 0, width: 4800, height: 4800 }; //2:3 = 480:720  4800代表足够大，覆盖整个控件
      this.myRenderNode.pivot = { x: 0.2, y: 0.8 }
      this.myRenderNode.scale = { x: 1, y: 1 }
      renderNode.appendChild(this.myRenderNode);
      renderNode.clipToFrame = true
      console.info(TAG, 'MyNodeController appendChild end');
    }

    console.info(TAG, 'MyNodeController makeNode end');
    return this.rootNode;
  }
  TestFunctionalGpuUpScreen(caseName: string) {
    console.info(TAG, "TestFunctionalGpuUpScreen");
    this.myRenderNode.clear = false;
    this.myRenderNode.testType = 'function';
    this.myRenderNode.drawingType = 'gpu';
    this.myRenderNode.caseNameStr = caseName;
    this.myRenderNode.invalidate();
  }

  TestPerformanceGpuUpScreen(caseName: string, count: number) {
    console.info(TAG, "TestPerformanceGpuUpScreen");
    this.myRenderNode.clear = false;
    this.myRenderNode.testType = 'performance';
    this.myRenderNode.drawingType = 'gpu';
    this.myRenderNode.caseNameStr = caseName;
    this.myRenderNode.testCount = count;
    this.myRenderNode.invalidate();
  }

  TestStability(caseName: string, pixelMap: image.PixelMap) {
    console.info(TAG, "TestPerformanceGpuUpScreen");
    this.myRenderNode.clear = false;
    this.myRenderNode.testType = 'stability';
    this.myRenderNode.drawingType = 'cpu';
    this.myRenderNode.caseNameStr = caseName;
    this.myRenderNode.pixelMap = pixelMap
    this.myRenderNode.invalidate();
  }

  Clear() {
    console.info(TAG, "Clear");
    this.myRenderNode.clear = true;
    this.myRenderNode.invalidate();
  }

  SetPrintCallback(callback: PrintCallback){
    printCallback = callback;
  }
}
