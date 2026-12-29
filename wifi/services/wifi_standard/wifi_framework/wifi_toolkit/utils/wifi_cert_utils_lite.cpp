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

#include "wifi_cert_utils.h"
#include "wifi_logger.h"

DEFINE_WIFILOG_LABEL("WifiCertUtils");

namespace OHOS {
namespace Wifi {
int WifiCertUtils::InstallCert(const std::vector<uint8_t>&, const std::string&, std::string&, std::string&)
{
    return -1;
}

int WifiCertUtils::UninstallCert(std::string&)
{
    WIFI_LOGE("UninstallCert is not supported on lite device.");
    return -1;
}
}  // namespace Wifi
}  // namespace OHOS
