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
#ifndef OHOS_MOCK_ENHANCE_SERVICE_H
#define OHOS_MOCK_ENHANCE_SERVICE_H
 
#include "ienhance_service.h"
 
namespace OHOS {
namespace Wifi {
/*
 * Header-only stub of IEnhanceService for StaStateMachine unit tests.
 * Only GetWifiEnhanceConfig(AIRPLANE_SSID_LIST) is exercised by the tested
 * code path; all other pure virtuals are no-op/default returns so the class
 * can be instantiated without a full gMock mock (IEnhanceService has 60+
 * pure virtuals). Tests set `airplaneSsidList` before calling
 * SyncDeviceEverConnectedState to drive the airplane-SSID branch.
 */
class MockEnhanceService : public IEnhanceService {
public:
    std::vector<std::string> airplaneSsidList;
    // 校园WiFi自动认证能力开关（enhance 侧特性宏+CCM 开关的综合结果），默认关闭
    bool campusWifiAuthEnabled = false;
    // SetWifiSelfCureState 调用记录（快速回连和自愈状态通知），供 UT 断言
    bool lastSelfCureState = false;
    int selfCureStateCallCount = 0;
    // NotifyWifiDisconnectReason 调用记录（漫游失败/密码错误等断连原因上送），供 UT 断言
    int wifiDisconnectReasonCallCount = 0;
    int lastWifiDisconnectReason = 0;
    int lastWifiDisconnectSubReason = 0;

    ErrCode RegisterMovementEnhanceCallback(MovementEnhanceCallback callback) override { return WIFI_OPT_SUCCESS; }
    ErrCode UnRegisterMovementEnhanceCallback() override { return WIFI_OPT_SUCCESS; }
    ErrCode Init() override { return WIFI_OPT_SUCCESS; }
    ErrCode UnInit() override { return WIFI_OPT_SUCCESS; }
    bool AllowScanBySchedStrategy() override { return false; }
    ErrCode SetEnhanceParam(int64_t availableTime) override { return WIFI_OPT_SUCCESS; }
    ErrCode InstallFilterProgram(const HpfFilterData &data) override { return WIFI_OPT_SUCCESS; }
    WifiCategory GetWifiCategory(std::vector<WifiInfoElem> infoElems, int chipsetCategory,
        int chipsetFeatrureCapability) override { return WifiCategory{}; }
    ErrCode SetLowTxPower(const WifiLowPowerParam wifiLowPowerParam) override { return WIFI_OPT_SUCCESS; }
    void NotifyInternetState(const int netState) override {}
    void DealScanResult(const std::vector<InterScanInfo>& results) override {}
    void NotifyWurState(const int wurState, const uint16_t reasonCode) override {}
    void NotifyAudioSceneChanged(const bool isAudioScene) override {}
    void ProcessWifiNetlinkReportEvent(const int type, const std::vector<uint8_t>& recvMsg) override {}
    bool CheckChbaConncted() override { return false; }
    void StopGetCacResultAndLocalCac(int reason) override {}
    IsCACDetectInProgress GetCacRadarDetectionStatus() override { return IsCACDetectInProgress{}; }
    bool IsScanAllowed(WifiScanDeviceInfo &scanDeviceInfo) override { return false; }
    bool IsItCustNetwork(WifiDeviceConfig &config) override { return false; }
    ErrCode DealDhcpOfferResult(const OperationCmd &cmd, const IpInfo &ipInfo, uint32_t &retSize) override
    {
        return WIFI_OPT_SUCCESS;
    }
    ErrCode IsGatewayChanged(bool &isChanged) override { return WIFI_OPT_SUCCESS; }
    ErrCode GetStaticIpConfig(const bool &isMultiDhcpServer, const bool &startSelfcure, IpInfo &ipInfo) override
    {
        return WIFI_OPT_SUCCESS;
    }
    bool IsWideBandwidthSupported() override { return false; }
    ErrCode RegisterP2pEnhanceCallback(const std::string &name, P2pEnhanceCallback callback) override
    {
        return WIFI_OPT_SUCCESS;
    }
    bool IsCustomNetwork(WifiDeviceConfig &config) override { return false; }
    bool CheckEnhanceVapAvailable() override { return false; }
    bool IsSpecificNetwork(WifiDeviceConfig &config) override { return false; }
    ErrCode Hid2dGetSelfWifiCfgInfo(SelfCfgType cfgType, char cfgData[CFG_DATA_MAX_BYTES],
        int* getDatValidLen) override { return WIFI_OPT_SUCCESS; }
    ErrCode Hid2dSetPeerWifiCfgInfo(PeerCfgType cfgType, char cfgData[CFG_DATA_MAX_BYTES],
        int setDataValidLen) override { return WIFI_OPT_SUCCESS; }
    void OnSettingsWlanEnterReceive() override {}
    void OnSettingsDialogClick(bool click, Wifi5gFeatureType type) override {}
    void OnNotificationReceive(int notificationId) override {}
    void OnDontShowReceive(int notificationId) override {}
    void OnDialogClick(bool click) override {}
    void ResetNetworkSettingsNotify() override {}
    int FreqEnhance(int freq, bool is160M) override { return freq; }
    bool DfsUsable() override { return false; }
    void SetEnhanceSignalPollInfo(WifiSignalPollInfo &info) override {}
    void NotifyMloSignalPollInfo(std::vector<WifiSignalPollInfo> &mloSignalInfo) override {}
    void CrowdsourcedDataReportInterface(const WifiCrowdsourcedInfo& wifiCrowdsourcedInfo) override {}
    void OnWifiLinkTypeChanged(const WifiLinkType &wifiLinkType) override {}
    void HandleBeaconLost() override {}
    std::string CheckPortalNet(const std::string &ssid, const std::string &portalUrl) override { return ""; }
    bool IsCampusWifiAuthEnabled() override { return campusWifiAuthEnabled; }
    bool HasCampusWifiCredential(const std::string &ssid) override { return false; }
    LimitSwitchScenes GetLimitSwitchScenes() override { return LimitSwitchScenes{}; }
    DfsControlData GetDfsControlData() override { return DfsControlData{}; }
    void CloseCAC() override {}
    ErrCode RegisterSensorEnhanceCallback(SensorEnhanceCallback callback) override { return WIFI_OPT_SUCCESS; }
    bool CheckScanInfo(bool isGetScanInfoList, int uid = 0) override { return false; }
    bool CheckScanInfoInUnsafeWiFiWhiteList(InterScanInfo &wifiInfo) override { return false; }
    Ipv6ControlData GetIpv6ControlData() override { return Ipv6ControlData{}; }
    bool IsInActionListenState() override { return false; }
    int32_t GetPackageNum(std::string packageName) override { return -1; }
    ErrCode ReadNvInfo(int nvPhynum, std::string &nvInfo) override { return WIFI_OPT_SUCCESS; }
    void OnFoldStateChanged(const int foldStatus) override {}
    void SetChipSetInfos(int chipsetCategory, int chipsetFeatureCapability) override {}
    bool IsSupportLpScanAbility() override { return false; }
    void NotifyWifiDisconnectReason(const int reason, const int subReason) override
    {
        ++wifiDisconnectReasonCallCount;
        lastWifiDisconnectReason = reason;
        lastWifiDisconnectSubReason = subReason;
    }
    bool GrsProbe() override { return false; }
    int GenelinkInterface(int eventId, int commParam) override { return 0; }
    ErrCode NotifyGenelinkSelectedConfig(WifiDeviceConfig &config) override { return WIFI_OPT_SUCCESS; }
    ErrCode RegisterStaEnhanceCallback(StaEnhanceCallback callback) override { return WIFI_OPT_SUCCESS; }
    ErrCode SetBtCoexistState(CoexistState state, CoexistReason reason) override { return WIFI_OPT_SUCCESS; }
    void SetWifiSelfCureState(bool isEnable) override
    {
        lastSelfCureState = isEnable;
        ++selfCureStateCallCount;
    }
    void SetGameLatencyFeatureEnabled(bool enabled, const std::string& featureName) override {}
    EnhanceConfigVariant GetWifiEnhanceConfig(WifiEnhanceConfigType type) override
    {
        if (type == WifiEnhanceConfigType::AIRPLANE_SSID_LIST) {
            return airplaneSsidList;
        }
        return std::vector<std::string>{};
    }
    void ReportGameSceneInfo(const WifiNetworkControlInfo &networkControlInfo) override {}
    void OnWifiDeviceConfigChange(int32_t status, const WifiDeviceConfig &config, bool isRemoveAll) override {}
    bool IsSameGateway(const std::string &bssid1, const std::string &bssid2) override { return false; }
    void UpdateGatewayRelation(std::string &bssid1, std::string &bssid2, bool isSameGateway) override {}
    WifiDeviceFeatures GetDeviceFeatures() override { return WifiDeviceFeatures{}; }
    void UpdateNetStatsTraffic(const NetStats& netStats) override {}
    void SetEnhanceP2pSignalPollInfo(bool needKeepAlgo, const WifiSignalPollInfo &info,
        const std::string p2pInterfaceName) override {}
    ErrCode StartExtPortal(std::string &url, int netId, int deviceType) override { return WIFI_OPT_SUCCESS; }
    void ReportChrEventData(const std::string eventname, const std::string jsonBody) override {}
    bool IsDpaSwitchAllowed() override { return false; }
    bool IsDpaSwitchingInClone() override { return false; }
    void NotifyDpaSwitch(DpaSwitchDir direction, bool isReset) override {}
    void OnAppDied(const std::string &bundleName) override {}
};
}  // namespace Wifi
}  // namespace OHOS
#endif  // OHOS_MOCK_ENHANCE_SERVICE_H