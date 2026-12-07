/*
 * Copyright (C) 2026 Huawei Device Co., Ltd.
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
namespace Wifi {
const int MAX_P2P_ADMISSION_LIST_SIZE = 100;

/**
 * @Description Admission policy of the p2p group. The devices in the whitelist join the group
 * without user confirmation, the devices in the blocklist are removed from the group.
 *
 * @note The policy is kept in memory only. It becomes empty once the wifi service restarts, so the
 * caller has to set it again after a restart.
 */
class P2pAdmissionPolicy {
public:
    static P2pAdmissionPolicy &GetInstance();

    /**
     * @Description Replace the whole policy. Every address is normalized to lower case with ':'
     * separators. When any address is invalid the whole request is rejected, so the policy keeps
     * its previous value.
     *
     * @param autoAcceptAddrs - device address allowed to join without user confirmation
     * @param denieAddrs - device address denied from connecting to the group
     * @return true - applied; false - at least one address is invalid, nothing is applied
     */
    bool SetPolicy(const std::vector<std::string> &autoAcceptAddrs, const std::vector<std::string> &denieAddrs);

    /**
     * @Description Check whether the device is allowed to join the group without user confirmation.
     *
     * @param devAddr - device address
     * @return true - in the whitelist; false - not in the whitelist or invalid address
     */
    bool IsInWhitelist(const std::string &devAddr);

    /**
     * @Description Check whether the device is denied from connecting to the group.
     *
     * @param devAddr - device address
     * @return true - in the blocklist; false - not in the blocklist or invalid address
     */
    bool IsInBlocklist(const std::string &devAddr);

private:
    P2pAdmissionPolicy() = default;
    ~P2pAdmissionPolicy() = default;
    P2pAdmissionPolicy(const P2pAdmissionPolicy &) = delete;
    P2pAdmissionPolicy &operator=(const P2pAdmissionPolicy &) = delete;

    std::mutex mutex_;
    std::vector<std::string> whitelist_;
    std::vector<std::string> blocklist_;
};
} //namespace Wifi
} //namespace OHOS
#endif
#endif
