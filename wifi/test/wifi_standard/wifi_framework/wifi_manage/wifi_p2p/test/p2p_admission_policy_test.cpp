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
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#ifdef FEATURE_P2P_ADMISSION_SUPPORT
#include "p2p_admission_policy.h"

using ::testing::ext::TestSize;

namespace OHOS {
namespace Wifi {
class P2pAdmissionPolicyTest : public testing::Test {
public:
    static void SetUpTestCase()
    {}
    static void TearDownTestCase()
    {}
    void SetUp() override
    {
        P2pAdmissionPolicy::GetInstance().SetPolicy({}, {});
    }
    void TearDown() override
    {
        P2pAdmissionPolicy::GetInstance().SetPolicy({}, {});
    }
};

HWTEST_F(P2pAdmissionPolicyTest, GetInstanceReturnsSameObject, TestSize.Level1)
{
    EXPECT_EQ(&P2pAdmissionPolicy::GetInstance(), &P2pAdmissionPolicy::GetInstance());
}

HWTEST_F(P2pAdmissionPolicyTest, EmptyPolicyMatchesNothing, TestSize.Level1)
{
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("aa:bb:cc:dd:ee:ff"));
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().IsInBlocklist("aa:bb:cc:dd:ee:ff"));
}

HWTEST_F(P2pAdmissionPolicyTest, WhitelistHit, TestSize.Level1)
{
    P2pAdmissionPolicy::GetInstance().SetPolicy({"aa:bb:cc:dd:ee:ff"}, {});
    EXPECT_TRUE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("aa:bb:cc:dd:ee:ff"));
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("11:22:33:44:55:66"));
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().IsInBlocklist("aa:bb:cc:dd:ee:ff"));
}

HWTEST_F(P2pAdmissionPolicyTest, BlocklistHit, TestSize.Level1)
{
    P2pAdmissionPolicy::GetInstance().SetPolicy({}, {"11:22:33:44:55:66"});
    EXPECT_TRUE(P2pAdmissionPolicy::GetInstance().IsInBlocklist("11:22:33:44:55:66"));
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().IsInBlocklist("aa:bb:cc:dd:ee:ff"));
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("11:22:33:44:55:66"));
}

HWTEST_F(P2pAdmissionPolicyTest, AddressIsCaseInsensitive, TestSize.Level1)
{
    P2pAdmissionPolicy::GetInstance().SetPolicy({"AA:BB:CC:DD:EE:FF"}, {"11:22:33:44:55:66"});
    EXPECT_TRUE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("aa:bb:cc:dd:ee:ff"));
    EXPECT_TRUE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("AA:BB:CC:DD:EE:FF"));
    EXPECT_TRUE(P2pAdmissionPolicy::GetInstance().IsInBlocklist("11:22:33:44:55:66"));
}

HWTEST_F(P2pAdmissionPolicyTest, AddressSeparatorIsNormalized, TestSize.Level1)
{
    P2pAdmissionPolicy::GetInstance().SetPolicy({"aa-bb-cc-dd-ee-ff"}, {});
    EXPECT_TRUE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("aa:bb:cc:dd:ee:ff"));
    EXPECT_TRUE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("AA-BB-CC-DD-EE-FF"));
}

HWTEST_F(P2pAdmissionPolicyTest, InvalidAddressRejectsWholePolicy, TestSize.Level1)
{
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().SetPolicy({"invalid-address", "aa:bb:cc:dd:ee:ff"}, {}));
    /* the whole request is rejected, so the previous (empty) policy is kept */
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("aa:bb:cc:dd:ee:ff"));
}

HWTEST_F(P2pAdmissionPolicyTest, InvalidDevAddrNeverHits, TestSize.Level1)
{
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().IsInWhitelist(""));
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().IsInBlocklist("not-a-mac"));
}

HWTEST_F(P2pAdmissionPolicyTest, ValidAddrListIsApplied, TestSize.Level1)
{
    EXPECT_TRUE(P2pAdmissionPolicy::GetInstance().SetPolicy({"aa:bb:cc:dd:ee:ff", "AA-BB-CC-DD-EE-01"}, {}));
    EXPECT_TRUE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("aa:bb:cc:dd:ee:ff"));
    EXPECT_TRUE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("aa:bb:cc:dd:ee:01"));
}

HWTEST_F(P2pAdmissionPolicyTest, InvalidAddrListIsRejected, TestSize.Level1)
{
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().SetPolicy({"aa:bb:cc:dd:ee:ff", "aa:bb:cc:dd:ee"}, {}));
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().SetPolicy({}, {""}));
}

HWTEST_F(P2pAdmissionPolicyTest, SetPolicyIsFullReplacement, TestSize.Level1)
{
    P2pAdmissionPolicy::GetInstance().SetPolicy({"aa:bb:cc:dd:ee:ff"}, {});
    EXPECT_TRUE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("aa:bb:cc:dd:ee:ff"));
    P2pAdmissionPolicy::GetInstance().SetPolicy({"11:22:33:44:55:66"}, {});
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("aa:bb:cc:dd:ee:ff"));
    EXPECT_TRUE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("11:22:33:44:55:66"));
}

HWTEST_F(P2pAdmissionPolicyTest, SetPolicyWithEmptyListRemovesPolicy, TestSize.Level1)
{
    P2pAdmissionPolicy::GetInstance().SetPolicy({"aa:bb:cc:dd:ee:ff"}, {"11:22:33:44:55:66"});
    P2pAdmissionPolicy::GetInstance().SetPolicy({}, {});
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("aa:bb:cc:dd:ee:ff"));
    EXPECT_FALSE(P2pAdmissionPolicy::GetInstance().IsInBlocklist("11:22:33:44:55:66"));
}

HWTEST_F(P2pAdmissionPolicyTest, AddressInBothListsIsKeptInBoth, TestSize.Level1)
{
    P2pAdmissionPolicy::GetInstance().SetPolicy({"aa:bb:cc:dd:ee:ff"}, {"aa:bb:cc:dd:ee:ff"});
    EXPECT_TRUE(P2pAdmissionPolicy::GetInstance().IsInWhitelist("aa:bb:cc:dd:ee:ff"));
    EXPECT_TRUE(P2pAdmissionPolicy::GetInstance().IsInBlocklist("aa:bb:cc:dd:ee:ff"));
}
}  // namespace Wifi
}  // namespace OHOS
#endif //FEATURE_P2P_ADMISSION_SUPPORT
