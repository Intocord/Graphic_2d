/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include <gtest/gtest.h>
#include <hilog/log.h>
#include <memory>

#include "platform/common/rs_system_properties.h"
#include "render_context.h"
#include "render_context/new_render_context/render_context_gl.h"
#include "render_context/new_render_context/render_context_vulkan.h"

using namespace testing::ext;

namespace OHOS::Rosen {
class RenderContextTest : public testing::Test {
public:
    static constexpr HiviewDFX::HiLogLabel LOG_LABEL = { LOG_CORE, 0, "RenderContextTest" };
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void RenderContextTest::SetUpTestCase() {}
void RenderContextTest::TearDownTestCase() {}
void RenderContextTest::SetUp() {}
void RenderContextTest::TearDown() {}

/**
 * @tc.name: CreateEGLSurfaceTest001
 * @tc.desc: Verify the CreateEGLSurfaceTest001 of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, CreateEGLSurfaceTest001, Function | SmallTest | Level2)
{
#ifdef ACE_ENABLE_GL
    if (RSSystemProperties::IsUseVulkan()) {
        GTEST_LOG_(INFO) << "vulkan enable! skip opengl test case";
        return;
    }
    // start CreateEGLSurfaceTest001 test
    auto renderContext = RenderContext::Create();
    EGLSurface eglSurface =
        std::static_pointer_cast<RenderContextGL>(renderContext)->CreateEGLSurface(nullptr);
    EXPECT_EQ(eglSurface, EGL_NO_SURFACE);
#endif
}

/**
 * @tc.name: CreateEGLSurfaceTest002
 * @tc.desc: Verify the CreateEGLSurfaceTest002 of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, CreateEGLSurfaceTest002, Function | SmallTest | Level2)
{
#ifdef ACE_ENABLE_GL
    if (RSSystemProperties::IsUseVulkan()) {
        GTEST_LOG_(INFO) << "vulkan enable! skip opengl test case";
        return;
    }
    // start CreateEGLSurfaceTest002 test
    auto renderContext = RenderContext::Create();
    renderContext->InitializeEglContext();
    EGLSurface eglSurface =
        std::static_pointer_cast<RenderContextGL>(renderContext)->CreateEGLSurface(nullptr);
    EXPECT_EQ(eglSurface, EGL_NO_SURFACE);
#endif
}

/**
 * @tc.name: SetUpGrContextTest
 * @tc.desc: Verify the SetUpGrContextTest of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, SetUpGrContextTest, Function | SmallTest | Level2)
{
#ifdef ACE_ENABLE_GL
    if (RSSystemProperties::IsUseVulkan()) {
        GTEST_LOG_(INFO) << "vulkan enable! skip opengl test case";
        return;
    }
    // start SetUpGrContextTest test
    auto renderContext = RenderContext::Create();
    bool grContext = renderContext->SetUpGpuContext();
    EXPECT_EQ(grContext, false);
#endif
}

/**
 * @tc.name: AcquireSurfaceTest
 * @tc.desc: Verify the AcquireSurfaceTest of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, AcquireSurfaceTest, Function | SmallTest | Level2)
{
#ifdef ACE_ENABLE_GL
    if (RSSystemProperties::IsUseVulkan()) {
        GTEST_LOG_(INFO) << "vulkan enable! skip opengl test case";
        return;
    }
    // start AcquireSurfaceTest test
    auto renderContext = RenderContext::Create();
    auto renderContextGL = std::static_pointer_cast<RenderContextGL>(renderContext);
    auto surface = renderContextGL->AcquireSurface(0, 0);
    EXPECT_TRUE(surface == nullptr);
#endif
}

/**
 * @tc.name: QueryEglBufferAgeTest001
 * @tc.desc: Verify the QueryEglBufferAgeTest001 of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, QueryEglBufferAgeTest001, Function | SmallTest | Level2)
{
#ifdef ACE_ENABLE_GL
    if (RSSystemProperties::IsUseVulkan()) {
        GTEST_LOG_(INFO) << "vulkan enable! skip opengl test case";
        return;
    }
    // start QueryEglBufferAgeTest001 test
    auto renderContextGL = std::static_pointer_cast<RenderContextGL>(RenderContext::Create());
    EGLint bufferAge = renderContextGL->QueryEglBufferAge();
    EXPECT_EQ(bufferAge, EGL_UNKNOWN);
#endif
}

/**
 * @tc.name: QueryEglBufferAgeTest002
 * @tc.desc: Verify the QueryEglBufferAgeTest002 of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, QueryEglBufferAgeTest002, Function | SmallTest | Level2)
{
#ifdef ACE_ENABLE_GL
    if (RSSystemProperties::IsUseVulkan()) {
        GTEST_LOG_(INFO) << "vulkan enable! skip opengl test case";
        return;
    }
    // start QueryEglBufferAgeTest002 test
    auto renderContextGL = std::static_pointer_cast<RenderContextGL>(RenderContext::Create());
    EGLint bufferAge = renderContextGL->QueryEglBufferAge();
    EXPECT_EQ(bufferAge, EGL_UNKNOWN);
#endif
}

/**
 * @tc.name: ClearRedundantResourcesTest001
 * @tc.desc: Verify the ClearRedundantResourcesTest002 of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, ClearRedundantResourcesTest001, Level1)
{
#ifdef ACE_ENABLE_GL
    if (RSSystemProperties::IsUseVulkan()) {
        GTEST_LOG_(INFO) << "vulkan enable! skip opengl test case";
        return;
    }
    // start ClearRedundantResourcesTest001 test
    auto renderContext = RenderContext::Create();
    renderContext->InitializeEglContext();
    EXPECT_NE(renderContext->GetDrGPUContext(), nullptr);
    std::static_pointer_cast<RenderContextGL>(renderContext)->ClearRedundantResources();
#endif
}

/**
 * @tc.name: DamageFrameTest001
 * @tc.desc: Verify the DamageFrameTest001 of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, DamageFrameTest001, Level1)
{
#ifdef ACE_ENABLE_GL
    if (RSSystemProperties::IsUseVulkan()) {
        GTEST_LOG_(INFO) << "vulkan enable! skip opengl test case";
        return;
    }
    // start DamageFrameTest001 test
    auto renderContextGL = std::static_pointer_cast<RenderContextGL>(RenderContext::Create());
    renderContextGL->InitializeEglContext();
    renderContextGL->DamageFrame(0, 0, 0, 0);
    EXPECT_NE(renderContextGL->eglDisplay_, nullptr);
    EXPECT_NE(renderContextGL->eglSurface_, nullptr);
#endif
}

/**
 * @tc.name: MakeSelfCurrentTest001
 * @tc.desc: Verify the MakeSelfCurrentTest001 of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, MakeSelfCurrentTest001, Level1)
{
#ifdef ACE_ENABLE_GL
    if (RSSystemProperties::IsUseVulkan()) {
        GTEST_LOG_(INFO) << "vulkan enable! skip opengl test case";
        return;
    }
    // start MakeSelfCurrentTest001 test
    auto renderContext = RenderContext::Create();
    auto renderContextGL = std::static_pointer_cast<RenderContextGL>(renderContext);
    renderContextGL->InitializeEglContext();
    renderContextGL->MakeSelfCurrent();
    EXPECT_NE(renderContextGL->eglDisplay_, EGL_NO_CONTEXT);
    EXPECT_NE(renderContextGL->eglSurface_, EGL_NO_SURFACE);
#endif
}

/**
 * @tc.name: ColorSpaceTest001
 * @tc.desc: Verify the SetColorSpaceTest and GetColorSpaceTest of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, ColorSpaceTest001, Level1)
{
#ifdef ACE_ENABLE_GL
    if (RSSystemProperties::IsUseVulkan()) {
        GTEST_LOG_(INFO) << "vulkan enable! skip opengl test case";
        return;
    }
    // start ColorSpaceTest001 test
    auto renderContext = RenderContext::Create();
    std::static_pointer_cast<RenderContextGL>(renderContext)->SetColorSpace(GRAPHIC_COLOR_GAMUT_DISPLAY_P3);
    ASSERT_EQ(std::static_pointer_cast<RenderContextGL>(renderContext)->GetColorSpace(),
                                       GRAPHIC_COLOR_GAMUT_DISPLAY_P3);
#endif
}

/**
 * @tc.name: PixelFormatTest001
 * @tc.desc: Verify the SetPixelFormatTest and GetPixelFormat of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, PixelFormatTest001, Level1)
{
#ifdef ACE_ENABLE_GL
    if (RSSystemProperties::IsUseVulkan()) {
        GTEST_LOG_(INFO) << "vulkan enable! skip opengl test case";
        return;
    }
    // start PixelFormatTest001 test
    auto renderContext = RenderContext::Create();
    std::static_pointer_cast<RenderContextGL>(renderContext)->SetPixelFormat(GRAPHIC_PIXEL_FMT_RGBA_1010102);
    ASSERT_EQ(std::static_pointer_cast<RenderContextGL>(renderContext)->GetPixelFormat(),
              GRAPHIC_PIXEL_FMT_RGBA_1010102);
#endif
}

/**
 * @tc.name: DiscodingTest001
 * @tc.desc: Verify the SetPixelFormatTest and GetPixelFormat of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, DiscodingTest001, Level1)
{
    RenderContext* renderContext = RenderContext::Create().get();
    EXPECT_NE(renderContext, nullptr);
    delete renderContext;
    renderContext = nullptr;
}

/**
 * @tc.name: CreatePbufferSurfaceTest001
 * @tc.desc: Verify the SetPixelFormatTest and GetPixelFormat of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, CreatePbufferSurfaceTest001, Level1)
{
    RenderContext* renderContext = RenderContextFactory::GetInstance().CreateEngine().get();
    EXPECT_NE(renderContext, nullptr);
    static_cast<RenderContextGL*>(renderContext)->CreatePbufferSurface();
}

/**
 * @tc.name: ClearRedundantTest
 * @tc.desc: Verify the SetPixelFormatTest and GetPixelFormat of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, ClearRedundantTest, Level1)
{
    RenderContext* renderContext = RenderContextFactory::GetInstance().CreateEngine().get();
    EXPECT_NE(renderContext, nullptr);
    renderContext->SetDrGPUContext(nullptr);
    static_cast<RenderContextGL*>(renderContext)->ClearRedundantResources();
    renderContext->SetDrGPUContext(std::make_shared<Drawing::GPUContext>());
    static_cast<RenderContextGL*>(renderContext)->ClearRedundantResources();
}

/**
 * @tc.name: DamageFrameTest003
 * @tc.desc: Verify the SetPixelFormatTest and GetPixelFormat of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, DamageFrameTest003, Level1)
{
    RenderContext* renderContext = RenderContextFactory::GetInstance().CreateEngine().get();
    EXPECT_NE(renderContext, nullptr);
    auto renderContextGL = static_cast<RenderContextGL*>(renderContext);
    renderContextGL->eglDisplay_ = nullptr;
    renderContextGL->DamageFrame({});
}

/**
 * @tc.name: DamageFrameTest004
 * @tc.desc: Verify the SetPixelFormatTest and GetPixelFormat of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, DamageFrameTest004, Level1)
{
    RenderContext* renderContext = RenderContextFactory::GetInstance().CreateEngine().get();
    EXPECT_NE(renderContext, nullptr);
    auto renderContextGL = static_cast<RenderContextGL*>(renderContext);
    renderContextGL->eglDisplay_ = nullptr;
    renderContextGL->DamageFrame(1, 1, 1, 1);
}

/**
 * @tc.name: RenderFrameTest
 * @tc.desc: Verify the SetPixelFormatTest and GetPixelFormat of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, RenderFrameTest, Level1)
{
    RenderContext* renderContext = RenderContextFactory::GetInstance().CreateEngine().get();
    EXPECT_NE(renderContext, nullptr);
    auto renderContextGL = static_cast<RenderContextGL*>(renderContext);
    renderContextGL->surface_ = nullptr;
    renderContextGL->RenderFrame();
    renderContextGL->surface_ = std::make_shared<Drawing::Surface>();
    EXPECT_NE(renderContextGL->surface_, nullptr);
    renderContextGL->RenderFrame();
}

/**
 * @tc.name: QueryEglBufferAgeTest
 * @tc.desc: Verify the SetPixelFormatTest and GetPixelFormat of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, QueryEglBufferAgeTest, Level1)
{
    auto renderContextGL = std::static_pointer_cast<RenderContextGL>(RenderContext::Create());
    renderContextGL->eglDisplay_ = nullptr;
    EXPECT_EQ(EGL_UNKNOWN, renderContextGL->QueryEglBufferAge());
}

/**
 * @tc.name: SetUpGpuContextTest
 * @tc.desc: Verify the SetPixelFormatTest and GetPixelFormat of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, SetUpGpuContextTest, Level1)
{
    RenderContext* renderContext = RenderContextFactory::GetInstance().CreateEngine().get();
    renderContext->SetDrGPUContext(std::make_shared<Drawing::GPUContext>());
    EXPECT_TRUE(renderContext->SetUpGpuContext());
}

/**
 * @tc.name: CreateEGLSurfaceTest
 * @tc.desc: Verify the SetPixelFormatTest and GetPixelFormat of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, CreateEGLSurfaceTest, Level1)
{
    RenderContext* renderContext = RenderContextFactory::GetInstance().CreateEngine().get();
    renderContext->SetDrGPUContext(std::make_shared<Drawing::GPUContext>());
    EXPECT_TRUE(renderContext->SetUpGpuContext());
}

/**
 * @tc.name: AbandonContextTest001
 * @tc.desc: Verify the SetPixelFormatTest and GetPixelFormat of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, AbandonContextTest001, Level1)
{
#ifdef RS_ENABLE_VK
    if (RSSystemProperties::IsUseVulkan()) {
        RenderContext* renderContext = RenderContextFactory::GetInstance().CreateEngine().get();
        auto renderContextVK = static_cast<RenderContextVulkan*>(renderContext);
        renderContextVK->SetDrGPUContext(nullptr);
        renderContextVK->AbandonContext();
        renderContextVK->SetDrGPUContext(std::make_shared<Drawing::GPUContext>());
        renderContextVK->AbandonContext();
    } else {
        GTEST_LOG_(INFO) << "vulkan enable! skip opengl test case";
    }
#endif
}


/**
 * @tc.name: QueryEglBufferAgeTest003
 * @tc.desc: Verify the SetPixelFormatTest and GetPixelFormat of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, QueryEglBufferAgeTest003, Level1)
{
    RenderContext* renderContext = RenderContextFactory::GetInstance().CreateEngine().get();
    renderContext->InitializeEglContext();
    auto renderContextGL = static_cast<RenderContextGL*>(renderContext);
    EXPECT_NE(nullptr, renderContextGL->eglDisplay_);
    renderContextGL->QueryEglBufferAge();
}

/**
 * @tc.name: DamageFrameTest002
 * @tc.desc: Verify the SetPixelFormatTest and GetPixelFormat of RenderContextTest
 * @tc.type: FUNC
 */
HWTEST_F(RenderContextTest, DamageFrameTest002, Level1)
{
    RenderContext* renderContext = RenderContextFactory::GetInstance().CreateEngine().get();
    auto renderContextGL = static_cast<RenderContextGL*>(renderContext);
    renderContextGL->InitializeEglContext();
    EXPECT_NE(nullptr, renderContextGL->eglDisplay_);
    renderContextGL->DamageFrame({});
    RectI rect{0, 0, 1, 1};
    auto rects = {rect};
    renderContextGL->DamageFrame(rects);
}

/**
 * @tc.name: ClearDrGPUContext001
 * @tc.desc: test ClearDrGPUContext
 * @tc.type: FUNC
 * @tc.require: issuesIC7U3T
 */
HWTEST_F(RenderContextTest, ClearDrGPUContext001, Level2)
{
    RenderContext* renderContext = RenderContextFactory::GetInstance().CreateEngine().get();
    ASSERT_NE(renderContext, nullptr);
    renderContext->ClearDrGPUContext();

    ASSERT_EQ(renderContext->drGPUContext_, nullptr);
}
} // namespace OHOS::Rosen