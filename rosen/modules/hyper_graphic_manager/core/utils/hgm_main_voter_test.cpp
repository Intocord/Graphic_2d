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

 #include "hgm_main_voter.h"

 namespace OHOS::Rosen {
 TEST(HgmMergeStrategyTest, TestAll) {
     std::vector<std::tuple<VoteRange, VoteRange, HgmMergeStrategy::MergeType, VoteRange>> testCases = {
         {{0, 0}, {0, 0}, HgmMergeStrategy::MAX, {0, 0} },
         {{30, 80}, {10, 30}, HgmMergeStrategy::MAX, {30, 80} },
         {{30, 80}, {10, 40}, HgmMergeStrategy::MAX, {30, 80} },
         {{30, 80}, {40, 50}, HgmMergeStrategy::MAX, {40, 80} },
         {{30, 80}, {40, 90}, HgmMergeStrategy::MAX, {40, 90} },
         {{30, 80}, {90, 100}, HgmMergeStrategy::MAX, {90, 100} },
         {{30, 80}, {10, 30}, HgmMergeStrategy::INTERSECTION, {30, 30} },
         {{30, 80}, {10, 40}, HgmMergeStrategy::INTERSECTION, {30, 40} },
         {{30, 80}, {40, 50}, HgmMergeStrategy::INTERSECTION, {40, 50} },
         {{30, 80}, {40, 90}, HgmMergeStrategy::INTERSECTION, {40, 80} },
         {{30, 80}, {90, 100}, HgmMergeStrategy::INTERSECTION, {80, 80} },
     };
     for (auto& [range0, range1, mergeType, res] : testCases) {
         HgmMergeStrategy::MergeRange(range0, range1, mergeType);
         EXPECT_EQ(range0, res);
     }
 }
 
 class HgmSafeVoterMock : public IHgmSafeVoter {
 public:
     HgmSafeVoterMock() = default;
     ~HgmSafeVoterMock() = default;
     bool CheckPidValid(pid_t pid, bool onlyCheckForegroundApp) override
     {
         // 1, 2, 3 are foreground app
         return pid == 1 || pid == 2 || pid == 3;
     }
 };
 
 TEST(HgmVoteInfosTest, VoteInfo) {
     HgmSafeVoterMock safeVote;
     HgmVoteInfos voteInfos(safeVote);
     VoteRange voteRange;
 
     // test null
     EXPECT_FALSE(voteInfos.GetFirstValidVoteRange(voteRange));
     EXPECT_FALSE(voteInfos.RemoveVoteInfo(4)); // 4 : not existed pid
 
     // <addOrDel, pid, min, max, hasValidRange, rangeRes>
     std::vector<std::tuple<bool, pid_t, uint32_t, uint32_t, bool, VoteRange>> testCases = {
         {true, 1, 10, 20, true, {10, 20}},
         {true, 2, 30, 40, true, {30, 40}},
         {true, 1, 10, 20, true, {10, 20}},
         {true, 1, 15, 25, true, {15, 25}},
         {true, 3, 50, 60, true, {50, 60}},
         {true, 5, 70, 80, true, {50, 60}},
         {false, 4, 0, 0, true, {50, 60}},
         {false, 3, 0, 0, true, {15, 25}},
         {false, 2, 0, 0, true, {15, 25}},
         {false, 1, 0, 0, false, {15, 25}},
         {false, 5, 0, 0, false, {15, 25}},
         {false, 1, 0, 0, false, {15, 25}},
     };
 
     for (auto& [addOrDel, pid, min, max, expHasValidRange, ExpRange] : testCases) {
         if (addOrDel) {
             voteInfos.AddVoteInfo(pid, (VoteRange{min, max}));
         }
         else {
             voteInfos.RemoveVoteInfo(pid);
         }
         EXPECT_EQ(voteInfos.GetFirstValidVoteRange(voteRange), expHasValidRange);
         EXPECT_EQ(voteRange, ExpRange);
     }
 }
 
 TEST(HgmVoteNodeTest, Child) {
     HgmSafeVoterMock safeVote;
     HgmVoteNode root(safeVote, "root", HgmMergeStrategy::INTERSECTION);
 
     // add by name
     root.AddChild(safeVote, "child1");
     EXPECT_TRUE(root.HasChild("child1"));
     EXPECT_FALSE(root.HasChild("child2"));
 
     root.AddChild(safeVote, "child2");
     EXPECT_TRUE(root.HasChild("child1"));
     EXPECT_TRUE(root.HasChild("child2"));
 
     root.DelChild("child1");
     EXPECT_FALSE(root.HasChild("child1"));
     EXPECT_TRUE(root.HasChild("child2"));
 
     root.DelChild("child2");
     EXPECT_FALSE(root.HasChild("child1"));
     EXPECT_FALSE(root.HasChild("child2"));
 
     // add by node
     auto child1 = std::make_shared<HgmVoteNode>(safeVote, "child1", HgmMergeStrategy::MAX);
     root.AddChild(child1);
     EXPECT_TRUE(root.HasChild("child1"));
     root.DelChild("child1");
     EXPECT_FALSE(root.HasChild("child1"));
 
     // insert
     auto child2 = std::make_shared<HgmVoteNode>(safeVote, "child2");
     root.InsertChild("child2", child1);
     EXPECT_TRUE(root.HasChild("child1"));
     root.InsertChild("child1", child2);
     EXPECT_TRUE(root.HasChild("child2"));
 }
 
 TEST(HgmVoteNodeTest, Traversal) {
     HgmSafeVoterMock safeVote;
     HgmVoteNode root(safeVote, "root", HgmMergeStrategy::INTERSECTION);
     root.AddChild(safeVote, "child1");
 
     bool check1 = false;
     bool check2 = false;
     root.Traversal([&check1, &check2](std::weak_ptr<HgmVoteNode> node) -> bool {
         auto nodePtr = node.lock();
         if (nodePtr == nullptr) {
             return false;
         }
         if (nodePtr->GetName() == "child1") {
             check1 = true;
         }
         if (nodePtr->GetName() == "child2") {
             check2 = true;
         }
         return false;
         });
 }
 
 TEST(HgmVoteNodeTest, Process) {
     HgmSafeVoterMock safeVote;
     HgmVoteNode root(safeVote, "root", HgmMergeStrategy::INTERSECTION);
     auto child1 = std::make_shared<HgmVoteNode>(safeVote, "child1");
     auto child2 = std::make_shared<HgmVoteNode>(safeVote, "child2", HgmMergeStrategy::MAX);
     auto child3 = std::make_shared<HgmVoteNode>(safeVote, "child3");
     auto grandson1 = std::make_shared<HgmVoteNode>(safeVote, "grandson1");
     auto grandson2 = std::make_shared<HgmVoteNode>(safeVote, "grandson2");
     root.AddChild(child1);
     root.AddChild(child2);
     root.AddChild(child3);
     child2->AddChild(grandson1);
     child2->AddChild(grandson2);
 
     auto clearFunc = [&]() {
         child1->GetVoteInfosRef().Clear();
         child2->GetVoteInfosRef().Clear();
         child3->GetVoteInfosRef().Clear();
         grandson1->GetVoteInfosRef().Clear();
         grandson2->GetVoteInfosRef().Clear();
         };
 
     std::weak_ptr<HgmVoteNode> lastNode;
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ OLED_NULL_HZ, OLED_120_HZ }));
 
     EXPECT_EQ(lastNode.lock(), nullptr);
     EXPECT_EQ(child2->RootProcess(lastNode), (VoteRange{ OLED_NULL_HZ, OLED_120_HZ }));
     EXPECT_EQ(lastNode.lock(), nullptr);
 
     // 1: pid
     // MAX
     clearFunc();
     child2->GetVoteInfosRef().AddVoteInfo(1, { 30, 80 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 30, 80 }));
     grandson1->GetVoteInfosRef().AddVoteInfo(1, { 10, 30 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 30, 80 }));
     grandson1->GetVoteInfosRef().AddVoteInfo(1, { 10, 40 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 30, 80 }));
     grandson1->GetVoteInfosRef().AddVoteInfo(1, { 40, 50 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 40, 80 }));
     grandson1->GetVoteInfosRef().AddVoteInfo(1, { 40, 90 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 40, 90 }));
     grandson1->GetVoteInfosRef().AddVoteInfo(1, { 90, 100 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 90, 100 }));
 
     // INTERSECTION
     clearFunc();
     child1->GetVoteInfosRef().AddVoteInfo(1, { 30, 80 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 30, 80 }));
     child2->GetVoteInfosRef().AddVoteInfo(1, { 10, 30 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 30, 30 }));
     child2->GetVoteInfosRef().AddVoteInfo(1, { 10, 40 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 30, 40 }));
     child2->GetVoteInfosRef().AddVoteInfo(1, { 40, 50 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 40, 50 }));
     child2->GetVoteInfosRef().AddVoteInfo(1, { 40, 90 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 40, 80 }));
     child2->GetVoteInfosRef().AddVoteInfo(1, { 90, 100 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 80, 80 }));
 
     /**
      * 30 80      -> 30 80
      * 40 70      -> 40 70
      * ---- 30 80 -> 40 80
      * ---- 50 60 -> 50 80
      * 40 60      -> 50 60
      */
     clearFunc();
     child1->GetVoteInfosRef().AddVoteInfo(1, {30, 80});
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 30, 80 })) << "add child1 vote";
     child2->GetVoteInfosRef().AddVoteInfo(1, { 40, 70 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 40, 70 })) << "add child2 vote";
     EXPECT_EQ(lastNode.lock()->GetName(), "child2");
     grandson1->GetVoteInfosRef().AddVoteInfo(1, { 30, 80 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 40, 80 })) << "add grandson1 vote";
     EXPECT_EQ(lastNode.lock()->GetName(), "grandson1");
     grandson2->GetVoteInfosRef().AddVoteInfo(1, { 50, 60 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 50, 80 })) << "add grandson2 vote";
     child3->GetVoteInfosRef().AddVoteInfo(1, { 40, 60 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 50, 60 })) << "add child3 vote";
     child3->GetVoteInfosRef().RemoveVoteInfo(1);
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 50, 80 })) << "remove child3 vote";
     EXPECT_EQ(lastNode.lock()->GetName(), "grandson2");
     child1->GetVoteInfosRef().RemoveVoteInfo(1);
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 50, 80 })) << "remove child3 vote";
     EXPECT_EQ(lastNode.lock()->GetName(), "grandson2");
 
     // break
     clearFunc();
     child1->GetVoteInfosRef().AddVoteInfo(1, { 30, 80 });
     child2->GetVoteInfosRef().AddVoteInfo(1, { 80, 100 });
     child3->GetVoteInfosRef().AddVoteInfo(1, { 50, 60 });
     EXPECT_EQ(root.RootProcess(lastNode), (VoteRange{ 80, 80 })) << "break if min == max";
     EXPECT_EQ(lastNode.lock()->GetName(), "child2");
 }
 } // OHOS::Rosen