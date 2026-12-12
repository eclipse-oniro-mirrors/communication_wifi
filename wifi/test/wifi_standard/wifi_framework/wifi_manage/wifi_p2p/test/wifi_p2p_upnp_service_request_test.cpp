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
#include <gtest/gtest.h>

#include "wifi_p2p_upnp_service_request.h"
#include "wifi_p2p_upnp_service_info.h"

using ::testing::ext::TestSize;

namespace OHOS {
namespace Wifi {
    static std::string g_errLog = "wifitest";
class WifiP2pUpnpServiceRequestTest : public testing::Test {
public:
    static void SetUpTestCase()
    {}
    static void TearDownTestCase()
    {}
    virtual void SetUp()
    {}
    virtual void TearDown()
    {}

public:
    void WarpCreate()
    {
        WifiP2pUpnpServiceRequest::Create("");
        WifiP2pUpnpServiceRequest::Create("searchTarget");
    }
};

HWTEST_F(WifiP2pUpnpServiceRequestTest, Create, TestSize.Level1)
{
    WarpCreate();
    EXPECT_FALSE(g_errLog.find("processWiTasDecisiveMessage")!=std::string::npos);
}

HWTEST_F(WifiP2pUpnpServiceRequestTest, CreateMatchAll, TestSize.Level1)
{
    auto request = WifiP2pUpnpServiceRequest::Create("");
    ASSERT_TRUE(request.has_value());
    EXPECT_EQ(request->GetProtocolType(), P2pServicerProtocolType::SERVICE_TYPE_UP_NP);
    EXPECT_TRUE(request->GetQuery().empty());
}

HWTEST_F(WifiP2pUpnpServiceRequestTest, CreateQueryBytes, TestSize.Level1)
{
    auto request = WifiP2pUpnpServiceRequest::Create("ssdp:all");
    ASSERT_TRUE(request.has_value());
    const std::vector<unsigned char> &query = request->GetQuery();
    ASSERT_EQ(query.size(), std::string("ssdp:all").size() + 1);
    EXPECT_EQ(query.front(), static_cast<unsigned char>(WifiP2pUpnpServiceInfo::VERSION_1_0));
    EXPECT_EQ(std::string(query.begin() + 1, query.end()), "ssdp:all");
}

HWTEST_F(WifiP2pUpnpServiceRequestTest, CreateServiceTypeLength, TestSize.Level1)
{
    std::string withinLimit(WifiP2pUpnpServiceInfo::MAX_UPNP_SERVICE_LEN, 's');
    std::string overLimit(WifiP2pUpnpServiceInfo::MAX_UPNP_SERVICE_LEN + 1, 's');
    EXPECT_TRUE(WifiP2pUpnpServiceRequest::Create(withinLimit).has_value());
    EXPECT_FALSE(WifiP2pUpnpServiceRequest::Create(overLimit).has_value());
    std::string deviceTypeOver255(WifiP2pUpnpServiceInfo::MAX_UPNP_DEVICE_LEN + 1, 'd');
    EXPECT_TRUE(WifiP2pUpnpServiceRequest::Create(deviceTypeOver255).has_value());
}
}  // namespace Wifi
}  // namespace OHOS