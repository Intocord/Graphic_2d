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

#ifndef HGM_FRAME_VOTE_H
#define HGM_FRAME_VOTE_H

#include <unordered_map>
#include <unordered_set>

#include "hgm_multi_app_strategy.h"
#include "hgm_voter.h"

namespace OHOS {
namespace Rosen {
// ext
class HgmFrameVoter final {
public:
    using ChangeRangeCallbackFunc = std::function<void(const std::string&)>;
    using UpdateVoteRuleCallbackFunc = std::function<void(const VoteInfo&, bool)>;

    explicit HgmFrameVoter(HgmMultiAppStrategy& multiAppStrategy);
    ~HgmFrameVoter() = default;

    void CleanVote(pid_t pid);
    VoteRecord GetVoteRecord() const { return voteRecord_; }
    std::vector<std::string> GetVoters() const { return voters_; }
    bool GetVoterGamesEffective() const { return voterGamesEffective_.load(); }
    bool IsDragScene() const { return isDragScene_; }
    void SetDragScene(bool isDragScene) { isDragScene_ = isDragScene; }
    void SetChangeRangeCallback(const ChangeRangeCallbackFunc& func) { markVoteChange_ = func; }
    void SetUpdateVoteRuleCallback(const UpdateVoteRuleCallbackFunc& func) { deliverRefreshRateVote_ = func; }
    void DeliverVote(const VoteInfo& voteInfo, bool eventStatus);
    VoteInfo ProcessVote(const std::string& curScreenStrategyId, int32_t curRefreshRateMode);

    std::unordered_set<std::string> ancoScenes_;
    std::unordered_set<std::string> gameScenes_;
    // FORMAT: <sceneName, pid>
    std::vector<std::pair<std::string, pid_t>> sceneStack_;
private:
    bool MergeLtpo2IdleVote(
        std::vector<std::string>::iterator &voterIter, VoteInfo& resultVoteInfo, VoteRange &mergedVoteRange);
    void CheckAncoVoter(const std::string& voter, VoteInfo& curVoteInfo);
    bool ProcessVoteIter(std::vector<std::string>::iterator& voterIter,
        VoteInfo& resultVoteInfo, VoteRange& voteRange, bool &voterGamesEffective);
    void UpdateVoteRule(const std::string& curScreenStrategyId, int32_t curRefreshRateMode);
    void ChangePriority(uint32_t curScenePriority);
    void ProcessVoteLog(const VoteInfo& curVoteInfo, bool isSkip);
    VoteRecord voteRecord_;
    std::vector<std::string> voters_;
    std::atomic<bool> voterGamesEffective_ = false;
    bool isDragScene_ = false;
    HgmMultiAppStrategy& multiAppStrategy_;
    std::unordered_set<pid_t> pidRecord_;
    ChangeRangeCallbackFunc markVoteChange_{ nullptr };
    UpdateVoteRuleCallbackFunc deliverRefreshRateVote_{ nullptr };
};
} // namespace Rosen
} // namespace OHOS
#endif // HGM_FRAME_VOTE_H