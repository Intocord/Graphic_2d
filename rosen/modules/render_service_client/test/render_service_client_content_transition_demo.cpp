/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include <iostream>

#include "rs_trace.h"
#include "draw/canvas.h"
#include "transaction/rs_transaction.h"
#include "ui/rs_canvas_node.h"
#include "ui/rs_root_node.h"
#include "ui/rs_surface_node.h"
#include "ui/rs_ui_context.h"
#include "ui/rs_ui_director.h"
#include "modifier_ng/custom/rs_content_style_modifier.h"


using namespace OHOS;
using namespace OHOS::Rosen;
constexpr uint64_t screenId = 0;
namespace {
enum class ContentIndex : uint8_t {
    TYPE_EMPTY = 0,
    TYPE_ONE,
    TYPE_TWO,
    TYPE_THREE,
};
class ContentTransitionModifier : public ModifierNG::RSCustomModifier {
public:
    ContentTransitionModifier() = default;
    ~ContentTransitionModifier() = default;

    void Draw(ModifierNG::RSDrawingContext& context) const override
    {
        std::cout << "Draw contentIndex: " << contentIndex_ << std::endl;
        Drawing::Brush brush;
        switch (static_cast<ContentIndex>(contentIndex_->Get())) {
        case ContentIndex::TYPE_EMPTY:
            return;
        case ContentIndex::TYPE_ONE:
            Drawing::Rect rect1(0, 0, 100, 100);
            brush.SetColor(Color(0, 0, 255).AsArgbInt());
            context.canvas->AttachBrush(brush);
            context.canvas->DrawRect(rect1);
            context.canvas->DetachBrush();
            Drawing::Rect rect2(50, 50, 25, 25);
            brush.SetColor(Color(0, 255, 255).AsArgbInt());
            context.canvas->AttachBrush(brush);
            context.canvas->DrawRect(rect2);
            context.canvas->DetachBrush();
            return;
        case ContentIndex::TYPE_TWO:
            Drawing::Rect rect3(30, 10, 20, 40);
            brush.SetColor(Color(255, 0, 0).AsArgbInt());
            context.canvas->AttachBrush(brush);
            context.canvas->DrawRect(rect1);
            context.canvas->DetachBrush();
            Drawing::Rect rect4(100, 30, 100, 20);
            brush.SetColor(Color(15, 220, 36).AsArgbInt());
            context.canvas->AttachBrush(brush);
            context.canvas->DrawRect(rect2);
            context.canvas->DetachBrush();
            return;
        case ContentIndex::TYPE_THREE:
            Drawing::Rect rect5(70, 30, 70, 200);
            brush.SetColor(Color(34, 23, 134).AsArgbInt());
            context.canvas->AttachBrush(brush);
            context.canvas->DrawRect(rect1);
            context.canvas->DetachBrush();
            Drawing::Rect rect6(27, 67, 37, 57);
            brush.SetColor(Color(132, 54, 13).AsArgbInt());
            context.canvas->AttachBrush(brush);
            context.canvas->DrawRect(rect2);
            context.canvas->DetachBrush();
            return;
        default:
            return;
        }
    }
    void SetContentIndex(ContentIndex index)
    {   
        std::cout << "SetContentIndex: " << static_cast<int>(index) << std::endl;
        if (contentIndex_ == nullptr) {
            contentIndex_ = std::shared_ptr<RSProperty<int>>();
        }
        contentIndex_->Set(static_cast<int>(index));
        AttachProperty(contentIndex_);
    }

private:
    std::shared_ptr<RSProperty<int>> contentIndex_;
};
void InitNodes(std::shared_ptr<RSUIDirector> rsUiDirector, int width, int height,
    std::vector<std::shared_ptr<RSCanvasNode>>& nodes, std::shared_ptr<RSNode>& rootNode)
{
    std::cout << "Init " << std::endl;
    auto rsUIContext = rsUiDirector->GetRSUIContext();
    rootNode = RSRootNode::Create(false, false, rsUIContext);
    rootNode->SetBounds(0, 0, width, height);
    rootNode->SetFrame(0, 0, width, height);

    nodes.emplace_back(RSCanvasNode::Create(false, false, rsUIContext));
    nodes[0]->SetBounds(0, 0, width, height);
    nodes[0]->SetFrame(0, 0, width, height);

    rootNode->AddChild(nodes[0], -1);
    rsUiDirector->SetRSRootNode(rootNode->ReinterpretCastTo<RSRootNode>());
}

bool StartTest()
{
    // create rsUIContext
    std::shared_ptr<RSUIDirector> rsUiDirector = RSUIDirector::Create();
    rsUiDirector->Init(true, true);
    auto uiContext = rsUiDirector->GetRSUIContext();
    if (uiContext) {
        std::cout << "RSUIDirector::Create success" << std::endl;
        std::cout << "get RSUIContext by RSUIDirector success" << std::endl;
        std::cout << "RSUIContext token is " << uiContext->GetToken() << std::endl;
    } else {
        std::cout << "RSUIContext::Create failed" << std::endl;
    }
    
    // create rsSurfaceNode
    RSSurfaceNodeConfig surfaceNodeConfig;
    surfaceNodeConfig.SurfaceNodeName = "AppMain_Window";
    RSSurfaceNodeType surfaceNodeType = RSSurfaceNodeType::APP_WINDOW_NODE;
    std::cout << "RSSurfaceNode::Create" << std::endl;
    std::shared_ptr<RSSurfaceNode> surfaceNode =
        RSSurfaceNode::Create(surfaceNodeConfig, surfaceNodeType, true, false, uiContext);
    std::cout << "Create node by RSUIContext success" << std::endl;
    surfaceNode->SetFrameGravity(Gravity::RESIZE_ASPECT_FILL);
    surfaceNode->SetPositionZ(RSSurfaceNode::POINTER_WINDOW_POSITION_Z);
    surfaceNode->SetBounds(0, 0, 600, 600);
    surfaceNode->SetBackgroundColor(SK_ColorWHITE);
    rsUiDirector->SetRSSurfaceNode(surfaceNode);

    // create subNode
    std::shared_ptr<RSNode> rootNode;
    std::vector<std::shared_ptr<RSCanvasNode>> nodes;
    InitNodes(rsUiDirector, 400, 1000, nodes, rootNode);
    surfaceNode->AttachToDisplay(screenId);

    // flush transaction
    auto transaction = uiContext->GetRSTransaction();
    if (!transaction) {
        std::cout << "!transaction" << std::endl;
        return;
    }
    transaction->FlushImplicitTransaction();
    std::cout << "transaction success" << std::endl;
    sleep(2);

    // create contentModifier for contentTransition
    auto contentTransitionModifier = std::make_shared<ContentTransitionModifier>();
    // add modifier to node
    nodes[0]->AddModifier(customModifier);
    auto rsModifierManager = uiContext->GetRSModifierManager();

    // TEST_CASE_1:
    std::cout << "TEST_CASE_1 ContentT" << std::endl;
    contentTransitionModifier->SetContentTransitionParam(ContentTransitionType::OPACITY);
    contentTransitionModifier->SetContentIndex(ContentIndex::TYPE_ONE);
    rsModifierManager->AddModifier(contentTransitionModifier);
    rsUiDirector->FlushModifier();
    transaction->FlushImplicitTransaction();

    // TEST_CASE_2:
    // TEST_CASE_3:
    // TEST_CASE_4:
    sleep(2);

    return true;
}
} // namespace

int main()
{
    StartTest();
    return 0;
}