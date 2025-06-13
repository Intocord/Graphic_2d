/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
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

import effectKit from '@ohos.effectKit';
import image from '@ohos.multimedia.image';
import { image } from "@kit.ImageKit";
import { effectKit } from "@kit.ArkGraphics2D";

function main() {
  console.log('Test effectKit start');
  const opts: image.InitializationOptions = {
    size: { width: 480, height: 360 },
    editable: true,
    pixelFormat: image.PixelMapFormat.BGRA_8888,
  };
  const color = new ArrayBuffer(96);
  let opts_1: image.InitializationOptions = {
  editable: true,
  pixelFormat: 3,
  size: {
    height: 4,
    width: 6
  }
}
  let pixelMap: image.PixelMap = image.createPixelMapSync(opts);
  if (pixelMap == undefined) {
    console.log('Create image.createPixelMapSync failed');
    return;
  }
  console.log('Create image.createPixelMapSync success');
  let headFilter: effectKit.Filter = effectKit.createEffect(pixelMap);
  if (headFilter == undefined) {
      console.log('Test createEffect failed');
      return;
  }
  console.log('Test createEffect success');
  let blurFilter: effectKit.Filter = headFilter.blur(10);
  if (blurFilter == undefined) {
    console.log('Test blur failed');
    return;
  }
  console.log('Test blur success');
  blurFilter.getEffectPixelMap().then((pixelMap: image.PixelMap) => {
    if (pixelMap != undefined) {
      console.log('Test getEffectPixelMap success, getPixelBytesNumber = ', pixelMap.getPixelBytesNumber());
    }
  }).catch((ex: Object | null | undefined) => {
    console.error('Test getEffectPixelMap failed');
  });

  // 增加五种方法测试
  let blurResult: effectKit.Filter = headFilter.blur(0.5, effectKit.TileMode.CLAMP);
  if (blurResult == undefined) {
    console.log('Test blurRes failed');
  } else {
    console.log('Test blurRes SUCCEED');
  }

  let brightnessResult: effectKit.Filter = headFilter.brightness(0.5);
  if (brightnessResult == undefined) {
    console.log('Test brightness failed');
  } else {
    console.log('Test brightness SUCCEED');
  }

  let invertResult: effectKit.Filter = headFilter.invert();
  if (invertResult == undefined) {
    console.log('Test invert failed');
  } else {
    console.log('Test invert SUCCEED');
  }

  let setColorMatrixResult: effectKit.Filter = headFilter.setColorMatrix([1,1,1,1,1, 1,1,1,1,1, 1,1,1,1,1, 1,1,1,1,1]);
  if (setColorMatrixResult == undefined) {
    console.log('setColorMatrix failed');
  } else {
    console.log('setColorMatrix SUCCEED');
  }

  let getPixelMapResult: image.PixelMap = headFilter.getPixelMap();
  if (getPixelMapResult == undefined) {
    console.log('getPixelMap failed');
  } else {
    console.log('getPixelMap SUCCEED');
  }
  // 测试createColorPicker1
  let colorPicker1: effectKit.ColorPicker = effectKit.createColorPicker1(pixelMap);
  if (colorPicker1 == undefined) {
    console.log('Test createColorPicker1 failed');
  } else {
    console.log('Test createColorPicker1 success');
  }

  // 测试createColorPicker2
  let testRegion: Array<number> = [0, 0, 1, 1];
  let colorPicker2: effectKit.ColorPicker = effectKit.createColorPicker2(pixelMap, testRegion);
  if (colorPicker2 == undefined) {
    console.log('Test createColorPicker2 failed');
  } else {
    console.log('Test createColorPicker2 success');
  }

  // 测试 createColorPicker(pixelMap): Promise<ColorPicker>
  effectKit.createColorPicker(pixelMap).then((colorPicker: effectKit.ColorPicker) => {
    if (colorPicker != undefined) {
      console.log("Test createColorPicker (Promise) success");
    } else {
      console.log("Test createColorPicker (Promise) returned undefined");
    }
  }).catch((ex: Object | null | undefined) => {
    console.error("Test createColorPicker (Promise) failed");
  });

  // 测试 createColorPicker(pixelMap, region): Promise<ColorPicker>
  effectKit.createColorPicker(pixelMap, [0, 0, 1, 1]).then((colorPicker: effectKit.ColorPicker) => {
    if (colorPicker != undefined) {
      console.log("Test createColorPicker (Promise, 2 params) success");
    } else {
      console.log("Test createColorPicker (Promise, 2 params) returned undefined");
    }
  }).catch((ex: Object | null | undefined) => {
    console.error("Test createColorPicker (Promise, 2 params) failed");
  });

  // 测试 createColorPicker(source: image.PixelMap, callback: AsyncCallback<ColorPicker>): void
  effectKit.createColorPicker(pixelMap, (error, colorPicker) => {
    if (error) {
      console.error('Test createColorPicker (Callback, 1 param) failed');
    } else if (colorPicker != undefined) {
      console.log('Test createColorPicker (Callback, 1 param) success');
    } else {
      console.log('Test createColorPicker (Callback, 1 param) returned undefined');
    }
  });

  // 测试 createColorPicker(source: image.PixelMap, region: Array<number>, callback: AsyncCallback<ColorPicker>): void
  effectKit.createColorPicker(pixelMap, [0, 0, 1, 1], (error, colorPicker) => {
    if (error) {
      console.error('Test createColorPicker (Callback, 2 params) failed');
    } else if (colorPicker != undefined) {
      console.log('Test createColorPicker (Callback, 2 params) success');
    } else {
      console.log('Test createColorPicker (Callback, 2 params) returned undefined');
    }
  });

  console.log('Test effectKit end');
  // 

  //增加四种方法测试
  const color = new ArrayBuffer(96);
  let opts_1: image.InitializationOptions = {
    editable: true,
    pixelFormat: 3,
    size: {
      height: 4,
      width: 6
    }
  }

  image.createPixelMap(color, opts_1).then((pixelMap) => {
    effectKit.createColorPicker(pixelMap, (error, colorPicker) => {
      if (error) {
        console.error('Failed to create color picker.');
      } else {
        console.info('Succeeded in creating color picker.');
        let color = colorPicker.getAverageColor();
        console.info('get average color =' + color);
      }
    })
  })

  image.createPixelMap(color, opts_1).then((pixelMap) => {
    effectKit.createColorPicker(pixelMap, (error, colorPicker) => {
      if (error) {
        console.error('Failed to create color picker.');
      } else {
        console.info('Succeeded in creating color picker.');
        let color = colorPicker.getLargestProportionColor();
        console.info('get largest proportion color =' + color);
      }
    })
  })

  image.createPixelMap(color, opts_1).then((pixelMap) => {
    effectKit.createColorPicker(pixelMap, (error, colorPicker) => {
      if (error) {
        console.error('Failed to create color picker.');
      } else {
        console.info('Succeeded in creating color picker.');
        let colors = colorPicker.getTopProportionColors(2);
        for(let index = 0; index < colors.length; index++) {
          if (colors[index]) {
            console.info('get top proportion colors: index ' + index + ', color ' + colors[index]);
          }
        }
      }
    })
  })

  image.createPixelMap(color, opts_1).then((pixelMap) => {
    effectKit.createColorPicker(pixelMap, (error, colorPicker) => {
      if (error) {
        console.error('Failed to create color picker.');
      } else {
        console.info('Succeeded in creating color picker.');
        let color = colorPicker.getHighestSaturationColor();
        console.info('get highest saturation color =' + color);
      }
    })
  })

}