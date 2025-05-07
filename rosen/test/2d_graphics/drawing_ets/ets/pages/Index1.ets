/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

import router from '@ohos.router';
import window from '@ohos.window';
import common2D from "@ohos.graphics.common2D";

import common from '@ohos.app.ability.common'

@Entry
@Component

struct Third {
  @State message: string = 'Stage Test'

  build() {
    Row() {
      Column() {
        Text(this.message)
          .fontSize(30)
          .fontWeight(FontWeight.Bold)

        Button('BasicComponents')
          .margin({ top: 20 })
          .onClick(() => {
            //            WindowS.initSubWindow(this.subWindow, windowAttribute)
            let color:common2D.Color = {alpha:1,red:1,green:2,blue:3};
            router.pushUrl({ url: 'pages/BasicComponents' })
          })

        Button('UIInterface')
          .margin({ top: 20 })
          .onClick(() => {
            router.pushUrl({ url: 'pages/UIInterface' })
          })

        Button('Animation')
          .margin({ top: 20 })
          .onClick(() => {
            router.pushUrl({ url: 'pages/Animation' })
          })

        Button('Event')
          .margin({ top: 20 })
          .onClick(() => {
            router.pushUrl({ url: 'pages/Event' })
          })

        Button('Resource')
          .margin({ top: 20 })
          .onClick(() => {
            console.log("resource click")
            router.pushUrl({ url: 'pages/Resource' })
          })

        Button('Window')
          .margin({ top: 20 })
          .onClick(() => {
            router.pushUrl({ url: 'pages/Window' })
          })
        Button('Color Space')
          .margin({ top: 20 })
          .onClick(() => {
            router.pushUrl({ url: 'pages/colorspace' })
          })

      }
      .width('100%')
    }
    .height('100%')
  }



}