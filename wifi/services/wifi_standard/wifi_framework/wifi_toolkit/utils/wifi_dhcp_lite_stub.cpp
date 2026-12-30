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

#include "dhcp_c_api.h"

extern "C" {
DhcpErrorCode RegisterDhcpServerCallBack(const char *, const ServerCallBack *)
{
    return DHCP_FAILED;
}

DhcpErrorCode StartDhcpServer(const char *)
{
    return DHCP_FAILED;
}

DhcpErrorCode StopDhcpServer(const char *)
{
    return DHCP_FAILED;
}

DhcpErrorCode SetDhcpRange(const char *, const DhcpRange *)
{
    return DHCP_FAILED;
}

DhcpErrorCode SetDhcpName(const char *, const char *)
{
    return DHCP_FAILED;
}

DhcpErrorCode PutDhcpRange(const char *, const DhcpRange *)
{
    return DHCP_FAILED;
}

DhcpErrorCode RemoveAllDhcpRange(const char *)
{
    return DHCP_FAILED;
}

DhcpErrorCode GetDhcpClientInfos(const char *, int, DhcpStationInfo *, int *)
{
    return DHCP_FAILED;
}

DhcpErrorCode UpdateLeasesTime(const char *)
{
    return DHCP_FAILED;
}
}
