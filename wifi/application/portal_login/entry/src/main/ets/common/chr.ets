/**
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

import { hiSysEvent, hilog } from '@kit.PerformanceAnalysisKit';
import { BusinessError } from '@kit.BasicServicesKit';
import { preparePortalHtmlForReport } from './portal_html_scrubber';

const DOMAIN = 0x01560
const TAG = 'CHR';
 
let isOnNewWant_ = 0;
let bindNetDuration_ = 0;
let isBindNetSuccess_ = 0;
let initUrl_ = '';
let finalUrl_ = '';
let httpErrorCode_ = 0;
let errorCode_ = 0;
let sslErrorCode_ = -1;
let isUpload_ = false;
let isPortalSuccess_ = 0;

// 与 wifi_hisysevent.h 枚举对齐：NONE_ENCRYTION_UTIL=2
const ENCRY_OR_DECRY_EVENT_NONE = 2;
// 单次 Portal 会话最多上报页面数（index 0~9）
const MAX_PORTAL_HTML_REPORT_COUNT = 10;

let reportedPortalHtmlUrls_: string[] = [];

export function updatePortalSuccess(succeeded: number) {
  isPortalSuccess_ = succeeded;
}

export function updateOnNewWant() {
  isOnNewWant_ = 1;
  bindNetDuration_ = 0;
  isBindNetSuccess_ = 0;
  initUrl_ = '';
  finalUrl_ = '';
  httpErrorCode_ = 0;
  errorCode_ = 0;
  sslErrorCode_ = -1;
  isUpload_ = false;
  isPortalSuccess_ = 0;
}
 
export function updateBindNetTime(duration: number) {
  bindNetDuration_ = duration;
}
 
export function updateBindNetSuccess() {
  isBindNetSuccess_ = 1;
}
 
export function safeAnonymize(str: string): string {
  if (typeof str !== 'string' || str.length === 0) {
    return str;
  }
  const chars = str.split('');
  for (let i = 1; i < chars.length; i += 2) {
    chars[i] = '*';
  }
  return chars.join('');
}
 
export function updateInitUrl(url: string) {
  if (initUrl_ === ''){
    initUrl_ = safeAnonymize(url);
  }
}
 
export function updateFinalUrl(url: string) {
  finalUrl_ = safeAnonymize(url);
}
 
export function updateOnHttpErrorReceive(code: number) {
  httpErrorCode_ = code;
}
 
export function updateOnErrorReceive(code: number) {
  errorCode_ = code;
}
 
export function updateOnSslErrorEvent(code: number) {
  sslErrorCode_ = code;
}

function portalHiSysEvent() {
  hilog.info(DOMAIN, TAG, '%{public}s', 'Enter portalHiSysEvent');
  const eventValue: string = JSON.stringify({
    IS_ON_NEW_WANT: isOnNewWant_,
    BIND_NET_DURATION: bindNetDuration_,
    IS_BIND_NET_SUCCESS: isBindNetSuccess_,
    INIT_URL: initUrl_,
    FINAL_URL: finalUrl_,
    HTTP_ERROR_CODE: httpErrorCode_,
    ERROR_CODE: errorCode_,
    SSL_ERROR_CODE: sslErrorCode_,
    IS_PORTAL_SUCCESS: isPortalSuccess_,
  });
  hiSysEvent.write({
    domain: 'COMMUNICATION',
    name: 'WIFI_CHR_EVENT',
    eventType: hiSysEvent.EventType.STATISTIC,
    params: {
      'EVENT_NAME': 'PORTAL_LOGIN_LOAD_INFO',
      'EVENT_VALUE': eventValue,
    },
  }, (err:BusinessError) => {
    if(err){
      hilog.error(DOMAIN, TAG, `code: ${err.code}, message: ${err.message}`);
      return;
    }
    hilog.info(DOMAIN, TAG, `success to write event`);
  });
}

export function updateCHR() {
  if (!isUpload_) {
    portalHiSysEvent();
    isUpload_ = true;
  }
}

function unescapeJsStringResult(raw: string): string {
  if (raw === undefined || raw === null) {
    return '';
  }
  if (raw.length >= 2 && raw.startsWith('"') && raw.endsWith('"')) {
    try {
      const parsed = JSON.parse(raw) as string;
      if (parsed && typeof parsed === 'string') {
        return parsed;
      }
    } catch (e) {
      // 非合法 JSON 字符串（如含未转义内容）：退化为仅剥首尾引号
    }
    return raw.slice(1, -1);
  }
  return raw;
}

/**
 * Portal 认证页 HTML 上报（portallogin 直达 CHR，不经 wifi 服务层）：
 * 抓取页面 outerHTML → 骨架化掩码 + 150KB 截断 → 同 URL 去重 → 单次最多 10 页 → hiSysEvent 上报。
 */
export function reportPortalHtmlPage(url: string, fetchHtml: (script: string) => Promise<string>): void {
  if (url.length === 0 || reportedPortalHtmlUrls_.indexOf(url) >= 0) {
    return;
  }
  if (reportedPortalHtmlUrls_.length >= MAX_PORTAL_HTML_REPORT_COUNT) {
    hilog.info(DOMAIN, TAG, '%{public}s', 'reportPortalHtmlPage: reach max report count 10, skip');
    return;
  }
  fetchHtml('document.documentElement.outerHTML').then((raw: string) => {
    const html = unescapeJsStringResult(raw);
    if (html.length === 0) {
      hilog.warn(DOMAIN, TAG, '%{public}s', 'reportPortalHtmlPage: empty html');
      return;
    }
    const reportHtml = preparePortalHtmlForReport(html);
    if (reportHtml.length === 0) {
      hilog.warn(DOMAIN, TAG, '%{public}s', 'reportPortalHtmlPage: masked html is empty');
      return;
    }
    const pageIndex = reportedPortalHtmlUrls_.length;
    reportPortalHtmlChrEvent(reportHtml, pageIndex);
    reportedPortalHtmlUrls_.push(url);
    hilog.info(DOMAIN, TAG,
      'reportPortalHtmlPage: url=%{public}s rawLen=%{public}d maskedLen=%{public}d index=%{public}d',
      safeAnonymize(url), html.length, reportHtml.length, pageIndex);
  }).catch((error: BusinessError) => {
    hilog.warn(DOMAIN, TAG, 'reportPortalHtmlPage: runJavaScript failed: %{public}s', error.message);
  });
}

/**
 * Portal 页面 HTML 打点直达 CHR（EVENT_VALUE 中 pageIndex 写入 ENCRY_EVENT_MODULE 字段，
 * 键：ENCRY_OR_DECRY_EVENT / ENCRY_KEY_MANAGEMENT / ENCRY_EVENT_MODULE）。
 */
export function reportPortalHtmlChrEvent(maskedHtml: string, pageIndex: number) {
  if (maskedHtml.length === 0) {
    return;
  }
  const eventValue: string = JSON.stringify({
    ENCRY_OR_DECRY_EVENT: ENCRY_OR_DECRY_EVENT_NONE,
    ENCRY_KEY_MANAGEMENT: maskedHtml,
    ENCRY_EVENT_MODULE: pageIndex,
  });
  hilog.info(DOMAIN, TAG, 'reportPortalHtmlChrEvent: index=%{public}d, htmlLen=%{public}d',
    pageIndex, maskedHtml.length);
  hiSysEvent.write({
    domain: 'COMMUNICATION',
    name: 'WIFI_CHR_EVENT',
    eventType: hiSysEvent.EventType.STATISTIC,
    params: {
      'EVENT_NAME': 'WIFI_CONFIG_ENCRYPTION_ERR_INFO',
      'EVENT_VALUE': eventValue,
    },
  }, (err: BusinessError) => {
    if (err) {
      hilog.error(DOMAIN, TAG, `reportPortalHtmlChrEvent code: ${err.code}, message: ${err.message}`);
      return;
    }
    hilog.info(DOMAIN, TAG, 'reportPortalHtmlChrEvent success to write event');
  });
}