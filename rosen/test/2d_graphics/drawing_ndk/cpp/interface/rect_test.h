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

#ifndef INTERFACE_RECT_TEST_H
#define INTERFACE_RECT_TEST_H
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_rect.h>

#include "test_base.h"
#include "test_common.h"

class RectCreate : public TestBase {
public:
    explicit RectCreate(int type) : TestBase(type)
    {
        fileName_ = "RectCreate";
    };
    ~RectCreate() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RectIntersect : public TestBase {
public:
    explicit RectIntersect(int type) : TestBase(type)
    {
        fileName_ = "RectIntersect";
    };
    ~RectIntersect() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RectJoin : public TestBase {
public:
    explicit RectJoin(int type) : TestBase(type)
    {
        fileName_ = "RectJoin";
    };
    ~RectJoin() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RectSetLeft : public TestBase {
public:
    explicit RectSetLeft(int type) : TestBase(type)
    {
        fileName_ = "RectSetLeft";
    };
    ~RectSetLeft() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RectSetTop : public TestBase {
public:
    explicit RectSetTop(int type) : TestBase(type)
    {
        fileName_ = "RectSetTop";
    };
    ~RectSetTop() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RectSetRight : public TestBase {
public:
    explicit RectSetRight(int type) : TestBase(type)
    {
        fileName_ = "RectSetRight";
    };
    ~RectSetRight() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RectSetBottom : public TestBase {
public:
    explicit RectSetBottom(int type) : TestBase(type)
    {
        fileName_ = "RectSetBottom";
    };
    ~RectSetBottom() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RectGetLeft : public TestBase {
public:
    explicit RectGetLeft(int type) : TestBase(type)
    {
        fileName_ = "RectGetLeft";
    };
    ~RectGetLeft() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RectGetTop : public TestBase {
public:
    explicit RectGetTop(int type) : TestBase(type)
    {
        fileName_ = "RectGetTop";
    };
    ~RectGetTop() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RectGetRight : public TestBase {
public:
    explicit RectGetRight(int type) : TestBase(type)
    {
        fileName_ = "RectGetRight";
    };
    ~RectGetRight() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RectGetBottom : public TestBase {
public:
    explicit RectGetBottom(int type) : TestBase(type)
    {
        fileName_ = "RectGetBottom";
    };
    ~RectGetBottom() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RectGetHeight : public TestBase {
public:
    explicit RectGetHeight(int type) : TestBase(type)
    {
        fileName_ = "RectGetHeight";
    };
    ~RectGetHeight() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RectGetWidth : public TestBase {
public:
    explicit RectGetWidth(int type) : TestBase(type)
    {
        fileName_ = "RectGetWidth";
    };
    ~RectGetWidth() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

class RectCopy : public TestBase {
public:
    explicit RectCopy(int type) : TestBase(type)
    {
        fileName_ = "RectCopy";
    };
    ~RectCopy() override {};

protected:
    void OnTestPerformance(OH_Drawing_Canvas* canvas) override;
};

#endif // INTERFACE_RECT_TEST_H