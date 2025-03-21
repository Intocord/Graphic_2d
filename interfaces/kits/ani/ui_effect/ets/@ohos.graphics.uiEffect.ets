export interface BrightnessBlenderParam {
  cubicRate: number;
  quadraticRate: number;
  linearRate: number;
  degree: number;
  saturation: number;
  positiveCoefficient: [number, number, number];
  negativeCoefficient: [number, number, number];
  fraction: number;
}
namespace uiEffect {
  loadLibrary('uiEffect_ani')
  export type Blender = BrightnessBlender;
  export interface BrightnessBlender {
    cubicRate: number;
    quadraticRate: number;
    linearRate: number;
    degree: number;
    saturation: number;
    positiveCoefficient: [number, number, number];
    negativeCoefficient: [number, number, number];
    fraction: number;
  }
  export class BrightnessBlenderInternal implements BrightnessBlender {
    cubicRate: number;
    quadraticRate: number;
    linearRate: number;
    degree: number;
    saturation: number;
    positiveCoefficient: [number, number, number];
    negativeCoefficient: [number, number, number];
    fraction: number;
  }
  export interface VisualEffect {
    backgroundColorBlender(blender: BrightnessBlender): VisualEffect;
  }
  export class VisualEffectInternal implements VisualEffect {
    private visualEffectNativeObj: long = 0;
    constructor(context: long) {
      this.visualEffectNativeObj = context;
    }
    public native backgroundColorBlenderNative(blender: BrightnessBlender): VisualEffect;
    public backgroundColorBlender(blender: BrightnessBlender): VisualEffect {
      return this.backgroundColorBlenderNative(blender);
    }
  }  
  export native function createEffect(): VisualEffect;
  export native function createBrightnessBlender(param: BrightnessBlenderParam): BrightnessBlender;
}
function main() {
  console.log('Test uiEffect start');
  let visualEffect: uiEffect.VisualEffect = uiEffect.createEffect();
  if (visualEffect == undefined) {
    console.log('createEffect failed');
  }
  else {
    console.log("createEffect SUCCEED");
  }
  const para: BrightnessBlenderParam = {
    cubicRate: 0.5,
    quadraticRate: 0.5,
    linearRate: 0.5,
    degree: 0.5,
    saturation: 0.5,
    positiveCoefficient: [2.3, 4.5, 2.0],
    negativeCoefficient: [0.5, 2.0, 0.5],
    fraction: 0.5
  };
  let brightnessBlender: uiEffect.BrightnessBlender = uiEffect.createBrightnessBlender(para);
  if (brightnessBlender.cubicRate != 0.5) {
    console.log("createBrightnessBlender parameter val is not correct");
    console.log(`brightnessBlender.cubicRate = ${brightnessBlender.cubicRate}`);
  }
  else {
    console.log("createBrightnessBlender SUCCEED, value is correct");
  }
  let result: uiEffect.VisualEffect = visualEffect.backgroundColorBlender(brightnessBlender);
  if (result == undefined) {
    console.log('backgroundColorBlender failed');
  }
  else {
    console.log("backgroundColorBlender SUCCEED");
  }
  console.log('Test uiEffect end');
}
export default uiEffect;