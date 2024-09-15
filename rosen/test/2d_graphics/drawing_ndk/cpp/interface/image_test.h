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

#ifndef INTERFACE_IMAGE_TEST_H
#define INTERFACE_IMAGE_TEST_H
#include "test_base.h"

class ImageCreate : public TestBase {
public:
    explicit ImageCreate(int type) : TestBase(type)
    {
        fileName_ = "ImageCreate";
    };
    ~ImageCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class ImageBuildFromBitmap : public TestBase {
public:
    explicit ImageBuildFromBitmap(int type) : TestBase(type)
    {
        fileName_ = "ImageBuildFromBitmap";
    };
    ~ImageBuildFromBitmap() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class ImageGetWidth : public TestBase {
public:
    explicit ImageGetWidth(int type) : TestBase(type)
    {
        fileName_ = "ImageGetWidth";
    };
    ~ImageGetWidth() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class ImageGetHeight : public TestBase {
public:
    explicit ImageGetHeight(int type) : TestBase(type)
    {
        fileName_ = "ImageGetHeight";
    };
    ~ImageGetHeight() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class ImageGetImageInfo : public TestBase {
public:
    explicit ImageGetImageInfo(int type) : TestBase(type)
    {
        fileName_ = "ImageGetImageInfo";
    };
    ~ImageGetImageInfo() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // INTERFACE_IMAGE_TEST_H