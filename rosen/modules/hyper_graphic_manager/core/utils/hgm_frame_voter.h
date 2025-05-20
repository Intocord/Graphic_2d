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

 #ifndef HGM_VOTER_H
 #define HGM_VOTER_H
 
 #include <functional>
 #include <memory>
 #include <string>
 #include <vector>
 
 #include "hgm_interface.h"
 #include "variable_frame_rate/rs_variable_frame_rate.h"
 
 namespace OHOS::Rosen {
 using VoteRange = std::pair<uint32_t, uint32_t>;
 
 class HgmVoteNode;
 
 class HgmMergeStrategy {
 public:
     enum MergeType {
         INTERSECTION,
         MAX
     };
     static void MergeRange(VoteRange& voteRange0, const VoteRange& voteRange1, MergeType mergeType);
 
 private:
     static void ByMax(VoteRange& voteRange0, const VoteRange& voteRange1);
     static void ByIntersection(VoteRange& voteRange0, const VoteRange& voteRange1);
 };
 
 class HgmVoteInfos {
 public:
     HgmVoteInfos(IHgmSafeVoter& safeVote) : safeVote_(safeVote) {}
     virtual ~HgmVoteInfos() = default;
 
     // return true if range is changed
     bool AddVoteInfo(pid_t pid, const VoteRange& voteRange);
     // return true if range is changed
     bool RemoveVoteInfo(pid_t pid);
     void Clear() { pidVoteRanges_.clear(); }
     virtual bool GetFirstValidVoteRange(pid_t& pid, VoteRange& voteRange);
     void Dump(std::string& dump) {}
 private:
     IHgmSafeVoter& safeVote_;
     std::vector<std::pair<pid_t, VoteRange>> pidVoteRanges_;
 };
 
 /**
     * auto root = std::make_shared<HgmVoteNode>("")
     * root->AddChild("VOTER_THERMAL")
     * root->AddChild("VOTER_VIRTUALDISPLAY")
     * auto ltpoNode = std::make_shared<HgmVoteNode>("VOTER_LTPO")
     * ltpoNode->AddChild("VOTER_TOUCH")
     * root->AddChild(ltpoNode)
     * root->AddChild("VOTER_IDLE")
     */
 class HgmVoteNode : public std::enable_shared_from_this<HgmVoteNode> {
 public:
     explicit HgmVoteNode(IHgmSafeVoter& safeVote,
         const std::string& name,
         HgmMergeStrategy::MergeType mergeType = HgmMergeStrategy::INTERSECTION);
     ~HgmVoteNode() = default;
 
     // param name: last valid voter name
     VoteRange RootProcess(std::weak_ptr<HgmVoteNode>& lastNode);
     std::string GetName() { return name_; }
     HgmVoteInfos& GetVoteInfosRef() { return voteInfos_; }
     void AddChild(std::shared_ptr<HgmVoteNode> child);
     void AddChild(IHgmSafeVoter& safeVote, const std::string& name,
         HgmMergeStrategy::MergeType mergeType = HgmMergeStrategy::INTERSECTION);
     void InsertChild(const std::string& preVoterName, std::shared_ptr<HgmVoteNode> child);
     bool HasChild(const std::string& voterName);
     void DelChild(const std::string& voterName);
     // break if return value is true
     bool Traversal(const std::function<bool(std::weak_ptr<HgmVoteNode>)>& func);
     void Dump(std::string& dump) {}
 private:
     bool Process(VoteRange& voteRange, std::weak_ptr<HgmVoteNode>& lastNode);
 
     const std::string name_;
     const HgmMergeStrategy::MergeType mergeType_;
     std::vector<std::shared_ptr<HgmVoteNode>> children_{};
 
     HgmVoteInfos voteInfos_;
 };
 
 class HgmFrameVoter : IHgmVote {
 public:
     using ChangeRangeCallbackFunc = std::function<void(const pid_t&, const std::string&, const VoteRange&)>;
     explicit HgmFrameVoter(std::shared_ptr<HgmVoteNode> rootVoteNode) : rootVoteNode_(rootVoteNode) {}
     ~HgmFrameVoter() = default;
 
     bool DeliverVote(pid_t pid, const EventInfo& eventInfo) override;
     // return true if res != lastRes
     bool Process();
     VoteRange GetVoteRange() const { return voteRange_; }
     VoteRange GetLastNode() const { return voteRange_; }
     void SetChangeRangeCallback(const ChangeRangeCallbackFunc& func) { changeRangeCallbackFunc_ = func; }
     void Dump(std::string& dump) {}
 
     // dynamic priority
     virtual void UpdateRootVoteNode(std::shared_ptr<HgmVoteNode>& rootVoteNode) {}
 private:
     VoteRange voteRange_{ OLED_NULL_HZ, OLED_MAX_HZ };
     std::shared_ptr<HgmVoteNode> rootVoteNode_{ nullptr };
     std::weak_ptr<HgmVoteNode> lastNode_;
     ChangeRangeCallbackFunc changeRangeCallbackFunc_{ nullptr };
     std::string extInfo_ = "";
 };
 } // namespace OHOS::Rosen
 #endif // HGM_VOTER_H