/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, Hardware
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "gtest/gtest.h"
#include "drawable/rs_display_render_node_drawable.h"
#include "drawable/rs_surface_render_node_drawable.h"
#include "drawable/rs_canvas_render_node_drawable.h"
#include "pthread.h"
#include <iostream>
#include "pipeline/render_thread/rs_base_render_util.h"
#include "rs_trace.h"
#include "system/rs_system_parameters.h"
#include <parameter.h>
#include <parameters.h>
#include "param/sys_param.h"
//#include "rs_event_handler.h"
#include <mutex>
#include <condition_variable>
#include "ffrt_inner.h"

#include "pipeline/main_thread/rs_uni_render_visitor.h"

#include "iconsumer_surface.h"
#include "pipeline/main_thread/rs_render_service_listener.h"
#include "surface.h"
#include "foundation/graphic/graphic_2d/rosen/modules/render_service_base/include/command/rs_canvas_node_command.h"
#include "foundation/graphic/graphic_2d/rosen/modules/render_service_base/include/command/rs_surface_node_command.h"
#include "foundation/graphic/graphic_2d/rosen/modules/render_service_base/include/command/rs_display_node_command.h"
#include "foundation/graphic/graphic_2d_ext/subtree/rs_parallel_macro.h"
#include "foundation/graphic/graphic_2d_ext/subtree/rs_parallel_manager.h"
#include "screen_manager/rs_screen_manager.h"
#include "screen_manager/rs_screen.h"

#ifndef SUBTREE_PARALLEL_ENABLE
#define SUBTREE_PARALLEL_ENABLE
#endif

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Rosen::DrawableV2;

namespace OHOS::Rosen {
static constexpr int64_t NANO = 1000000000LL;

/**********************************Helper*************************************************/
static inline int64_t GetNanoSeconds()
{
    struct timespec ts {};
    clock_gettime(CLOCK_REALTIME, &ts);
    return ts.tv_sec * NANO + ts.tv_nsec;
}

static inline std::shared_ptr<Drawing::GPUContext> CreateDrawingContext()
{
    auto drawingContext = RsVulkanContext::GetSingleton().CreateDrawingContext();
    std::shared_ptr<Drawing::GPUContext> gpuContext(drawingContext);
    return gpuContext;
}

static inline std::shared_ptr<Drawing::Image> LoadImageFromFile(const std::string& filePath)
{
    std::shared_ptr<Drawing::Data> drData = Drawing::Data::MakeFromFileName(filePath.c_str());
    if (drData == nullptr) {
        return nullptr;
    }
    auto img = std::make_shared<Drawing::Image>();
    if (!img->MakeFromEncoded(drData)) {
        return nullptr;
    }
    return img;
}

static inline bool WritImageToPng(std::shared_ptr<Drawing::Image> image, std::string debugInfo)
{
    static const std::string DUMP_CACHESURFACE_DIR = "/data/local/tmp";
    // create dir if not exists
    if (access(DUMP_CACHESURFACE_DIR.c_str(), F_OK) == -1) {
        if (mkdir(DUMP_CACHESURFACE_DIR.c_str(), (S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH)) != 0) {
            RS_LOGE("WritImageToPng create %s directory failed, errno: %d",
                DUMP_CACHESURFACE_DIR.c_str(), errno);
            return false;
        }
    }
    std::string filename = DUMP_CACHESURFACE_DIR + "/" + "Draw_Result_" + debugInfo + ".png";
    Drawing::BitmapFormat format = { Drawing::ColorType::COLORTYPE_RGBA_8888, Drawing::AlphaType::ALPHATYPE_PREMUL };
    Drawing::Bitmap bitmap;
    bitmap.Build(image->GetWidth(), image->GetHeight(), format);
    image->ReadPixels(bitmap, 0, 0);
    WriteToPngParam param;
    param.width = static_cast<uint32_t>(image->GetWidth());
    param.height = static_cast<uint32_t>(image->GetHeight());
    param.data = static_cast<uint8_t *>(bitmap.GetPixels());
    param.stride = static_cast<uint32_t>(bitmap.GetRowBytes());
    param.bitDepth = 8;
    return RSBaseRenderUtil::WriteToPng(filename, param);
}

/**************************CPU Load Test*************************************/
// Macro
#define TDD_OUTPUT std::cout << "\033[31m"
#define TDD_END "\033[0m" << "\n"
// #define TDD_DEBUG EmptyOutput::out
#define TDD_DEBUG std::cout

class InstructionHelper {
public:
    inline InstructionHelper(int64_t captureSeconds = 5, const std::string& name = ""): pipe_(StartInstruction(captureSeconds, name)) { }
    inline ~InstructionHelper() { CollectInstruction(pipe_); }

    static inline FILE* StartInstruction(int64_t captureSeconds, const std::string& name = "") {
        static const int ins = system::GetIntParameter<int32_t>("rs.subtree.pure.instructions", 1);
        std::stringstream ss;
        if (ins == 1) {
            /**纯抓指令数 */
            ss << "hiperf stat -e hw-instructions -p $(pidof RSCanvasRenderNodeDrawableTest)";
            ss << " -d " << captureSeconds;
        } else {
            /**纯火焰图 */
            ss << "hiperf record -f 100000 -e hw-instructions";
            ss << " -p $(pidof RSCanvasRenderNodeDrawableTest) ";
            ss << " -d " << captureSeconds;
            ss << " --call-stack dwarf ";
            ss << " --cpu-limit 100 --kernel-callchain";
            ss << " -o /data/local/tmp/" << name << "-perf.data";
        }
        auto ret = popen(ss.str().c_str(), "r");
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        return ret;
    }
    
    static inline void CollectInstruction(FILE* pipe) {
        static constexpr size_t MAX_SIZE = 1024;
        char output[MAX_SIZE] = {0, };
        fread(output, 1, MAX_SIZE, pipe);
        TDD_OUTPUT << "---------------------------------------------------------------------" << TDD_END;
        TDD_OUTPUT << "[CollectInstruction]" << TDD_END;
        TDD_OUTPUT << output << TDD_END;
        TDD_OUTPUT << "---------------------------------------------------------------------" << TDD_END;
        pclose(pipe);
    }

    FILE* pipe_;
};

/**********************************Artist*************************************************/
class Artist {
public:
    Artist(): context_(RsVulkanContext::GetSingleton().GetRsVulkanInterface().CreateDrawingContext()),
              surface_(nullptr),
              canvas_(nullptr)
    {
    }

    inline std::shared_ptr<Drawing::Surface> CreateDrawingSurface(uint32_t width, uint32_t height) {
        Drawing::ImageInfo info = Drawing::ImageInfo {
                                    width, height,
                                    Drawing::ColorType::COLORTYPE_RGBA_8888,
                                    Drawing::AlphaType::ALPHATYPE_PREMUL };
        surface_ = Drawing::Surface::MakeRenderTarget(context_.get(), false, info);
        canvas_ = surface_->GetCanvas();
        return surface_;
    }

    inline void ShareBackendTexture(std::shared_ptr<Drawing::Surface>& surface) {
        auto texInfo = surface->GetBackendTexture().GetTextureInfo();
        auto clrType = surface->GetImageInfo().GetColorType();
        surface_ = Drawing::Surface::MakeFromBackendTexture(context_.get(),
                                                            texInfo,
                                                            Drawing::TextureOrigin::BOTTOM_LEFT,
                                                            1,
                                                            clrType,
                                                            nullptr, nullptr, nullptr);
        canvas_ = surface_->GetCanvas();
    }

    inline void Flush() {
        context_->Flush();
    }

    inline void FlushAndSubmit() {
        context_->FlushAndSubmit(false);
    }

    inline void Submit() {
        context_->Submit();
    }

    inline void FlushAndGenerateSubmitInfo() {
        context_->FlushCommands();
        context_->GenerateSubmitInfo(index_);
    }

    inline std::shared_ptr<Drawing::Canvas> GetCanvas() {
        return canvas_;
    }

    inline void CollectResult(const std::string& name) {
        auto image = surface_->GetImageSnapshot();
        WritImageToPng(image, name);
    }

private:

    static int g_count;
    std::shared_ptr<Drawing::GPUContext> context_;
    std::shared_ptr<Drawing::Surface> surface_;
    std::shared_ptr<Drawing::Canvas> canvas_;
    int index_ = g_count++;
};

int Artist::g_count = 0;

class ArtistGroup {
public:
    using DrawFunc = std::function<void(Drawing::Canvas&)>;
    ArtistGroup() {
        // Parallel
        artists_.resize(SIZE + 1);
        auto surface = artists_[0].CreateDrawingSurface(WIDTH, HEIGHT);
        artists_[1].ShareBackendTexture(surface);
        artists_[2].ShareBackendTexture(surface);
        // Serial
        artists_[SIZE].CreateDrawingSurface(WIDTH, HEIGHT);
        // ffrt
        ffrtQueue_ = InitFFRT();
    }

    std::unique_ptr<ffrt::queue> InitFFRT() 
    {
        static constexpr int MAX_CONCURRENCY = 2;
        return std::make_unique<ffrt::queue>(ffrt::queue_concurrent, "RSParallelExecutor",
        ffrt::queue_attr().qos(ffrt_qos_user_interactive).max_concurrency(MAX_CONCURRENCY));
    }

    void GenerateDrawCommands() {
        static const int RECT_WIDTH = system::GetIntParameter<int32_t>("rs.subtree.rect.size", 100);
        drawCmdList_.emplace_back(
            [](Drawing::Canvas& canvas) {
                canvas.Clear(Drawing::Color::COLOR_RED);
                // canvas.Clear(Drawing::Color::COLOR_TRANSPARENT);
            }
        );
        {
            auto image = LoadImageFromFile("/data/local/tmp/test.png");
            if (image != nullptr) {
                drawCmdList_.emplace_back(
                    [image](Drawing::Canvas& canvas) {
                        auto opt = Drawing::SamplingOptions(Drawing::FilterMode::LINEAR, Drawing::MipmapMode::NONE);
                        canvas.DrawImage(*image, 0.0f, 0.0f, opt);
                    }
                );
            }
        }
        {
            auto image = LoadImageFromFile("/data/local/tmp/test.png");
            if (image != nullptr) {
                drawCmdList_.emplace_back(
                    [image](Drawing::Canvas& canvas) {
                        auto opt = Drawing::SamplingOptions(Drawing::FilterMode::LINEAR, Drawing::MipmapMode::NONE);
                        canvas.DrawImage(*image, 0.0f, 700.0f, opt);
                    }
                );
            }
        }
        drawCmdList_.emplace_back(
            [](Drawing::Canvas& canvas) {
                canvas.DrawRect({1000, 1000, 100, 100});
            }
        );
        {
            auto image = LoadImageFromFile("/data/local/tmp/test.png");
            if (image != nullptr) {
                drawCmdList_.emplace_back(
                    [image](Drawing::Canvas& canvas) {
                        auto opt = Drawing::SamplingOptions(Drawing::FilterMode::LINEAR, Drawing::MipmapMode::NONE);
                        canvas.DrawImage(*image, 0.0f, 1400.0f, opt);
                    }
                );
            }
        }
        drawCmdList_.emplace_back(
            [](Drawing::Canvas& canvas) {
                canvas.DrawPoint({ 2030, 2030 });
            }
        );
        drawCmdList_.emplace_back(
            [](Drawing::Canvas& canvas) {
                canvas.DrawLine({ 300, 300 }, {1000, 1000});
            }
        );
        drawCmdList_.emplace_back(
            [](Drawing::Canvas& canvas) {
                canvas.DrawPoint({ 1000, 1000 });
            }
        );
        for (int i = 0; i < 50; ++i) {
            for (int j = 0; j < 10; ++j) {
                drawCmdList_.emplace_back(
                    [i, j](Drawing::Canvas& canvas) {
                        canvas.DrawPoint({ 1000 + i*3, 1000 + j*3});
                    }
                );
            }
        }
        drawCmdList_.emplace_back(
            [](Drawing::Canvas& canvas) {
                canvas.DrawRect({0, 0, 1300, RECT_WIDTH});
            }
        );
        {
            auto image = LoadImageFromFile("/data/local/tmp/test.png");
            if (image != nullptr) {
                drawCmdList_.emplace_back(
                    [image](Drawing::Canvas& canvas) {
                        auto opt = Drawing::SamplingOptions(Drawing::FilterMode::LINEAR, Drawing::MipmapMode::NONE);
                        canvas.DrawImage(*image, 0.0f, 1500.0f, opt);
                    }
                );
            }
        }
        {
            auto image = LoadImageFromFile("/data/local/tmp/test.png");
            if (image != nullptr) {
                drawCmdList_.emplace_back(
                    [image](Drawing::Canvas& canvas) {
                        auto opt = Drawing::SamplingOptions(Drawing::FilterMode::LINEAR, Drawing::MipmapMode::NONE);
                        canvas.DrawImage(*image, 0.0f, 1600.0f, opt);
                    }
                );
            }
        }
    }

    void CollectResult() {
        artists_[SIZE].CollectResult("SerialDraw");
        artists_[0].CollectResult("ParallelDraw");
    }

    void SerialDraw() {
        std::cout << "Process" << std::endl;
        for (auto& drawCmd : drawCmdList_) {
            drawCmd(*artists_[SIZE].GetCanvas());
        }
        // std::cout <<
        // "SerialDraw Finished: " << drawCmdList_.size() << std::endl;
        artists_[SIZE].FlushAndSubmit();
    }

    void ParallelDrawEmpty() {
        int part = drawCmdList_.size() / SIZE;
        auto threadFunc1 =
            [this, start = 0, end =  drawCmdList_.size()]() {
                for (int j = start; j < end; ++j) {
                    drawCmdList_[j](*artists_[0].GetCanvas());
                }
                artists_[0].FlushAndGenerateSubmitInfo();
            };
        auto threadFunc2 =
            [this]() {
                artists_[1].FlushAndGenerateSubmitInfo();
            };
        auto threadFunc3 =
            [this]() {
                artists_[2].FlushAndGenerateSubmitInfo();
            };
        auto handle2 = ffrtQueue_->submit_h(std::move(threadFunc2));
        auto handle3 = ffrtQueue_->submit_h(std::move(threadFunc3));
        threadFunc1();
        ffrtQueue_->wait(handle2);
        ffrtQueue_->wait(handle3);
        // std::cout << "Submit" << std::endl;
        artists_[0].Submit();
    }

    void BatchSubmitEmpty() {
        auto threadFunc1 =
            [this, start = 0, end =  drawCmdList_.size()]() {
                for (int j = start; j < end; ++j) {
                    drawCmdList_[j](*artists_[0].GetCanvas());
                }
                artists_[0].FlushAndGenerateSubmitInfo();
            };
        auto threadFunc2 =
            [this]() {
                artists_[1].FlushAndGenerateSubmitInfo();
            };
        auto threadFunc3 =
            [this]() {
                artists_[2].FlushAndGenerateSubmitInfo();
            };
        threadFunc1();
        threadFunc2();
        threadFunc3();
        artists_[0].Submit();
    }

    void BatchSubmitAvg() {
        int part = drawCmdList_.size() / SIZE;
        auto threadFunc1 =
            [this, start = 0, end = part]() {
                for (int j = start; j < end; ++j) {
                    drawCmdList_[j](*artists_[0].GetCanvas());
                }
                artists_[0].FlushAndGenerateSubmitInfo();
            };
        auto threadFunc2 =
            [this, start = part, end = 2*part]() {
                for (int j = start; j < end; ++j) {
                    drawCmdList_[j](*artists_[1].GetCanvas());
                }
                artists_[1].FlushAndGenerateSubmitInfo();
            };
        auto threadFunc3 =
            [this, start = 2*part, end = drawCmdList_.size()]() {
                for (int j = start; j < end; ++j) {
                    drawCmdList_[j](*artists_[2].GetCanvas());
                }
                artists_[2].FlushAndGenerateSubmitInfo();
            };
        threadFunc1();
        threadFunc2();
        threadFunc3();
        artists_[0].Submit();
    }

    void ParallelDrawAvg() {
        int part = drawCmdList_.size() / SIZE;
        auto threadFunc1 =
            [this, start = 0, end = part]() {
                for (int j = start; j < end; ++j) {
                    drawCmdList_[j](*artists_[0].GetCanvas());
                }
                artists_[0].FlushAndGenerateSubmitInfo();
                // std::cout << "Parallel-0 Finished [" << start << ", " << end << ")" << std::endl;
            };
        auto threadFunc2 =
            [this, start = part, end = 2*part]() {
                for (int j = start; j < end; ++j) {
                    drawCmdList_[j](*artists_[1].GetCanvas());
                }
                artists_[1].FlushAndGenerateSubmitInfo();
                // std::cout << "Parallel-1 Finished [" << start << ", " << end << ")" << std::endl;
            };
        auto threadFunc3 =
            [this, start = 2*part, end = drawCmdList_.size()]() {
                for (int j = start; j < end; ++j) {
                    drawCmdList_[j](*artists_[2].GetCanvas());
                }
                artists_[2].FlushAndGenerateSubmitInfo();
                // std::cout << "Parallel-2 Finished [" << start << ", " << end << ")" << std::endl;
            };
        auto handle2 = ffrtQueue_->submit_h(std::move(threadFunc2));
        auto handle3 = ffrtQueue_->submit_h(std::move(threadFunc3));
        threadFunc1();
        ffrtQueue_->wait(handle2);
        ffrtQueue_->wait(handle3);
        artists_[0].Submit();
    }

    void SerialDraw0() {
        auto threadFunc3 =
            [this, start = 0, end =  drawCmdList_.size()]() {
                pthread_setname_np(pthread_self(), "Parallel-0");
                for (int j = start; j < end; ++j) {
                    drawCmdList_[j](*artists_[0].GetCanvas());
                }
                artists_[0].FlushAndSubmit();
                // std::cout << "Parallel-0 Finished [" << start << ", " << end << ")" << std::endl;
            };
        threadFunc3();
    }

private:
    std::unique_ptr<ffrt::queue> ffrtQueue_;
    std::vector<Artist> artists_;
    std::vector<DrawFunc> drawCmdList_;
    std::vector<std::shared_ptr<Drawing::Image>> images_;

    static const uint32_t SIZE = 3;
    static const uint32_t WIDTH = 1316;
    static const uint32_t HEIGHT = 2832;
};

void CPULoadTest()
{
    std::cout << "--------------------Init--------------------------------" << std::endl;
    RS_TRACE_NAME_FMT("Init");
    ArtistGroup group;
    group.GenerateDrawCommands();
    std::cout << "--------------------Testing-------------------------------" << std::endl;
    using TestFun = std::function<void()>;
    static constexpr int EST_ROUND = 5;
    static auto executeTest = [](const std::string& name, uint32_t delay, uint32_t rounds, TestFun&& test) {
        int64_t estimate = 0LL;
        {
            RS_TRACE_NAME_FMT("WarmUp: %s", name.c_str());
            std::cout <<"WarmUp: " << name.c_str() << std::endl;
            test();
        }
        {
            RS_TRACE_NAME_FMT("Estimate: %s", name.c_str());
            std::cout <<"Estimate: " << name.c_str() << std::endl;
            auto start = GetNanoSeconds();
            for (int i = 0; i < EST_ROUND; ++i) {
                test();
            }
            auto end = GetNanoSeconds();
            estimate = static_cast<int64_t>(std::round(1.0 * (end - start) * rounds / EST_ROUND / NANO) + 1.4);
        }
        {
            std::cout << "--------------------" << name << "-------------------------------" << std::endl;
            InstructionHelper helper(estimate, name);
            RS_TRACE_NAME_FMT("Test: %s", name.c_str());
            std::cout <<"before rounds: " << name.c_str() << std::endl;
            for (int i = 0; i < rounds; ++i) {
                test();
                sleep(delay);
            }
            std::cout <<"end rounds: " << name.c_str() << std::endl;
        }
    };
    executeTest("SerialDraw", 1, 1, [&group](){ group.SerialDraw(); });
    executeTest("BatchSubmit-3-Empty", 1, 1, [&group](){ group.BatchSubmitEmpty(); });
    executeTest("BatchSubmit-3-Avg", 1, 1, [&group](){ group.BatchSubmitAvg(); });
    executeTest("Parallel-3-Empty", 1, 1, [&group](){ group.ParallelDrawEmpty(); });
    executeTest("Parallel-3-Avg", 1, 1, [&group](){ group.ParallelDrawAvg(); });
    std::cout << "--------------------Collect-----------------------------------" << std::endl;
    {
        RS_TRACE_NAME_FMT("CollectResult");
        group.CollectResult();
    }
    std::cout << "--------------------End--------------------------------------" << std::endl;
    std::quick_exit(0);
    EXPECT_EQ(0, 0);
}

/**********************************NodeTest*************************************************/
std::shared_ptr<RSSurfaceRenderNode> CreteRSSurfaceRenderNode(int id)
{
    RSSurfaceRenderNodeConfig config;
    config.id = id;
    config.name = "NodeTest-" +std::to_string(id);
    auto rsSurfaceRenderNode = std::make_shared<RSSurfaceRenderNode>(config);
    auto csurf = IConsumerSurface::Create(config.name);
    rsSurfaceRenderNode->GetRSSurfaceHandler()->SetConsumer(csurf);
    rsSurfaceRenderNode->InitRenderParams();
    std::weak_ptr<RSSurfaceRenderNode> surfaceRenderNode(rsSurfaceRenderNode);
    sptr<IBufferConsumerListener> listener = new RSRenderServiceListener(surfaceRenderNode);
    csurf->RegisterConsumerListener(listener);
    return rsSurfaceRenderNode;
}

static NodeId sum = 0uLL;

void DFS(const std::shared_ptr<RSRenderNode>& nodePtr)
{
    auto& node = *nodePtr;
    auto children = node.GetSortedChildren();
    for (auto& child : *children) {
        sum += child->GetId();
        DFS(child);
    }
}

void DFS_Subutree(const std::shared_ptr<RSRenderNode>& nodePtr)
{
    auto& node = *nodePtr;
    auto children = node.GetSortedChildren();
    auto& nodeP = const_cast<RSRenderNode&>(node);
    nodeP.ClearSubtreeParallelNodes();
    nodeP.ResetRepaintBoundaryInfo();
    for (auto& child : *children) {
        sum += child->GetId();
        DFS_Subutree(child);
        node.MergeSubtreeParallelNodes(*child);
    }
}

void GenerateTestTree()
{
    // Const
    static constexpr NodeId DISPLAY_NODE_ID = 1uLL;
    static constexpr NodeId SURFACE_NODE_ID = DISPLAY_NODE_ID + 1;
    static constexpr NodeId CURRENT_NODE_ID = SURFACE_NODE_ID + 10;
    static constexpr NodeId NODE_NUMBER = 500;
    static constexpr int LEVEL_NODES = CURRENT_NODE_ID + 1;
    //
    std::shared_ptr<RSContext> context = std::make_shared<RSContext>();

    context->Initialize();
    RSDisplayNodeConfig config;
    // Display Node
    DisplayNodeCommandHelper::Create(*(context.get()), DISPLAY_NODE_ID, config);
    auto displayNode = context->GetMutableNodeMap().GetRenderNode(DISPLAY_NODE_ID);
    displayNode->InitRenderParams();
    SurfaceNodeCommandHelper::Create(*(context.get()), SURFACE_NODE_ID, false);
    auto surfaceNode = context->GetMutableNodeMap().GetRenderNode(SURFACE_NODE_ID);
    displayNode->AddChild(surfaceNode);
    surfaceNode->InitRenderParams();
    surfaceNode->ReinterpretCastTo<RSSurfaceRenderNode>()->SetSurfaceNodeType(RSSurfaceNodeType::APP_WINDOW_NODE);
    for (NodeId currentId = SURFACE_NODE_ID, nodeId = CURRENT_NODE_ID; nodeId < NODE_NUMBER; ++currentId) {
        // Surface Node
        RSCanvasNodeCommandHelper::Create(*(context.get()), currentId, false);
        auto currentSurfaceNode = context->GetMutableNodeMap().GetRenderNode(currentId);
        currentSurfaceNode->InitRenderParams();
        currentSurfaceNode->ReinterpretCastTo<RSSurfaceRenderNode>()->SetSurfaceNodeType(RSSurfaceNodeType::APP_WINDOW_NODE);
        surfaceNode->AddChild(currentSurfaceNode);
        //canvas node
        for (int i = 0; i < LEVEL_NODES && nodeId < NODE_NUMBER; ++i) {
            RSCanvasNodeCommandHelper::Create(*(context.get()), static_cast<NodeId>(nodeId), false);
            auto node = context->GetMutableNodeMap().GetRenderNode(nodeId);
            if(i%10 != 0) {
                node->MarkRepaintBoundary(true);
            }
            node->InitRenderParams();
            currentSurfaceNode->AddChild(node);
            ++nodeId;
        }
        currentSurfaceNode->GenerateFullChildrenList();
    }
    displayNode->GenerateFullChildrenList();

    // Traversal
    RSUniRenderVisitor visitor;
    {
        {
            sum = 0uLL;
            InstructionHelper helper(1, "Traversal Raw");
            for (int i = 0;  i < 100; ++i) {
                DFS(displayNode);
            }
            std::cout << sum << std::endl;
        }
        
        {
            sum = 0uLL;
            auto& display = reinterpret_cast<RSDisplayRenderNode&>(const_cast<RSRenderNode&>(*displayNode));
            InstructionHelper helper(1, "Traversal Subtree");
            for (int i = 0;  i < 100; ++i) {
                DFS_Subutree(displayNode);
            }
            std::cout << sum << std::endl;
            EXPECT_NE(displayNode->GetSubtreeParallelNodes().size(), 0);
            std::cout<< displayNode->GetSubtreeParallelNodes().size() << std::endl;
            RSParallelManager::Singleton().HitPolicy(display);
        }
        {
            auto start = GetNanoSeconds();
            auto display = displayNode->ReinterpretCastTo<RSDisplayRenderNode>();
            display->SetSubTreeDirty(true);
            visitor.QuickPrepareDisplayRenderNode(*display);
            //EXPECT_NE(displayNode->GetSubtreeParallelNodes().size(), 0);
            std::cout<< displayNode->GetSubtreeParallelNodes().size() << std::endl;
            auto end = GetNanoSeconds();
            std::cout << 1.0 * (end - start) / NANO * 1000 << "ms" << std::endl;
        }

    }
}

/**********************************Testing*************************************************/
class RSCanvasRenderNodeDrawableTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
    void GenerateRBTestTree();
    void DistroyRBTestTree();
    static constexpr NodeId SURFACENODENUM = 5;
    static constexpr NodeId DISPLAY_NODE_ID = 1uLL;
    static constexpr NodeId SURFACE_NODE_ID = DISPLAY_NODE_ID + 1;
    static constexpr NodeId CANVAS_NODE_ID =  SURFACE_NODE_ID + SURFACENODENUM;
    static constexpr NodeId CURRENT_NODE_ID = CANVAS_NODE_ID + SURFACENODENUM;
    static constexpr NodeId NODE_NUMBER = 30;
    static constexpr int LEVEL_NODES = CURRENT_NODE_ID + 1;
    std::shared_ptr<RSBaseRenderNode> displayNode = nullptr;
    std::shared_ptr<RSContext> context = nullptr;
};

void RSCanvasRenderNodeDrawableTest::SetUpTestCase() {}
void RSCanvasRenderNodeDrawableTest::TearDownTestCase() {}
void RSCanvasRenderNodeDrawableTest::SetUp() {}
void RSCanvasRenderNodeDrawableTest::TearDown() {
    displayNode = nullptr;
    context = nullptr;
}

void RSCanvasRenderNodeDrawableTest::DistroyRBTestTree() {

    for (auto& surface : *(displayNode->GetChildren())) {
        if (!surface) {
            continue;
        }
        for (auto& canvas : *(surface->GetChildren())) {
            if(!canvas){
                continue;
            }
            canvas->ClearChildren();
        }
        surface->ClearChildren();
    }
    displayNode->ClearChildren();
    
    //先释放最底层的canvas
    for (NodeId canvasNodeId = CURRENT_NODE_ID; canvasNodeId < NODE_NUMBER;  ++canvasNodeId) {
        context->GetMutableNodeMap().UnregisterRenderNode(canvasNodeId);
    }

    //释放surface下面的canvas
    for (NodeId nodeId = CANVAS_NODE_ID; nodeId < CURRENT_NODE_ID; ++nodeId) {
        context->GetMutableNodeMap().UnregisterRenderNode(nodeId);
    }

    //释放surface
    for (NodeId currentId = SURFACE_NODE_ID; currentId < CANVAS_NODE_ID; ++currentId) {
        context->GetMutableNodeMap().UnregisterRenderNode(currentId);
    }
}

//surface下面直接挂canvas不行？
void RSCanvasRenderNodeDrawableTest::GenerateRBTestTree()
{
    context = std::make_shared<RSContext>();
    context->Initialize();
    RSDisplayNodeConfig config;
    // Display Node
    DisplayNodeCommandHelper::Create(*(context.get()), DISPLAY_NODE_ID, config);
    displayNode = context->GetMutableNodeMap().GetRenderNode(DISPLAY_NODE_ID);
    ASSERT_NE(displayNode, nullptr);
    displayNode->InitRenderParams();
    displayNode->GetMutableRenderProperties().SetBounds({1000, 1000, 1000, 0});

    for (NodeId currentId = SURFACE_NODE_ID, nodeId = CANVAS_NODE_ID; currentId < CANVAS_NODE_ID; ++currentId) {
        // Surface Node
        SurfaceNodeCommandHelper::Create(*(context.get()), currentId, false);
        auto currentSurfaceNode = context->GetMutableNodeMap().GetRenderNode(currentId);
        ASSERT_NE(currentSurfaceNode, nullptr);
        currentSurfaceNode->InitRenderParams();
        currentSurfaceNode->GetMutableRenderProperties().SetBounds({300, 300, 300, 0});
        //reinterpret_cast<RSSurfaceRenderNode>(currentSurfaceNode)->SetSurfaceNodeType(RSSurfaceNodeType::APP_WINDOW_NODE);
        //currentSurfaceNode->ReinterpretCastTo<RSSurfaceRenderNode*>()->SetSurfaceNodeType(RSSurfaceNodeType::APP_WINDOW_NODE);
        displayNode->AddChild(currentSurfaceNode);

        //suface下面的canvas节点
        RSCanvasNodeCommandHelper::Create(*(context.get()), static_cast<NodeId>(nodeId), false);
        auto currentCanvasNode = context->GetMutableNodeMap().GetRenderNode(nodeId);
        ASSERT_NE(currentCanvasNode, nullptr);
        currentCanvasNode->MarkRepaintBoundary(true);
        currentCanvasNode->GetMutableRenderProperties().SetBounds({300, 300, 300, 0});
        currentSurfaceNode->AddChild(currentCanvasNode);
        ++nodeId;
        
        //canvas node
        for (NodeId canvasNodeId = CURRENT_NODE_ID; canvasNodeId < NODE_NUMBER;  ++canvasNodeId) {
            RSCanvasNodeCommandHelper::Create(*(context.get()), static_cast<NodeId>(canvasNodeId), false);
            auto node = context->GetMutableNodeMap().GetRenderNode(canvasNodeId);
            ASSERT_NE(node, nullptr);
            node->MarkRepaintBoundary(true);
            node->InitRenderParams();
            node->GetMutableRenderProperties().SetBounds({CURRENT_NODE_ID, CURRENT_NODE_ID, CURRENT_NODE_ID, 0});
            currentCanvasNode->AddChild(node);
        }
        currentCanvasNode->GenerateFullChildrenList();
        std::cout << "CanvasNode size = " << currentCanvasNode->GetChildrenCount() << std::endl;
        ASSERT_EQ( NODE_NUMBER - CURRENT_NODE_ID, currentCanvasNode->GetChildrenCount());
        currentSurfaceNode->GenerateFullChildrenList();
    }
    displayNode->GenerateFullChildrenList();
    std::cout << "currentSurfaceNode size = " << displayNode->GetChildrenCount() << std::endl;
    ASSERT_EQ( CANVAS_NODE_ID - SURFACE_NODE_ID,displayNode->GetChildrenCount());
}

/**
 * @tc.name: CreateCanvasRenderNodeDrawableTest
 * @tc.desc: Test If CanvasRenderNodeDrawable Can Be Created
 * @tc.type: FUNC
 * @tc.require: #I9NVOG
 */
HWTEST_F(RSCanvasRenderNodeDrawableTest, CreateCanvasRenderNodeDrawable, TestSize.Level1)
{
    NodeId nodeId = 1;
    auto canvasNode = std::make_shared<RSCanvasRenderNode>(nodeId);
    auto drawable = RSCanvasRenderNodeDrawable::OnGenerate(canvasNode);
    ASSERT_NE(drawable, nullptr);
}

HWTEST_F(RSCanvasRenderNodeDrawableTest, RSParallelTest_Prepare, TestSize.Level1)
{
    GenerateRBTestTree();
    RSUniRenderThread& instance = RSUniRenderThread::Instance();
    instance.InitGrContext();
    ASSERT_NE(instance.uniRenderEngine_, nullptr);
    auto visitor = std::make_shared<RSUniRenderVisitor>();
    visitor->SetProcessorRenderEngine(RSUniRenderThread::Instance().GetRenderEngine());
    {
        {
            visitor->screenManager_ = CreateOrGetScreenManager();
            ASSERT_NE(visitor->screenManager_, nullptr);

            ScreenId screenId = 0;
            auto rsScreen = std::make_shared<impl::RSScreen>(screenId, false, HdiOutput::CreateHdiOutput(screenId), nullptr);
            rsScreen->screenType_ = EXTERNAL_TYPE_SCREEN;
            visitor->screenManager_->MockHdiScreenConnected(rsScreen);
            auto display = displayNode->ReinterpretCastTo<RSDisplayRenderNode>();
            display->screenId_ = screenId;
            visitor->curDisplayNode_ = display;
            visitor->CheckMergeDisplayDirtyByRoundCornerDisplay();

            // auto &rcdInstance = RSSingleton<RoundCornerDisplayManager>::GetInstance();
            // NodeId id = display->GetId();
            // rcdInstance.AddRoundCornerDisplay(id);
            // EXPECT_TRUE(rcdInstance.CheckExist(id));
            // rcdInstance.rcdMap_[id]->rcdDirtyType_ = RoundCornerDirtyType::RCD_DIRTY_ALL;
            // rcdInstance.rcdMap_[id]->hardInfo_.resourceChanged = true;
            auto start = GetNanoSeconds();
            display->SetSubTreeDirty(true);
            visitor->QuickPrepareDisplayRenderNode(*display);
            //EXPECT_NE(displayNode->GetSubtreeParallelNodes().size(), 0);
            std::cout<< "displayNode->GetSubtreeParallelNodes().size() = "<<display->GetSubtreeParallelNodes().size() << std::endl;
            auto end = GetNanoSeconds();
            std::cout << 1.0 * (end - start) / NANO * 1000 << "ms" << std::endl;
        }
    }
    DistroyRBTestTree();
}

// HWTEST_F(RSCanvasRenderNodeDrawableTest, CpuLoadTest_BatchSubmit, TestSize.Level1)
// {
//     CPULoadTest();
// }

}

