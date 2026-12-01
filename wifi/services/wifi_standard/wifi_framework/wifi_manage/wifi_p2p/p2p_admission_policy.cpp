/*
 * Copyright (C) 2021-2022 Huawei Device Co., Ltd.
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
#include "p2p_admission_policy.h"

#ifdef FEATURE_P2P_ADMISSION_SUPPORT
#include <algorithm>
namespace OHOS {
namespace Wifi {
P2pAdmissionPolicy &P2pAdmissionPolicy::GetInstance()
{
    static P2pAdmissionPolicy instance;
    return instance;
}

void P2pAdmissionPolicy::SetPolicy(const std::vector<std::string> & autoAcceptAddrs,
    const std::vector<std::string> & denieAddrs)
{
    std::lock_guard<std::mutex> lock(mutex_);
    whitelist_ = autoAcceptAddrs;
    blacklist_ = denieAddrs;
}

bool P2pAdmissionPolicy::IsInWhilelist(const std::string &devAddr)
{
    std::lock_guard<std::mutex> lock(mutex_);
    return std::find(whitelist_.begin(), whitelist_.end(), devAddr) != whitelist_.end();
}

bool P2pAdmissionPolicy::IsInBlacklist(const std::string &devAddr)
{
    std::lock_guard<std::mutex> lock(mutex_);
    return std::find(blacklist_.begin(), blacklist_.end(), devAddr) != blacklist_.end();
}
} // namespace Wifi
} // namespace OHOS
#endif //FEATURE_P2P_ADMISSION_SUPPORT