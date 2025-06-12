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

import { BusinessError } from '@ohos.base';
import image from '@ohos.multimedia.image';

namespace effectKit {
  loadLibrary('effectKit_ani')
  /**
   * The Filter of FilterChain.
   * @typedef Filter
   * @syscap SystemCapability.Multimedia.Image.Core
   * @since 9
   */
  /**
   * The Filter of FilterChain.
   * @typedef Filter
   * @syscap SystemCapability.Multimedia.Image.Core
   * @form
   * @atomicservice
   * @since 12
   */
  export interface Filter {
    /**
    * A blur effect is added to the image.
    * @param { number } radius - The degree of blur, the value is measured in pixels.
    * @returns { Filter } Filters for the current effect have been added.
    * @syscap SystemCapability.Multimedia.Image.Core
    * @since 9
    */
    /**
    * A blur effect is added to the image.
    * @param { number } radius - The degree of blur, the value is measured in pixels.
    * @returns { Filter } Filters for the current effect have been added.
    * @syscap SystemCapability.Multimedia.Image.Core
    * @form
    * @atomicservice
    * @since 12
    */
    blur(radius: number): Filter;

    /**
    * A Grayscale effect is added to the image.
    * @returns { Filter } Filters for the current effect have been added.
    * @syscap SystemCapability.Multimedia.Image.Core
    * @since 9
    */
    /**
    * A Grayscale effect is added to the image.
    * @returns { Filter } Filters for the current effect have been added.
    * @syscap SystemCapability.Multimedia.Image.Core
    * @form
    * @atomicservice
    * @since 12
    */
    /**
    * A Grayscale effect is added to the image.
    * @returns { Filter } Filters for the current effect have been added.
    * @syscap SystemCapability.Multimedia.Image.Core
    * @form
    * @atomicservice
    * @since 14
    */
    grayscale(): Filter;

    /**
    * Gets the PixelMap where all filter effects have been added to the image.
    * @returns { Promise<image.PixelMap> } - returns the PixelMap generated.
    * @syscap SystemCapability.Multimedia.Image.Core
    * @since 11
    */
    /**
    * Gets the PixelMap where all filter effects have been added to the image.
    * @returns { Promise<image.PixelMap> } - returns the PixelMap generated.
    * @syscap SystemCapability.Multimedia.Image.Core
    * @form
    * @atomicservice
    * @since 12
    */
    getEffectPixelMap(): Promise<image.PixelMap>;
  }

  export class FilterInternal implements Filter {
    private nativeObj: long = 0;

    constructor(context:long) {
      if (this.nativeObj == 0) {
        this.nativeObj = context;
      }
    }

    public native blurNative(radius: double): Filter;

    public native grayscaleNative(): Filter;

    public native getEffectPixelMapNative(): image.PixelMap;

    public blur(radius: number): Filter {
      return this.blurNative(radius);
    }

    public grayscale(): Filter {
      return this.grayscaleNative();
    }

    public getEffectPixelMap(): Promise<image.PixelMap> {
      return new Promise<image.PixelMap>((resolve: (value: image.PixelMap) => void,
        reject: (error: BusinessError) => void) => {
        taskpool.execute((): image.PixelMap => {
          let pixelMap = this.getEffectPixelMapNative();
          return pixelMap;
        }).then((ret: NullishType) => {
          resolve(ret as image.PixelMap);
        }).catch((err: NullishType) => {
          reject(err as BusinessError);
        });
      });
    }
  }

  export interface ColorPicker {
    getMainColor(): Promise<Color>;
    getMainColorSync(): Color;
    getLargestProportionColor(): Color;
    getTopProportionColors(colorCount: number): Array<Color | null>;
    getHighestSaturationColor(): Color;
    getAverageColor(): Color;
    isBlackOrWhiteOrGrayColor(color: number): boolean;
  }

  export class ColorPickerInternal implements ColorPicker {
    private nativeObj: long = 0;

    constructor(context:long) {
      if (this.nativeObj == 0) {
        this.nativeObj = context;
      }
    }

    public native getMainColorNative(): Promise<Color>;
    public native getMainColorSyncNative(): Color;
    public native getLargestProportionColorNative(): Color;
    public native getTopProportionColorsNative(colorCount: number): Array<Color | null>;
    public native getHighestSaturationColorNative(): Color;
    public native getAverageColorNative(): Color;
    public native isBlackOrWhiteOrGrayColorNative(color: number): boolean;

    public getMainColor(): Promise<Color> {
      return new Promise<Color>((resolve: (value: Color) => void,
        reject: (error: BusinessError) => void) => {
        taskpool.execute((): Color => {
          let color = this.getMainColor();
          return color;
        }).then((ret: NullishType) => {
          resolve(ret as Color);
        }).catch((err: NullishType) => {
          reject(err as BusinessError);
        });
      });
    }
    public native getMainColorSync(): Color {
      return this.getMainColorNative();
    }
    public native getLargestProportionColor(): Color {
      return this.getLargestProportionColorNative();
    }
    public native getTopProportionColors(colorCount: number): Array<Color | null> {
      return this.getTopProportionColorsNative(colorCount);
    }
    public native getHighestSaturationColor(): Color {
      return this.getHighestSaturationColorNative();
    }
    public native getAverageColor(): Color {
      return this.getAverageColorNative();
    }
    public native isBlackOrWhiteOrGrayColor(color: number): boolean {
      return this.isBlackOrWhiteOrGrayColorNative(color);
    }
  }

  export native function createEffect(source: image.PixelMap): Filter;

  export native function createColorPicker(source: image.PixelMap): Promise<ColorPicker> {
    return new Promise<ColorPicker>((resolve : (v: ColorPicker) => void, reject: RejectString) => {
      let cb = (): ColorPicker => { return this.createColorPicker1(source) };
      taskpool.execute(cb).then((ret: NullishType): void => {
        if (ret === null || ret === undefined) {
          let ret1: BusinessError<string> = {
            code: -1,
            data: "Operation failed",
            name: "",
            message: ""
          };
          reject(ret1);
        } else {
          let colorpicker = ret as ColorPicker;
          resolve(colorpicker);
        }
      });
    });
  }

  export native function createColorPicker(source: image.PixelMap, region: Array<number>): Promise<ColorPicker> {
    return new Promise<ColorPicker>((resolve : (v: ColorPicker) => void, reject: RejectString) => {
      let cb = (): ColorPicker => { return this.createColorPicker2(source, region) };
      taskpool.execute(cb).then((ret: NullishType): void => {
        if (ret === null || ret === undefined) {
          let ret1: BusinessError<string> = {
            code: -1,
            data: "Operation failed",
            name: "",
            message: ""
          };
          reject(ret1);
        } else {
          let colorpicker = ret as ColorPicker;
          resolve(colorpicker);
        }
      });
    });
  }

  export native function createColorPicker(source: image.PixelMap, callback: AsyncCallback<ColorPicker>): void {
    let task = new taskpool.Task(() =>this.createColorPicker1(source));
    let p1 = taskpool.execute(task);
    p1.then((ret: NullishType) => {
      let eNull: BusinessError<void> = {
        code: -1,
        name: "",
        message: ""
      };
      if (ret === null || ret === undefined) {
        eNull.code = -1;
        callback(eNull, undefined);
      } else {
        let result = ret as ColorPicker;
        eNull.code = 0;
        callback(eNull, result);
      }
    });
  }

  export native function createColorPicker(source: image.PixelMap, region: Array<number>, callback: AsyncCallback<ColorPicker>): void {
    let task = new taskpool.Task(() =>this.createColorPicker2(source, region));
    let p1 = taskpool.execute(task);
    p1.then((ret: NullishType) => {
      let eNull: BusinessError<void> = {
        code: -1,
        name: "",
        message: ""
      };
      if (ret === null || ret === undefined) {
        eNull.code = -1;
        callback(eNull, undefined);
      } else {
        let result = ret as ColorPicker;
        eNull.code = 0;
        callback(eNull, result);
      }
    });
  }

  export native function createColorPicker1(source: image.PixelMap): ColorPicker
  export native function createColorPicker2(source: image.PixelMap, region: Array<number>): ColorPicker

}

export default effectKit;