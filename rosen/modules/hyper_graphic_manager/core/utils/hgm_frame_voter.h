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

#ifndef HGM_MAIN_VOTE_H
#define HGM_MAIN_VOTE_H

#include <unordered_map>
#include <unordered_set>

#include "hgm_interface.h"
#include "hgm_voter.h"

namespace OHOS {
namespace Rosen {
// ext
class HgmFrameVoter final : public HgmVoter {
public:
    explicit HgmFrameVoter(const std::vector<std::string>& voters, IHgmSafeVoter& safeVote);
    ~HgmFrameVoter() = default;
    bool CleanVote(pid_t pid, std::string& voterName);
private:
    bool MergeLtpo2IdleVote(
        std::vector<std::string>::iterator &voterIter, VoteInfo& resultVoteInfo, VoteRange &mergedVoteRange);
    void CheckAncoVoter(const std::string& voter, VoteInfo& curVoteInfo);
    bool ProcessVote(std::vector<std::string>::iterator& voterIter,
        VoteInfo& resultVoteInfo, VoteRange& voteRange, bool &voterGamesEffective);
    std::unordered_set<pid_t> pidRecord_;
    std::unordered_map<std::string, std::pair<std::vector<VoteInfo>, bool>> voteRecord_;
    std::atomic<bool> voterGamesEffective_ = false;
    bool isDragScene_ = false;
    IHgmSafeVoter& multiAppStrategy_;
    std::unordered_set<std::string> ancoScenes_;
};
} // namespace Rosen
} // namespace OHOS
#endif // HGM_MAIN_VOTE_H