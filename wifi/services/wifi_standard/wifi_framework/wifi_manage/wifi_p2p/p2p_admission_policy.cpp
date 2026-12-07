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
#include "p2p_admission_policy.h"

#ifdef FEATURE_P2P_ADMISSION_SUPPORT
#include <algorithm>
#include <cctype>
#include "mac_address.h"
#include "wifi_logger.h"

DEFINE_WIFILOG_P2P_LABEL("P2pAdmissionPolicy");

namespace OHOS {
namespace Wifi {
namespace {
std::string NormalizeDevAddr(const std::string &devAddr)
{
    std::string normalized = devAddr;
    std::transform(normalized.begin(), normalized.end(), normalized.begin(),
        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    std::replace(normalized.begin(), normalized.end(), '-', ':');
    if (!MacAddress::IsValidMac(normalized)) {
        return "";
    }
    return normalized;
}

bool NormalizeList(const std::vector<std::string> &addrs, std::vector<std::string> &normalizedAddrs)
{
    normalizedAddrs.clear();
    for (const auto &addr : addrs) {
        std::string normalized = NormalizeDevAddr(addr);
        if (normalized.empty()) {
            WIFI_LOGW("invalid device address: %{private}s", addr.c_str());
            return false;
        }
        if (std::find(normalizedAddrs.begin(), normalizedAddrs.end(), normalized) == normalizedAddrs.end()) {
            normalizedAddrs.push_back(normalized);
        }
    }
    return true;
}
} //namespace

P2pAdmissionPolicy &P2pAdmissionPolicy::GetInstance()
{
    static P2pAdmissionPolicy instance;
    return instance;
}

bool P2pAdmissionPolicy::SetPolicy(const std::vector<std::string> &autoAcceptAddrs,
    const std::vector<std::string> &denieAddrs)
{
    std::vector<std::string> whitelist;
    std::vector<std::string> blocklist;
    if (!NormalizeList(autoAcceptAddrs, whitelist) || !NormalizeList(denieAddrs, blocklist)) {
        return false;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    whitelist_ = whitelist;
    blocklist_ = blocklist;
    WIFI_LOGI("set p2p admission policy, whitelist %{public}zu, blocklist %{public}zu",
        whitelist_.size(), blocklist_.size());
    return true;
}

bool P2pAdmissionPolicy::IsInWhitelist(const std::string &devAddr)
{
    std::string normalized = NormalizeDevAddr(devAddr);
    if (normalized.empty()) {
        WIFI_LOGW("invalid device address: %{private}s", devAddr.c_str());
        return false;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    return std::find(whitelist_.begin(), whitelist_.end(), normalized) != whitelist_.end();
}

bool P2pAdmissionPolicy::IsInBlocklist(const std::string &devAddr)
{
    std::string normalized = NormalizeDevAddr(devAddr);
    if (normalized.empty()) {
        WIFI_LOGW("invalid device address: %{private}s", devAddr.c_str());
        return false;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    return std::find(blocklist_.begin(), blocklist_.end(), normalized) != blocklist_.end();
}
} // namespace Wifi
} // namespace OHOS
#endif //FEATURE_P2P_ADMISSION_SUPPORT
