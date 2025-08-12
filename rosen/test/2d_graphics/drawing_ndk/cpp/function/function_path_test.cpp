/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "function/function_path_test.h"

#include <cstdint>
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_types.h>

#include "common/log_common.h"

const int PEN_WIDTH = 5;

/*
@CaseID:SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3301
@Description:
    1、OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为左上角1
    2、OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为左上角2
    3、OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为左上角3
    4、OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CW
    5、OH_Drawing_PathAddRectWithInitialCorner接口绘制图形，一半画布内，一半画布外
    6、OH_Drawing_PathAddRectWithInitialCorner接口绘制图形，全部画布外
@Step:
    1、demo中第二个选择框覆盖所有模式（cpu-xcomponent、
    gpu-xcomponent、gpu-xnode）Testcase中输入，Testcase中输入
    functionPathAddRectWithInitialCornerTest，点击draw按钮
@Result:
    1、demo打开正常不会闪退，无crash产生，4个100*100的黑色正方形，1个一半在画布外的黑色正方形
 */
void FunctionPathAddRectWithInitialCornerTest::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    // OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为1
    OH_Drawing_Rect* rect1 = OH_Drawing_RectCreate(0, 0, 100, 100); // 100, 100 for test
    OH_Drawing_PathAddRectWithInitialCorner(path, rect1, PATH_DIRECTION_CCW, 1); // 1 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为2
    OH_Drawing_PathReset(path);
    OH_Drawing_Rect* rect2 = OH_Drawing_RectCreate(150, 0, 250, 100); // 150, 0, 250, 100 for test
    OH_Drawing_PathAddRectWithInitialCorner(path, rect2, PATH_DIRECTION_CCW, 2); // 2 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CCW，第四个参数设置为3
    OH_Drawing_PathReset(path);
    OH_Drawing_Rect* rect3 = OH_Drawing_RectCreate(0, 150, 100, 250); // 0, 150, 100, 250 for test
    OH_Drawing_PathAddRectWithInitialCorner(path, rect3, PATH_DIRECTION_CCW, 3); // 3 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathAddRectWithInitialCorner接口正常入參验证第三个参数为PATH_DIRECTION_CW
    OH_Drawing_PathReset(path);
    OH_Drawing_Rect* rect4 = OH_Drawing_RectCreate(150, 150, 250, 250); // 150, 150, 250, 250 for test
    OH_Drawing_PathAddRectWithInitialCorner(path, rect4, PATH_DIRECTION_CW, 1);
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathAddRectWithInitialCorner接口绘制图形，一半画布内，一半画布外
    OH_Drawing_PathReset(path);
    OH_Drawing_Rect* rect5 = OH_Drawing_RectCreate(-50, 300, 50, 400); // -50, 300, 50, 400 for test
    OH_Drawing_PathDirection pathDirection = PATH_DIRECTION_CCW;
    OH_Drawing_PathAddRectWithInitialCorner(path, rect5, pathDirection, 1);
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathAddRectWithInitialCorner接口绘制图形，全部画布外
    OH_Drawing_PathReset(path);
    OH_Drawing_Rect* rect6 = OH_Drawing_RectCreate(-200, -200, -100, -100); // -200, -200, -100, -100 for test
    OH_Drawing_PathAddRectWithInitialCorner(path, rect6, PATH_DIRECTION_CCW, 1);
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("FunctionPathAddRectWithInitialCornerTest OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_RectDestroy(rect1);
    OH_Drawing_RectDestroy(rect2);
    OH_Drawing_RectDestroy(rect3);
    OH_Drawing_RectDestroy(rect4);
    OH_Drawing_RectDestroy(rect5);
    OH_Drawing_RectDestroy(rect6);
}

/*
@CaseID:SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3401
@Description:
    1、OH_Drawing_PathRCubicTo接口绘制图形，一半画布内，一半画布外
    2、OH_Drawing_PathRCubicTo接口绘制图形，全部画布外
@Step:
    1、demo中第二个选择框覆盖所有模式（cpu-xcomponent、
    gpu-xcomponent、gpu-xnode）Testcase中输入，Testcase中输入
    functionPathRCubicToTest，点击draw按钮
@Result:
    1、demo打开正常不会闪退，无crash产生，1条红色曲线
 */
void FunctionPathRCubicToTest::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, DRAW_COLORRED);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    // OH_Drawing_PathRCubicTo接口绘制图形，一半画布内，一半画布外
    OH_Drawing_PathRCubicTo(path, -200, -200, -150, -150, 200, 200); //-200, -200, -150, -150, 200, 200  for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathRCubicTo接口绘制图形，全部画布外
    OH_Drawing_PathReset(path);
    OH_Drawing_PathRCubicTo(path, -200, -200, -130, -130, -10, -10); // -200, -200, -130, -130, -10, -10 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("FunctionPathRCubicToTest OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

/*
@CaseID:SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3501
@Description:
    1、OH_Drawing_PathRConicTo接口正常入参验证第六个参数是小于等于0的数
    2、OH_Drawing_PathRConicTo接口正常入参验证第六个参数是1
    3、OH_Drawing_PathRConicTo接口绘制图形，一半画布内，一半画布外
    4、OH_Drawing_PathRConicTo接口绘制图形，全部画布外
@Step:
    1、demo中第二个选择框覆盖所有模式（cpu-xcomponent、
    gpu-xcomponent、gpu-xnode）Testcase中输入，Testcase中输入
    functionPathRConicToTest，点击draw按钮
@Result:
    1、demo打开正常不会闪退，无crash产生，3条青色曲线
 */
void FunctionPathRConicToTest::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    // OH_Drawing_PathRConicTo接口正常入参验证第六个参数是小于等于0的数
    OH_Drawing_PathRConicTo(path, 100, 100, 200, 150, 0); // 100, 100, 200, 150, 0 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathRConicTo接口正常入参验证第六个参数是1
    OH_Drawing_PathReset(path);
    OH_Drawing_PathRConicTo(path, 100, 200, 200, 250, 1); // 100, 200, 200, 250, 1 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathRConicTo接口绘制图形，一半画布内，一半画布外
    OH_Drawing_PathReset(path);
    OH_Drawing_PathRConicTo(path, -100, -100, 80, 100, 1); // -100, -100, 80, 100, 1 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathRConicTo接口绘制图形，全部画布外
    OH_Drawing_PathReset(path);
    OH_Drawing_PathRConicTo(path, -200, -200, -150, -100, 1); // -200, -200, -150, -100, 1 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("FunctionPathRConicToTest OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

/*
@CaseID:SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3601
@Description:
    1、OH_Drawing_PathRQuadTo接口绘制图形，一半画布内，一半画布外
    2、OH_Drawing_PathRQuadTo接口绘制图形，全部画布外
@Step:
    1、demo中第二个选择框覆盖所有模式（cpu-xcomponent、
    gpu-xcomponent、gpu-xnode）Testcase中输入，Testcase中输入
    functionPathRQuadToTest，点击draw按钮
@Result:
    1、demo打开正常不会闪退，无crash产生，1条青色曲线
 */
void FunctionPathRQuadToTest::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    // OH_Drawing_PathRQuadTo接口绘制图形，一半画布内，一半画布外
    OH_Drawing_PathRQuadTo(path, -200, -200, 150, 100); // -200, -200, 150, 100 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathRQuadTo接口绘制图形，全部画布外
    OH_Drawing_PathReset(path);
    OH_Drawing_PathRQuadTo(path, -300, -300, -150, -100); // -300, -300, -150, -100 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("FunctionPathRQuadToTest OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

/*
@CaseID:SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3701
@Description:
    1、OH_Drawing_PathRLineTo接口绘制图形，一半画布内，一半画布外
    2、OH_Drawing_PathRLineTo接口绘制图形，全部画布外
@Step:
    1、demo中第二个选择框覆盖所有模式（cpu-xcomponent、
    gpu-xcomponent、gpu-xnode）Testcase中输入，Testcase中输入
    functionPathRLineToTest，点击draw按钮
@Result:
    1、demo打开正常不会闪退，无crash产生，1条青色直线
 */
void FunctionPathRLineToTest::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    // OH_Drawing_PathRLineTo接口绘制图形，一半画布内，一半画布外
    OH_Drawing_PathRMoveTo(path, -100, -100); // -100, -100 for test
    OH_Drawing_PathRLineTo(path, 200, 200);   // 200, 200 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathRLineTo接口绘制图形，全部画布外
    OH_Drawing_PathReset(path);
    OH_Drawing_PathRMoveTo(path, -200, -200); // -200, -200 for test
    OH_Drawing_PathRLineTo(path, -100, -100); // -100, -100 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("FunctionPathRLineToTest OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

/*
@CaseID:SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3801
@Description:
    1、OH_Drawing_PathRMoveTo接口绘制图形，一半画布内，一半画布外
    2、OH_Drawing_PathRMoveTo接口绘制图形，全部画布外
@Step:
    1、demo中第二个选择框覆盖所有模式（cpu-xcomponent、
    gpu-xcomponent、gpu-xnode）Testcase中输入，Testcase中输入
    functionPathRMoveToTest，点击draw按钮
@Result:
    1、demo打开正常不会闪退，无crash产生，1条青色直线
 */
void FunctionPathRMoveToTest::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    // OH_Drawing_PathRMoveTo接口绘制图形，一半画布内，一半画布外
    OH_Drawing_PathRMoveTo(path, -200, -200); // -200, -200 for test
    OH_Drawing_PathRLineTo(path, 300, 300);   // 300, 300 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathRMoveTo接口绘制图形，全部画布外
    OH_Drawing_PathReset(path);
    OH_Drawing_PathRMoveTo(path, -100, -100); // -100, -100 for test
    OH_Drawing_PathRLineTo(path, -200, -200); // -200, -200 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("FunctionPathRMoveToTest OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

/*
@CaseID:SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_3901
@Description:
    1、OH_Drawing_PathConicTo接口正常入参验证第六个参数是小于等于0的数
    2、OH_Drawing_PathConicTo接口正常入参验证第六个参数是1
    3、OH_Drawing_PathConicTo接口绘制图形，一半画布内，一半画布外
    4、OH_Drawing_PathConicTo接口绘制图形，全部画布外
@Step:
    1、demo中第二个选择框覆盖所有模式（cpu-xcomponent、
    gpu-xcomponent、gpu-xnode）Testcase中输入，Testcase中输入
    functionPathConicToTest，点击draw按钮
@Result:
    1、demo打开正常不会闪退，无crash产生，3条青色曲线
 */
void FunctionPathConicToTest::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    // OH_Drawing_PathConicTo接口正常入参验证第六个参数是小于等于0的数
    OH_Drawing_PathConicTo(path, 100, 300, 400, 400, 0); // 100, 300, 400, 400, 0 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathConicTo接口正常入参验证第六个参数是1
    OH_Drawing_PathReset(path);
    OH_Drawing_PathConicTo(path, 100, 400, 400, 500, 1); // 100, 400, 400, 500, 1 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathConicTo接口绘制图形，一半画布内，一半画布外
    OH_Drawing_PathReset(path);
    OH_Drawing_PathConicTo(path, -100, -100, 180, 100, 1); // -100, -100, 180, 100, 1 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathConicTo接口绘制图形，全部画布外
    OH_Drawing_PathReset(path);
    OH_Drawing_PathConicTo(path, -100, -100, -180, -160, 1); // -100, -100, -180, -160, 1 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("FunctionPathConicToTest OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

/*
@CaseID:SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_4001
@Description:
    1、OH_Drawing_PathArcTo接口正常入参验证第七个参数为负数
    2、OH_Drawing_PathArcTo接口绘制图形，一半画布内，一半画布外
    3、OH_Drawing_PathArcTo接口绘制图形，全部画布外
@Step:
    1、demo中第二个选择框覆盖所有模式（cpu-xcomponent、
    gpu-xcomponent、gpu-xnode）Testcase中输入，Testcase中输入
    functionPathRConicToTest，点击draw按钮
@Result:
    1、demo打开正常不会闪退，无crash产生，2条青色曲线
 */
void FunctionPathArcToTest::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, PEN_WIDTH);
    OH_Drawing_PenSetColor(pen, 0xff00ffff);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    // OH_Drawing_PathArcTo接口正常入参验证第七个参数为负数
    OH_Drawing_PathArcTo(path, 100, 100, 300, 400, 0, -180); // 100, 100, 300, 400, 0, -180 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathArcTo接口绘制图形，一半画布内，一半画布外
    OH_Drawing_PathReset(path);
    OH_Drawing_PathArcTo(path, -100, -100, 300, 500, 0, -180); // -100, -100, 300, 500, 0, -180 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    // OH_Drawing_PathArcTo接口绘制图形，全部画布外
    OH_Drawing_PathReset(path);
    OH_Drawing_PathArcTo(path, -100, -100, -300, -400, 0, -180); // -100, -100, -300, -400, 0, -180 for test
    OH_Drawing_CanvasDrawPath(canvas, path);
    DRAWING_LOGI("FunctionPathArcToTest OnTestFunction");
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
}

/*
@CaseID:SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_4101
@Description:
    1、OH_Drawing_PathApproximate接口正常入参验证第三个参数为空 获取count
    2、OH_Drawing_PathApproximate接口正常入参验证第一个参数为空
    3、OH_Drawing_PathApproximate接口正常入参验证第二个参数小于0
    4、OH_Drawing_PathApproximate接口正常入参验证第四个参数为空
    5、OH_Drawing_PathApproximate接口正常入参
    6、OH_Drawing_PathApproximate接口绘制图形
@Step:
    1、demo中第二个选择框覆盖所有模式（cpu-xcomponent、
    gpu-xcomponent、gpu-xnode）Testcase中输入，Testcase中输入
    functionPathIsInterpolateTest，点击draw按钮
@Result:
    1、deveco打印返回的错误码日志为0
    2-4、deveco打印返回的错误码日志非0
    5、deveco打印返回的错误码日志为0
    6、绘制红色近似路径
 */
void FunctionPathApproximateTest::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("FunctionPathApproximateTest OnTestFunction");
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, 3); // 3 for test
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path, 10, 10);                       // 10, 10 for test
    OH_Drawing_PathLineTo(path, 50, 30);                       // 50, 30 for test
    OH_Drawing_PathArcTo(path, 100, 100, 800, 800, 0, 359);    // 100, 100, 800, 800, 0, 359 for test
    OH_Drawing_PathCubicTo(path, 200, 50, 300, 100, 500, 500); // 200, 50, 300, 100, 500, 500 for test
    OH_Drawing_PathQuadTo(path, 150, 150, 200, 0);             // 150, 150, 200, 0 for test
    OH_Drawing_PathConicTo(path, 350, 350, 500, 550, 0.5);     // 350, 350, 500, 550, 0.5 for test
    float acceptableError = 0.1f;                              // 0.1f for test
    uint32_t count = 0;
    // OH_Drawing_PathApproximate接口正常入参验证第三个参数为空 获取count
    OH_Drawing_ErrorCode errorCode1 = OH_Drawing_PathApproximate(path, acceptableError, nullptr, &count);
    DRAWING_LOGE("FunctionPathApproximateTest::OnTestFunction test code1=%{public}d", errorCode1);
    if (count <= 0) {
        DRAWING_LOGE("FunctionPathApproximateTest::OnTestFunction count is zero, test failed");
        OH_Drawing_PenDestroy(pen);
        OH_Drawing_PathDestroy(path);
        return;
    }
    float* points = new float[count];
    // OH_Drawing_PathApproximate接口正常入参验证第一个参数为空
    OH_Drawing_ErrorCode errorCode2 = OH_Drawing_PathApproximate(nullptr, acceptableError, points, &count);
    DRAWING_LOGE("FunctionPathApproximateTest::OnTestFunction test code2=%{public}d", errorCode2);
    // OH_Drawing_PathApproximate接口正常入参验证第二个参数小于0
    OH_Drawing_ErrorCode errorCode3 = OH_Drawing_PathApproximate(path, -1.0f, points, &count);
    DRAWING_LOGE("FunctionPathApproximateTest::OnTestFunction test code3=%{public}d", errorCode3);
    // OH_Drawing_PathApproximate接口正常入参验证第四个参数为空
    OH_Drawing_ErrorCode errorCode4 = OH_Drawing_PathApproximate(path, acceptableError, points, nullptr);
    DRAWING_LOGE("FunctionPathApproximateTest::OnTestFunction test code4=%{public}d", errorCode4);
    // OH_Drawing_PathApproximate接口正常入参
    OH_Drawing_ErrorCode errorCode5 = OH_Drawing_PathApproximate(path, acceptableError, points, &count);
    DRAWING_LOGE("FunctionPathApproximateTest::OnTestFunction test code5=%{public}d", errorCode5);
    // OH_Drawing_PathApproximate接口绘制图形
    OH_Drawing_Path* approximatePath = OH_Drawing_PathCreate();
    for (uint32_t i = 0; i < count; i += 3) { // 3 for the test
        if (i == 0) {
            OH_Drawing_PathMoveTo(approximatePath, points[i + 1], points[i + 2]); // 2 for the test
        } else {
            OH_Drawing_PathLineTo(approximatePath, points[i + 1], points[i + 2]); // 2 for the test
        }
    }
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawPath(canvas, approximatePath);
    OH_Drawing_CanvasDetachPen(canvas);
    DRAWING_LOGI("FunctionPathApproximateTest OnTestFunction");
    // 释放
    if (points != nullptr) {
        delete[] points;
        points = nullptr;
    }
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_PathDestroy(approximatePath);
}

/*
@CaseID:SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_4201
@Description:
    1、OH_Drawing_PathInterpolate接口正常入参验证第一个参数为空
    2、OH_Drawing_PathInterpolate接口正常入参验证第二个参数为空
    3、OH_Drawing_PathInterpolate接口正常入参验证第三个参数为小于0
    4、OH_Drawing_PathInterpolate接口正常入参验证第三个参数为大于1
    5、OH_Drawing_PathInterpolate接口正常入参验证第四个参数为空
    6、OH_Drawing_PathInterpolate接口正常入参验证第五个参数为空
    7、OH_Drawing_PathInterpolate接口正常入参验证第三个参数为等于0
    8、OH_Drawing_PathInterpolate接口绘制图形
    9、OH_Drawing_PathInterpolate接口正常入参验证第三个参数为等于1
    10、OH_Drawing_PathInterpolate接口绘制图形
    11、OH_Drawing_PathInterpolate接口正常入参验证第三个参数为等于0.5
    12、OH_Drawing_PathInterpolate接口绘制图形
@Step:
    1、demo中第二个选择框覆盖所有模式（cpu-xcomponent、
    gpu-xcomponent、gpu-xnode）Testcase中输入，Testcase中输入
    functionPathInterpolateTest，点击draw按钮
@Result:
    1-6、deveco打印插值失败日志
    7、deveco打印插值成功日志
    8、绘制插值路径与插值路径一致 红色路径
    9、deveco打印插值成功日志
    10、绘制插值路径与被插值路径一致 绿色路径
    11、deveco打印插值成功日志
    12、绘制插值路径 蓝色路径
 */
void FunctionPathInterpolateTest::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("FunctionPathInterpolateTest OnTestFunction");
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, 10); // 10 for test
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path, 50, 50);             // 50, 50 for test
    OH_Drawing_PathLineTo(path, 100, 150);           // 100, 150 for test
    OH_Drawing_PathQuadTo(path, 300, 200, 350, 400); // 300, 200, 350, 400 for test
    OH_Drawing_Path* other = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(other, 100, 50); // 100, 50 for test
    OH_Drawing_PathLineTo(other, 200, 300); // 200, 300 for test
    OH_Drawing_PathQuadTo(other, 300, 350, 500, 800); // 300, 350, 500, 800 for test
    OH_Drawing_Path* interpolatedPath = OH_Drawing_PathCreate();
    // OH_Drawing_PathInterpolate接口正常入参验证第一个参数为空
    bool result1 = false;
    OH_Drawing_PathInterpolate(nullptr, other, 0.5, &result1, interpolatedPath); // 0.5 for test
    DRAWING_LOGI("FunctionPathInterpolateTest OnTestFunction result1=%{public}s", result1 ? "true" : "false");
    // OH_Drawing_PathInterpolate接口正常入参验证第二个参数为空
    bool result2 = false;
    OH_Drawing_PathInterpolate(path, nullptr, 0.5, &result2, interpolatedPath); // 0.5 for test
    DRAWING_LOGI("FunctionPathInterpolateTest OnTestFunction result2=%{public}s", result2 ? "true" : "false");
    // OH_Drawing_PathInterpolate接口正常入参验证第三个参数为小于0
    bool result3 = false;
    OH_Drawing_PathInterpolate(path, other, -1.0, &result3, interpolatedPath); // -1.0 for test
    DRAWING_LOGI("FunctionPathInterpolateTest OnTestFunction result3=%{public}s", result3 ? "true" : "false");
    // OH_Drawing_PathInterpolate接口正常入参验证第三个参数为大于1
    bool result4 = false;
    OH_Drawing_PathInterpolate(path, other, 2, &result4, interpolatedPath); // 2 for test
    DRAWING_LOGI("FunctionPathInterpolateTest OnTestFunction result4=%{public}s", result4 ? "true" : "false");
    // OH_Drawing_PathInterpolate接口正常入参验证第四个参数为空
    bool result5 = false;
    OH_Drawing_PathInterpolate(path, other, 0.5, nullptr, interpolatedPath); // 0.5 for test
    DRAWING_LOGI("FunctionPathInterpolateTest OnTestFunction result5=%{public}s", result5 ? "true" : "false");
    // OH_Drawing_PathInterpolate接口正常入参验证第五个参数为空
    bool result6 = false;
    OH_Drawing_PathInterpolate(path, other, 0.5, &result6, nullptr); // 0.5 for test
    DRAWING_LOGI("FunctionPathInterpolateTest OnTestFunction result6=%{public}s", result6 ? "true" : "false");
    // OH_Drawing_PathInterpolate接口正常入参验证第三个参数为等于0
    bool result7 = false;
    OH_Drawing_PathInterpolate(path, other, 0.0, &result7, interpolatedPath);
    DRAWING_LOGI("FunctionPathInterpolateTest OnTestFunction result7=%{public}s", result7 ? "true" : "false");
    // OH_Drawing_PathInterpolate接口绘制图形
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawPath(canvas, interpolatedPath);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PathReset(interpolatedPath);
    // OH_Drawing_PathInterpolate接口正常入参验证第三个参数为等于1
    bool result8 = false;
    OH_Drawing_PathInterpolate(path, other, 1.0, &result8, interpolatedPath);
    DRAWING_LOGI("FunctionPathInterpolateTest OnTestFunction result8=%{public}s", result8 ? "true" : "false");
    // OH_Drawing_PathInterpolate接口绘制图形
    OH_Drawing_PenSetColor(pen, 0xFF00FF00);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawPath(canvas, interpolatedPath);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PathReset(interpolatedPath);
    // OH_Drawing_PathInterpolate接口正常入参验证第三个参数为等于0.5
    bool result9 = false;
    OH_Drawing_PathInterpolate(path, other, 0.5, &result9, interpolatedPath); // 0.5 for test
    DRAWING_LOGI("FunctionPathInterpolateTest OnTestFunction result9=%{public}s", result9 ? "true" : "false");
    // OH_Drawing_PathInterpolate接口绘制图形
    OH_Drawing_PenSetColor(pen, 0xFF0000FF);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawPath(canvas, interpolatedPath);
    OH_Drawing_CanvasDetachPen(canvas);
    DRAWING_LOGI("FunctionPathInterpolateTest OnTestFunction");
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_PathDestroy(other);
    OH_Drawing_PathDestroy(interpolatedPath);
}

/*
@CaseID:SUB_BASIC_GRAPHICS_FUNCTION_DRAWING_NDK_PATH_4301
@Description:
    1、OH_Drawing_PathIsInterpolate接口正常入参验证第一个参数为空
    2、OH_Drawing_PathIsInterpolate接口正常入参验证第二个参数为空
    3、OH_Drawing_PathIsInterpolate接口正常入参验证第三个参数为空
    4、OH_Drawing_PathIsInterpolate接口正常入参（两个路径相同结构不同）
    5、OH_Drawing_PathIsInterpolate接口正常入参（两个路径相同结构，不同顺序）
    6、OH_Drawing_PathIsInterpolate接口正常入参（两个路径相同结构与顺序）
    7、OH_Drawing_PathIsInterpolate接口正常入参（两个路径相同结构与顺序，Conic权重不一致）
    8、OH_Drawing_PathIsInterpolate接口正常入参（两个路径相同结构与顺序，Conic权重一致）
    9、OH_Drawing_PathIsInterpolate接口绘制图形
@Step:
    1、demo中第二个选择框覆盖所有模式（cpu-xcomponent、
    gpu-xcomponent、gpu-xnode）Testcase中输入，Testcase中输入
    functionPathIsInterpolateTest，点击draw按钮
@Result:
    1-5、deveco打印路径是否插值兼容失败日志
    6、deveco打印路径是否插值兼容成功日志
    7、deveco打印路径是否插值兼容失败日志
    8、deveco打印路径是否插值兼容成功日志
    9、绘制路径 红色和绿色路径
 */
void FunctionPathIsInterpolateTest::OnTestFunction(OH_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("FunctionPathIsInterpolateTest OnTestFunction");
    OH_Drawing_Pen* pen = OH_Drawing_PenCreate();
    OH_Drawing_PenSetWidth(pen, 10); // 10 for test
    OH_Drawing_Path* path = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(path, 50, 50);             // 50, 50 for test
    OH_Drawing_PathLineTo(path, 100, 150);           // 100, 150 for test
    OH_Drawing_PathQuadTo(path, 300, 200, 350, 400); // 300, 200, 350, 400 for test
    OH_Drawing_Path* other = OH_Drawing_PathCreate();
    OH_Drawing_PathMoveTo(other, 100, 50);  // 100, 50 for test
    OH_Drawing_PathLineTo(other, 200, 300); // 200, 300 for test
    // OH_Drawing_PathIsInterpolate接口正常入参验证第一个参数为空
    bool result1 = false;
    OH_Drawing_PathIsInterpolate(nullptr, other, &result1);
    DRAWING_LOGI("FunctionPathIsInterpolateTest OnTestFunction result1=%{public}s", result1 ? "true" : "false");
    // OH_Drawing_PathIsInterpolate接口正常入参验证第二个参数为空
    bool result2 = false;
    OH_Drawing_PathIsInterpolate(path, nullptr, &result2);
    DRAWING_LOGI("FunctionPathIsInterpolateTest OnTestFunction result2=%{public}s", result2 ? "true" : "false");
    // OH_Drawing_PathIsInterpolate接口正常入参验证第三个参数为空
    bool result3 = false;
    OH_Drawing_PathIsInterpolate(path, other, nullptr);
    DRAWING_LOGI("FunctionPathIsInterpolateTest OnTestFunction result3=%{public}s", result3 ? "true" : "false");
    // OH_Drawing_PathIsInterpolate接口正常入参（两个路径相同结构不同）
    bool result4 = false;
    OH_Drawing_PathIsInterpolate(path, other, &result4);
    DRAWING_LOGI("FunctionPathIsInterpolateTest OnTestFunction result4=%{public}s", result4 ? "true" : "false");
    // OH_Drawing_PathIsInterpolate接口正常入参（两个路径相同结构，不同顺序）
    bool result5 = false;
    OH_Drawing_PathReset(other);
    OH_Drawing_PathMoveTo(other, 50, 50);             // 50, 50 for test
    OH_Drawing_PathQuadTo(other, 100, 200, 350, 400); // 100, 200, 350, 400 for test
    OH_Drawing_PathLineTo(other, 500, 550);           // 500, 550 for test
    OH_Drawing_PathIsInterpolate(path, other, &result5);
    DRAWING_LOGI("FunctionPathIsInterpolateTest OnTestFunction result5=%{public}s", result5 ? "true" : "false");
    // OH_Drawing_PathIsInterpolate接口正常入参（两个路径相同结构与顺序）
    bool result6 = false;
    OH_Drawing_PathReset(other);
    OH_Drawing_PathMoveTo(other, 50, 50);             // 50, 50 for test
    OH_Drawing_PathLineTo(other, 100, 150);           // 100, 150 for test
    OH_Drawing_PathQuadTo(other, 300, 200, 350, 400); // 300, 200, 350, 400 for test
    OH_Drawing_PathIsInterpolate(path, other, &result6);
    DRAWING_LOGI("FunctionPathIsInterpolateTest OnTestFunction result6=%{public}s", result6 ? "true" : "false");
    // OH_Drawing_PathIsInterpolate接口正常入参（两个路径相同结构与顺序，Conic权重不一致）
    bool result7 = false;
    OH_Drawing_PathConicTo(path, 350, 150, 400, 400, 0.1f);  // 350, 150, 400, 400, 0.1f for test
    OH_Drawing_PathConicTo(other, 550, 150, 600, 600, 0.5f); // 550, 150, 600, 600, 0.5f for test
    OH_Drawing_PathIsInterpolate(path, other, &result7);
    DRAWING_LOGI("FunctionPathIsInterpolateTest OnTestFunction result7=%{public}s", result7 ? "true" : "false");
    // OH_Drawing_PathIsInterpolate接口正常入参（两个路径相同结构与顺序，Conic权重一致）
    bool result8 = false;
    OH_Drawing_PathReset(path);
    OH_Drawing_PathReset(other);
    OH_Drawing_PathLineTo(path, 100, 150);                   // 100, 150 for test
    OH_Drawing_PathConicTo(path, 350, 150, 400, 400, 0.5f);  // 350, 150, 400, 400, 0.5f for test
    OH_Drawing_PathLineTo(other, 10, 50);                    // 10, 50 for test
    OH_Drawing_PathConicTo(other, 550, 150, 600, 600, 0.5f); // 550, 150, 600, 600, 0.5f for test
    OH_Drawing_PathIsInterpolate(path, other, &result8);
    DRAWING_LOGI("FunctionPathIsInterpolateTest OnTestFunction result8=%{public}s", result8 ? "true" : "false");
    // OH_Drawing_PathIsInterpolate接口绘制图形
    OH_Drawing_PenSetColor(pen, 0xFFFF0000);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawPath(canvas, path);
    OH_Drawing_CanvasDetachPen(canvas);
    OH_Drawing_PenSetColor(pen, 0xFF00FF00);
    OH_Drawing_CanvasAttachPen(canvas, pen);
    OH_Drawing_CanvasDrawPath(canvas, other);
    OH_Drawing_CanvasDetachPen(canvas);
    DRAWING_LOGI("FunctionPathIsInterpolateTest OnTestFunction");
    OH_Drawing_PenDestroy(pen);
    OH_Drawing_PathDestroy(path);
    OH_Drawing_PathDestroy(other);
}