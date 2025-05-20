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
#include <unordered_map>

namespace OHOS::Rosen {
// ========== HgmVoteInfos ==========
bool HgmVoteInfos::AddVoteInfo(pid_t pid, const VoteRange& voteRange)
{
    auto iter = std::find_if(pidVoteRanges_.begin(), pidVoteRanges_.end(), [&pid](const auto& item) {
        return item.first == pid;
        });
    if (iter == pidVoteRanges_.end()) {
        // add
        pidVoteRanges_.emplace_back(std::pair<pid_t, VoteRange>(pid, voteRange));
        return true;
    }
    if (iter->second != voteRange || iter != pidVoteRanges_.end() - 1) {
        // modify
        pidVoteRanges_.erase(iter);
        pidVoteRanges_.emplace_back(std::pair<pid_t, VoteRange>(pid, voteRange));
        return true;
    }
    return false;
}

bool HgmVoteInfos::RemoveVoteInfo(pid_t pid)
{
    bool res = false;
    for (auto iter = pidVoteRanges_.begin(); iter != pidVoteRanges_.end();) {
        if (iter->first == pid) {
            iter = pidVoteRanges_.erase(iter);
            res = true;
        }
        else {
            iter++;
        }
    }
    return res;
}

bool HgmVoteInfos::GetFirstValidVoteRange(pid_t& pid, VoteRange& voteRange)
{
    auto iter = std::find_if(pidVoteRanges_.rbegin(), pidVoteRanges_.rend(), [this](const auto& item) {
        return safeVote_.CheckPidValid(item.first, false);
        });
    if (iter != pidVoteRanges_.rend()) {
        pid = iter->first;
        voteRange = iter->second;
        return true;
    }
    return false;
}

// ========== HgmMergeStrategy ==========
void HgmMergeStrategy::MergeRange(
    VoteRange& voteRange0, const VoteRange& voteRange1, HgmMergeStrategy::MergeType mergeType)
{
    const static std::unordered_map<MergeType,
        std::function<void(VoteRange&, const VoteRange&)>> mergeRangeFunc = {
            {MergeType::MAX, &HgmMergeStrategy::ByMax},
            {MergeType::INTERSECTION, &HgmMergeStrategy::ByIntersection}
    };
    if (auto iter = mergeRangeFunc.find(mergeType); iter != mergeRangeFunc.end()) {
        return (iter->second)(voteRange0, voteRange1);
    }
}

void HgmMergeStrategy::ByMax(VoteRange& voteRange0, const VoteRange& voteRange1)
{
    voteRange0.first = std::max(voteRange0.first, voteRange1.first);
    voteRange0.second = std::max(voteRange0.second, voteRange1.second);
}

void HgmMergeStrategy::ByIntersection(VoteRange& voteRange0, const VoteRange& voteRange1)
{
    auto& min0 = voteRange0.first;
    auto& max0 = voteRange0.second;
    auto& min1 = voteRange1.first;
    auto& max1 = voteRange1.second;
    if (min0 < min1) {
        min0 = std::min(min1, max0);
    }
    if (max0 > max1) {
        max0 = std::max(max1, min0);
    }
}

// ========== HgmVoteNode ==========
HgmVoteNode::HgmVoteNode(IHgmSafeVoter& safeVote, const std::string& name, HgmMergeStrategy::MergeType mergeType)
    : voteInfos_(HgmVoteInfos(safeVote)), name_(name), mergeType_(mergeType)
{
}

VoteRange HgmVoteNode::RootProcess(std::weak_ptr<HgmVoteNode>& lastNode)
{
    VoteRange voteRange{ OLED_NULL_HZ, OLED_120_HZ };
    Process(voteRange, lastNode);
    return voteRange;
}

bool HgmVoteNode::Process(VoteRange& res, std::weak_ptr<HgmVoteNode>& lastNode)
{
    VoteRange voteRange;
    pid_t pid = 0;
    bool ret = voteInfos_.GetFirstValidVoteRange(pid, voteRange);
    auto iter = children_.begin();
    if (!ret) {
        // find first valid vote range
        iter = std::find_if(children_.begin(), children_.end(), [&voteRange, &lastNode](const auto& item) {
            if (item == nullptr) {
                return false;
            }
            return item->Process(voteRange, lastNode);
            });
        if (iter != children_.end()) {
            ret = true;
            ++iter;
        }
    } else {
        lastNode = weak_from_this();
    }
    for (; iter != children_.end(); ++iter) {
        VoteRange childVoteRange;
        if (*iter == nullptr || !(*iter)->Process(childVoteRange, lastNode)) {
            continue;
        }
        HgmMergeStrategy::MergeRange(voteRange, childVoteRange, mergeType_);
        if (voteRange.first == voteRange.second) {
            break;
        }
    }
    if (ret) {
        res = voteRange;
    }
    return ret;
}

void HgmVoteNode::AddChild(std::shared_ptr<HgmVoteNode> child)
{
    children_.emplace_back(child);
}

void HgmVoteNode::AddChild(IHgmSafeVoter& safeVote, const std::string& name, HgmMergeStrategy::MergeType mergeType)
{
    AddChild(std::make_shared<HgmVoteNode>(safeVote, name, mergeType));
}

void HgmVoteNode::InsertChild(const std::string& preVoterName, std::shared_ptr<HgmVoteNode> child)
{
    auto iter = std::find_if(children_.begin(), children_.end(), [&preVoterName](const auto& item) {
        return item != nullptr && item->GetName() == preVoterName;
        });
    children_.insert(iter, child);
}

bool HgmVoteNode::HasChild(const std::string& voterName)
{
    auto iter = std::find_if(children_.begin(), children_.end(), [&voterName](const auto& item) {
        return item != nullptr && item->GetName() == voterName;
        });
    return iter != children_.end();
}

void HgmVoteNode::DelChild(const std::string& voterName)
{
    auto iter = std::find_if(children_.begin(), children_.end(), [&voterName](const auto& item) {
        return item != nullptr && item->GetName() == voterName;
        });
    children_.erase(iter);
}

bool HgmVoteNode::Traversal(const std::function<bool(std::weak_ptr<HgmVoteNode>)>& func)
{
    if (func == nullptr) {
        return false;
    }
    if (func(weak_from_this())) {
        return true;
    }
    for (auto& child : children_) {
        if (child->Traversal(func)) {
            return true;
        }
    }
    return false;
}

// ========== HgmFrameVoter ==========
bool HgmFrameVoter::DeliverVote(pid_t pid, const EventInfo& eventInfo)
{
    bool needReProcess = false;
    if (rootVoteNode_ == nullptr) {
        return needReProcess;
    }
    rootVoteNode_->Traversal([&pid, &eventInfo, &needReProcess] (std::weak_ptr<HgmVoteNode> voteNodeWPtr) {
        auto voteNode = voteNodeWPtr.lock();
        if (voteNode == nullptr || voteNode->GetName() != eventInfo.eventName) {
            return false;
        }
        auto& voteInfos = voteNode->GetVoteInfosRef();
        if (eventInfo.eventStatus) {
            needReProcess = voteInfos.AddVoteInfo(pid, { eventInfo.minRefreshRate, eventInfo.maxRefreshRate });
        }
        else {
            needReProcess = voteInfos.RemoveVoteInfo(pid);
        }
        return true;
        });
    if (needReProcess) {
        Process();
    }
    return needReProcess;
}

bool HgmFrameVoter::Process()
{
    if (rootVoteNode_ == nullptr) {
        return false;
    }
    UpdateRootVoteNode(rootVoteNode_);
    auto voteRange = rootVoteNode_->RootProcess(lastNode_);
    std::string voterName = "";
    pid_t pid = 0;
    auto lastNode = lastNode_.lock();
    if (lastNode) {
        voterName = lastNode->GetName();
        auto& voteInfos = lastNode->GetVoteInfosRef();
        if (voteInfos) {
            voteInfos.GetFirstValidVoteRange(pid, voteRange);
        }
    }
    if (voteRange != voteRange_) {
        voteRange_ = voteRange;
        if (changeRangeCallbackFunc_ != nullptr) {
            changeRangeCallbackFunc_(pid, voterName, voteRange);
        }
        return true;
    }
    return false;
}
} // OHOS::Rosen