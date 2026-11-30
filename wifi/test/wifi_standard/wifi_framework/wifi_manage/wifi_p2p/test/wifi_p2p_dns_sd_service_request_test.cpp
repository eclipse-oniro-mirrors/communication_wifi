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

#include "wifi_p2p_dns_sd_service_request.h"
#include "wifi_p2p_dns_sd_service_info.h"

using ::testing::ext::TestSize;

namespace OHOS {
namespace Wifi {
    static std::string g_errLog = "wifitest";
class WifiP2pDnsSdServiceRequestTest : public testing::Test {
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
    void WarpCreate1()
    {
        WifiP2pDnsSdServiceRequest::Create("", "");
        EXPECT_FALSE(g_errLog.find("processWiTasDecisiveMessage")!=std::string::npos);
    }
    void WarpCreate2()
    {
        WifiP2pDnsSdServiceRequest::Create("", "serviceType");
        EXPECT_FALSE(g_errLog.find("processWiTasDecisiveMessage")!=std::string::npos);
    }
    void WarpCreate3()
    {
        WifiP2pDnsSdServiceRequest::Create("instanceName", "serviceType");
        EXPECT_FALSE(g_errLog.find("processWiTasDecisiveMessage")!=std::string::npos);
    }
    void WarpDnsHexToBytes()
    {
        EXPECT_EQ(WifiP2pDnsSdServiceRequest::DnsHexToBytes("00"), std::string(1, '\0'));
        EXPECT_EQ(WifiP2pDnsSdServiceRequest::DnsHexToBytes("0"), "");
        EXPECT_EQ(WifiP2pDnsSdServiceRequest::DnsHexToBytes("0g"), "");
    }
};

HWTEST_F(WifiP2pDnsSdServiceRequestTest, Create1, TestSize.Level1)
{
    WarpCreate1();
}

HWTEST_F(WifiP2pDnsSdServiceRequestTest, Create2, TestSize.Level1)
{
    WarpCreate2();
}

HWTEST_F(WifiP2pDnsSdServiceRequestTest, Create3, TestSize.Level1)
{
    WarpCreate3();
}

HWTEST_F(WifiP2pDnsSdServiceRequestTest, CreateMatchAll, TestSize.Level1)
{
    auto request = WifiP2pDnsSdServiceRequest::Create("", "");
    ASSERT_TRUE(request.has_value());
    EXPECT_EQ(request->GetProtocolType(), P2pServicerProtocolType::SERVICE_TYPE_BONJOUR);
    EXPECT_TRUE(request->GetQuery().empty());
}

HWTEST_F(WifiP2pDnsSdServiceRequestTest, CreatePtrQueryBytes, TestSize.Level1)
{
    auto request = WifiP2pDnsSdServiceRequest::Create("", "_ipp._tcp");
    ASSERT_TRUE(request.has_value());
    const std::vector<unsigned char> expected = {0x04, 0x5f, 0x69, 0x70, 0x70, 0xc0, 0x0c, 0x00, 0x0c, 0x01};
    EXPECT_EQ(request->GetQuery(), expected);
}

HWTEST_F(WifiP2pDnsSdServiceRequestTest, CreateInvalidParam, TestSize.Level1)
{
    EXPECT_FALSE(WifiP2pDnsSdServiceRequest::Create("instance", "").has_value());
    std::string overLen(WifiP2pDnsSdServiceInfo::MAX_DNS_SD_NAME_LEN + 1, 'a');
    EXPECT_FALSE(WifiP2pDnsSdServiceRequest::Create(overLen, "_ipp._tcp").has_value());
    EXPECT_FALSE(WifiP2pDnsSdServiceRequest::Create("instance", overLen).has_value());
}

HWTEST_F(WifiP2pDnsSdServiceRequestTest, DnsHexToBytes, TestSize.Level1)
{
    WarpDnsHexToBytes();
}
}  // namespace Wifi
}  // namespace OHOS