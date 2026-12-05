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
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "mock_p2p_pendant.h"
#include "mock_wifi_p2p_hal_interface.h"
#include "p2p_group_join_state.h"
#include "mock_p2p_monitor.h"
#include "mock_wifi_settings.h"
#ifdef FEATURE_P2P_ADMISSION_SUPPORT
#include "p2p_admission_policy.h"
#endif

using ::testing::_;
using ::testing::Return;
using ::testing::ext::TestSize;

namespace OHOS {
namespace Wifi {
    static std::string g_errLog = "wifitest";
class P2pGroupJoinStateTest : public testing::Test {
public:
    static void SetUpTestCase()
    {}
    static void TearDownTestCase()
    {}
    virtual void SetUp()
    {
        pMockP2pPendant.reset(new MockP2pPendant());
        pP2pGroupJoinState.reset(
            new P2pGroupJoinState(pMockP2pPendant->GetP2pStateMachine(), groupManager, deviceManager));
        pGroupFormedState.reset(
            new GroupFormedState(pMockP2pPendant->GetP2pStateMachine(), groupManager, deviceManager));
#ifdef FEATURE_P2P_ADMISSION_SUPPORT
        P2pAdmissionPolicy::GetInstance().SetPolicy({}, {});
#endif
    }
    virtual void TearDown()
    {
#ifdef FEATURE_P2P_ADMISSION_SUPPORT
        P2pAdmissionPolicy::GetInstance().SetPolicy({}, {});
#endif
        pP2pGroupJoinState.reset();
        EXPECT_CALL(WifiP2PHalInterface::GetInstance(), RegisterP2pCallback(_));
        pGroupFormedState.reset();
        pMockP2pPendant.reset();
    }

public:
    void AddSaveP2pConfig1()
    {
        InternalMessagePtr msg = std::make_shared<InternalMessage>();
        msg->SetMessageName(static_cast<int>(P2P_STATE_MACHINE_CMD::P2P_EVENT_PROV_DISC_PBC_REQ));

        WifiP2pTempDiscEvent procDisc;

        WifiP2pDevice device;
        device.SetDeviceAddress("AA:BB:CC:DD:EE:FF");
        procDisc.SetDevice(device);
        msg->SetMessageObj(procDisc);
        pGroupFormedState->ExecuteStateMsg(msg);
    }
    void AddSaveP2pConfig2()
    {
        InternalMessagePtr msg = std::make_shared<InternalMessage>();
        msg->SetMessageName(static_cast<int>(P2P_STATE_MACHINE_CMD::P2P_EVENT_PROV_DISC_ENTER_PIN));

        WifiP2pTempDiscEvent procDisc;

        WifiP2pDevice device;
        device.SetDeviceAddress("AA:BB:CC:DD:EE:FF");
        procDisc.SetDevice(device);
        msg->SetMessageObj(procDisc);
        pGroupFormedState->ExecuteStateMsg(msg);
    }
#ifdef FEATURE_P2P_ADMISSION_SUPPORT
    bool IsWhitelistedPbcInvitation(const WpsInfo &wps, const std::string &devAddr)
    {
        return P2pGroupJoinState::IsWhitelistedPbcInvitation(wps, devAddr);
    }
#endif
    std::unique_ptr<P2pGroupJoinState> pP2pGroupJoinState;
    std::unique_ptr<MockP2pPendant> pMockP2pPendant;
    std::unique_ptr<GroupFormedState> pGroupFormedState;
    WifiP2pGroupManager groupManager;
    WifiP2pDeviceManager deviceManager;
};

HWTEST_F(P2pGroupJoinStateTest, GoInState, TestSize.Level1)
{
    pP2pGroupJoinState->GoInState();
    EXPECT_FALSE(g_errLog.find("processWiTasDecisiveMessage")!=std::string::npos);
}

HWTEST_F(P2pGroupJoinStateTest, GoOutState, TestSize.Level1)
{
    pP2pGroupJoinState->GoOutState();
    EXPECT_FALSE(g_errLog.find("processWiTasDecisiveMessage")!=std::string::npos);
}

HWTEST_F(P2pGroupJoinStateTest, ExecuteStateMsg, TestSize.Level1)
{
    InternalMessagePtr msg = std::make_shared<InternalMessage>();
    msg->SetMessageName(static_cast<int>(P2P_STATE_MACHINE_CMD::P2P_EVENT_PROV_DISC_FAILURE));
    pP2pGroupJoinState->ExecuteStateMsg(msg);

    AddSaveP2pConfig2();
    msg->SetMessageName(static_cast<int>(P2P_STATE_MACHINE_CMD::INTERNAL_CONN_USER_ACCEPT));
    std::string inputPin;
    msg->SetMessageObj(inputPin);
    EXPECT_CALL(WifiP2PHalInterface::GetInstance(), P2pStopFind())
        .WillOnce(Return(WifiErrorNo::WIFI_HAL_OPT_FAILED))
        .WillOnce(Return(WifiErrorNo::WIFI_HAL_OPT_FAILED));
    EXPECT_CALL(WifiP2PHalInterface::GetInstance(), StartWpsPin(_, _, _, _))
        .WillOnce(Return(WifiErrorNo::WIFI_HAL_OPT_FAILED));
    EXPECT_CALL(WifiP2PHalInterface::GetInstance(), StartWpsPbc(_, _))
        .WillOnce(Return(WifiErrorNo::WIFI_HAL_OPT_FAILED));
    pP2pGroupJoinState->ExecuteStateMsg(msg);
    AddSaveP2pConfig1();
    pP2pGroupJoinState->ExecuteStateMsg(msg);
    msg->SetMessageName(static_cast<int>(P2P_STATE_MACHINE_CMD::PEER_CONNECTION_USER_REJECT));
    pP2pGroupJoinState->ExecuteStateMsg(msg);
}

HWTEST_F(P2pGroupJoinStateTest, ProcessCmdP2pDisable, TestSize.Level1)
{
    InternalMessagePtr msg = std::make_shared<InternalMessage>();
    msg->SetMessageName(static_cast<int>(P2P_STATE_MACHINE_CMD::CMD_P2P_DISABLE));
    EXPECT_TRUE(pP2pGroupJoinState->ExecuteStateMsg(msg));
}
#ifdef FEATURE_P2P_ADMISSION_SUPPORT
HWTEST_F(P2pGroupJoinStateTest, WhitelistedPbcInvitationIsAutoAccepted, TestSize.Level1)
{
    WpsInfo wps;
    wps.SetWpsMethod(WpsMethod::WPS_METHOD_PBC);
    /* the policy uses the lower case address, it must match the upper case device address */
    P2pAdmissionPolicy::GetInstance().SetPolicy({"aa:bb:cc:dd:ee:ff"}, {});
    EXPECT_TRUE(IsWhitelistedPbcInvitation(wps, "AA:BB:CC:DD:EE:FF"));
}

HWTEST_F(P2pGroupJoinStateTest, PbcInvitationFromUnknownDeviceNeedsConfirm, TestSize.Level1)
{
    WpsInfo wps;
    wps.SetWpsMethod(WpsMethod::WPS_METHOD_PBC);
    P2pAdmissionPolicy::GetInstance().SetPolicy({"aa:bb:cc:dd:ee:ff"}, {});
    EXPECT_FALSE(IsWhitelistedPbcInvitation(wps, "11:22:33:44:55:66"));
}

HWTEST_F(P2pGroupJoinStateTest, WhitelistedNonPbcInvitationNeedsConfirm, TestSize.Level1)
{
    WpsInfo wps;
    wps.SetWpsMethod(WpsMethod::WPS_METHOD_DISPLAY);
    P2pAdmissionPolicy::GetInstance().SetPolicy({"aa:bb:cc:dd:ee:ff"}, {});
    EXPECT_FALSE(IsWhitelistedPbcInvitation(wps, "aa:bb:cc:dd:ee:ff"));
}

HWTEST_F(P2pGroupJoinStateTest, GoInStateWithWhitelistedPbcInvitation, TestSize.Level1)
{
    /* on a whitelist hit GoInState sends the automatic accept message and returns without a dialog */
    auto &stateMachine = pMockP2pPendant->GetP2pStateMachine();
    WpsInfo wps;
    wps.SetWpsMethod(WpsMethod::WPS_METHOD_PBC);
    stateMachine.savedP2pConfig.SetDeviceAddress("AA:BB:CC:DD:EE:FF");
    stateMachine.savedP2pConfig.SetWpsInfo(wps);
    P2pAdmissionPolicy::GetInstance().SetPolicy({"aa:bb:cc:dd:ee:ff"}, {});
    EXPECT_CALL(stateMachine,
        SendMessage(static_cast<int>(P2P_STATE_MACHINE_CMD::INTERNAL_CONN_USER_ACCEPT), _)).Times(1);
    pP2pGroupJoinState->GoInState();
}
#endif
}  // namespace Wifi
}  // namespace OHOS
