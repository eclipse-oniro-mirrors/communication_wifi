/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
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

#include <functional>
#include <set>
#include <string>
#include "multi_sta_manager.h"
#include "wifi_chr_adapter.h"
#include "wifi_device_service_impl.h"
#include "wifi_hisysevent.h"
#include "wifi_scan_manager.h"
#include "wifi_sta_manager.h"

namespace OHOS {
namespace Wifi {
void EnhanceWriteWifiStateHiSysEvent(const std::string&, WifiOperType)
{}

void EnhanceWriteWifiOpenAndCloseFailedHiSysEvent(int, std::string, int)
{}

void WriteWifiOperateStateHiSysEvent(int, int)
{}

void WriteWifiScanApiFailHiSysEvent(const std::string&, const WifiScanFailReason)
{}

void WriteSoftApOperateHiSysEvent(int)
{}

ErrCode WifiDeviceServiceImpl::ReceiveNetworkControlInfo(const WifiNetworkControlInfo&)
{
    return WIFI_OPT_NOT_SUPPORTED;
}

ErrCode WifiDeviceServiceImpl::LimitSpeed(const int, const int)
{
    return WIFI_OPT_NOT_SUPPORTED;
}

ErrCode WifiDeviceServiceImpl::SetLowTxPower(const WifiLowPowerParam)
{
    return WIFI_OPT_NOT_SUPPORTED;
}

ErrCode WifiDeviceServiceImpl::SetAppFrozen(std::set<int>, bool)
{
    return WIFI_OPT_NOT_SUPPORTED;
}

ErrCode WifiDeviceServiceImpl::ResetAllFrozenApp()
{
    return WIFI_OPT_NOT_SUPPORTED;
}

ErrCode WifiDeviceServiceImpl::DisableAutoJoin(const std::string&)
{
    return WIFI_OPT_NOT_SUPPORTED;
}

ErrCode WifiDeviceServiceImpl::EnableAutoJoin(const std::string&)
{
    return WIFI_OPT_NOT_SUPPORTED;
}

ErrCode WifiDeviceServiceImpl::RegisterAutoJoinCondition(const std::string&, const std::function<bool()>&)
{
    return WIFI_OPT_NOT_SUPPORTED;
}

ErrCode WifiDeviceServiceImpl::DeregisterAutoJoinCondition(const std::string&)
{
    return WIFI_OPT_NOT_SUPPORTED;
}

ErrCode WifiDeviceServiceImpl::RegisterFilterBuilder(const FilterTag&, const std::string&, const FilterBuilder&)
{
    return WIFI_OPT_NOT_SUPPORTED;
}

ErrCode WifiDeviceServiceImpl::DeregisterFilterBuilder(const FilterTag&, const std::string&)
{
    return WIFI_OPT_NOT_SUPPORTED;
}

ErrCode WifiDeviceServiceImpl::RegisterCommonBuilder(const TagType&, const std::string&, const CommonBuilder&)
{
    return WIFI_OPT_NOT_SUPPORTED;
}

ErrCode WifiDeviceServiceImpl::DeregisterCommonBuilder(const TagType&, const std::string&)
{
    return WIFI_OPT_NOT_SUPPORTED;
}

ErrCode WifiDeviceServiceImpl::SetSatelliteState(const int)
{
    return WIFI_OPT_NOT_SUPPORTED;
}

MultiStaManager::MultiStaManager(MultiStaManager::Role role, int id) : mid(id), curRole(role),
    pMultiStaStateMachine(nullptr)
{}

MultiStaManager::~MultiStaManager()
{}

ErrCode MultiStaManager::InitMultiStaManager()
{
    return WIFI_OPT_NOT_SUPPORTED;
}

ErrCode MultiStaManager::RegisterCallback(const MultiStaModeCallback &callbacks)
{
    mcb = callbacks;
    return WIFI_OPT_SUCCESS;
}

MultiStaStateMachine *MultiStaManager::GetMachine()
{
    return nullptr;
}

void MultiStaManager::SetRole(Role role)
{
    curRole = role;
}

MultiStaManager::Role MultiStaManager::GetRole()
{
    return curRole;
}

void WifiStaManager::StopUnloadStaSaTimer(void)
{}

void WifiStaManager::StartUnloadStaSaTimer(void)
{}

void WifiScanManager::StopUnloadScanSaTimer(void)
{}

void WifiScanManager::StartUnloadScanSaTimer(void)
{}
}  // namespace Wifi
}  // namespace OHOS
