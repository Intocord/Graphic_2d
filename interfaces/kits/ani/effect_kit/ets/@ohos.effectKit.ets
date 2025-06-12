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
//新增
import { Color } from '@ohos.effectKit.Color';
//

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
  //新增
  export interface Color {
    alpha: number;
    blue: number;
    green: number;
    red: number;
  }

  export class ColorInternal implements Color {
    alpha: number;
    blue: number;
    green: number;
    red: number;
  }
  //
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

  export native function createEffect(source: image.PixelMap): Filter;

  //新增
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
  //
}

export default effectKit;