/*
 * Copyright (C) 2021 Huawei Device Co., Ltd.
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
#ifndef OHOS_WIFI_P2P_UPNP_SERVICE_REQUEST_H
#define OHOS_WIFI_P2P_UPNP_SERVICE_REQUEST_H

#include "wifi_p2p_msg.h"
#include "p2p_macro.h"
#include <optional>
#include <string>

namespace OHOS {
namespace Wifi {
class WifiP2pUpnpServiceRequest : public WifiP2pServiceRequest {
    FRIEND_GTEST(WifiP2pUpnpServiceRequest);
public:
    /**
     * @Description Create a UPnP service discovery request.
     * An empty search target matches all services. A target longer than 512 bytes is rejected.
     *
     * @param searchTarget - UPnP search target, can be empty
     * @return std::optional<WifiP2pUpnpServiceRequest>
     */
    static std::optional<WifiP2pUpnpServiceRequest> Create(const std::string &searchTarget);

    /**
     * @Description Destroy the WifiP2pUpnpServiceRequest object.
     *
     */
    ~WifiP2pUpnpServiceRequest() = default;

protected:
    /**
     * @Description Construct a new WifiP2pUpnpServiceRequest object.
     *
     */
    WifiP2pUpnpServiceRequest();
    /**
     * @Description Construct a new WifiP2pUpnpServiceRequest object.
     *
     * @param query - unique query string
     */
    explicit WifiP2pUpnpServiceRequest(std::string query);
    explicit WifiP2pUpnpServiceRequest(const std::vector<unsigned char> &data);
};
}  // namespace Wifi
}  // namespace OHOS
#endif /* OHOS_WIFI_P2P_UPNP_SERVICE_REQUEST_H */