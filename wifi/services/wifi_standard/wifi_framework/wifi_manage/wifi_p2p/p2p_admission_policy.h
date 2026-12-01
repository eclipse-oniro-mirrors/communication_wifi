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
#ifndef OHOS_WIFI_P2P_ADMISSION_POLICY
#define OHOS_WIFI_P2P_ADMISSION_POLICY

#ifdef FEATURE_P2P_ADMISSION_SUPPORT

#include <mutex>
#include <string>
#include <vector>

namespace OHOS {
namespace WIFI {
const int MAX_P2P_ADMISSION_LIST_SIZE = 100;

class P2pAdmissionPolicy {
public:
    static P2pAdmissionPolicy &GetInstance();

    void SetPolicy(const std::vector<std::string> & autoAcceptAddrs, const std::vector<std::string> & denieAddrs);

    bool IsInWhilelist(const std::string &devAddr);

    bool IsInBlacklist(const std::string &devAddr);

private:
    P2pAdmissionPolicy() = default;
    ~P2pAdmissionPolicy() = default;
    P2pAdmissionPolicy(const P2pAdmissionPolicy &) = delete;
    P2pAdmissionPolicy &operator=(const P2pAdmissionPolicy &) = delete;

    std::mutex mutex_;
    std::vector<std::string> whitelist_;
    std::vector<std::string> blacklist_;
};
} //namespace WIFI
} //namespace OHOS
#endif
#endif