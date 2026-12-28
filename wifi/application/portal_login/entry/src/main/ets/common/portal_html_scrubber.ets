/**
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

/**
 * Portal 认证页 HTML 骨架化脱敏（手写 tokenizer，零正则）：
 * - 标签间文本（含 title/textarea 内容）：非空白连续段（含实体/多字节字符）统一折叠为一个 '*'，空白/缩进保留
 * - HTML 注释丢弃；<script>/<style> 内容整段丢弃（保留空标签对）
 * - 属性仅保留白名单 class/id/type/name/checked，其余删除
 * - DOCTYPE、标签名与嵌套层级保留；闭合标签规范化为 </name>，自闭合保留 />
 */

interface TagAttr {
  nameLower: string;
  hasValue: boolean;
  quote: string;
  vs: number;
  ve: number;
}

interface TagCollectResult {
  end: number;
  tag: string;
  closed: boolean;
}

const KEEP_ATTRS: string[] = ['class', 'id', 'type', 'name', 'checked'];

function isWsCode(c: number): boolean {
  return c === 0x20 || (c >= 0x09 && c <= 0x0D);
}

function isDigitCode(c: number): boolean {
  return c >= 0x30 && c <= 0x39;
}

function isAlphaCode(c: number): boolean {
  return (c >= 0x41 && c <= 0x5A) || (c >= 0x61 && c <= 0x7A);
}

function isAlnumCode(c: number): boolean {
  return isAlphaCode(c) || isDigitCode(c);
}

function isHexCode(c: number): boolean {
  return isDigitCode(c) || (c >= 0x41 && c <= 0x46) || (c >= 0x61 && c <= 0x66);
}

function tryEntity(src: string, i: number): number {
  const n = src.length;
  let j = i + 1;
  if (j >= n) {
    return 0;
  }
  if (src.charAt(j) === '#') {
    j++;
    if (j < n && (src.charAt(j) === 'x' || src.charAt(j) === 'X')) {
      j++;
      const st = j;
      while (j < n && j - i <= 12 && isHexCode(src.charCodeAt(j))) {
        j++;
      }
      if (j === st) {
        return 0;
      }
    } else {
      const st = j;
      while (j < n && j - i <= 12 && isDigitCode(src.charCodeAt(j))) {
        j++;
      }
      if (j === st) {
        return 0;
      }
    }
  } else if (isAlphaCode(src.charCodeAt(j))) {
    j++;
    while (j < n && j - i <= 32 && isAlnumCode(src.charCodeAt(j))) {
      j++;
    }
  } else {
    return 0;
  }
  if (j < n && src.charAt(j) === ';' && j - i <= 32) {
    return j - i + 1;
  }
  return 0;
}

function tagNameOf(tag: string): string {
  let p = 1;
  if (p < tag.length && tag.charAt(p) === '/') {
    p++;
  }
  let e = p;
  while (e < tag.length) {
    const c = tag.charCodeAt(e);
    if (!isAlnumCode(c) && tag.charAt(e) !== '-') {
      break;
    }
    e++;
  }
  return tag.slice(p, e).toLowerCase();
}

function isSelfClosing(tag: string): boolean {
  let e = tag.length;
  while (e > 0 && isWsCode(tag.charCodeAt(e - 1))) {
    e--;
  }
  return e >= 2 && tag.charAt(e - 1) === '/';
}

function collectTag(src: string, start: number): TagCollectResult {
  let j = start + 1;
  let quote = '';
  while (j < src.length) {
    const c = src.charAt(j);
    if (quote.length > 0) {
      if (c === quote) {
        quote = '';
      }
    } else if (c === '"' || c === '\'') {
      quote = c;
    } else if (c === '>') {
      break;
    }
    j++;
  }
  if (j >= src.length) {
    return { end: src.length, tag: src.slice(start), closed: false };
  }
  return { end: j + 1, tag: src.slice(start, j), closed: true };
}

function findCloseTag(src: string, from: number, name: string): number {
  const lowerName = name.toLowerCase();
  const pat = '</' + lowerName;
  const n = src.length;
  for (let i = from; i < n; i++) {
    if (src.charAt(i) !== '<') {
      continue;
    }
    if (src.slice(i, i + pat.length).toLowerCase() !== pat) {
      continue;
    }
    const sepPos = i + pat.length;
    if (sepPos >= n) {
      continue;
    }
    const sep = src.charAt(sepPos);
    // 结束标签边界校验：标签名后必须是 '>'、'/' 或空白，避免 </scriptx> 等误判
    if (sep !== '>' && sep !== '/' && !isWsCode(src.charCodeAt(sepPos))) {
      continue;
    }
    const pr = collectTag(src, i);
    if (pr.closed && tagNameOf(pr.tag) === lowerName) {
      return i;
    }
  }
  return -1;
}

function parseAttrValue(tag: string, p: number, a: TagAttr): number {
  const n = tag.length;
  let q = p;
  while (q < n && isWsCode(tag.charCodeAt(q))) {
    q++;
  }
  if (q < n && tag.charAt(q) === '=') {
    q++;
    while (q < n && isWsCode(tag.charCodeAt(q))) {
      q++;
    }
    if (q < n && (tag.charAt(q) === '"' || tag.charAt(q) === '\'')) {
      const quote = tag.charAt(q);
      const vs = q + 1;
      let e = tag.indexOf(quote, vs);
      if (e < 0) {
        e = n;
      }
      a.hasValue = true;
      a.quote = quote;
      a.vs = vs;
      a.ve = e;
      return e < n ? e + 1 : n;
    }
    const vs = q;
    while (q < n && !isWsCode(tag.charCodeAt(q))) {
      q++;
    }
    a.hasValue = true;
    a.quote = '';
    a.vs = vs;
    a.ve = q;
    return q;
  }
  return q;
}

function parseTagAttrs(tag: string): TagAttr[] {
  const attrs: TagAttr[] = [];
  const n = tag.length;
  let p = 1;
  if (p < n && tag.charAt(p) === '/') {
    p++;
  }
  while (p < n && !isWsCode(tag.charCodeAt(p)) && tag.charAt(p) !== '>' && tag.charAt(p) !== '/') {
    p++;
  }
  while (p < n) {
    while (p < n && (isWsCode(tag.charCodeAt(p)) || tag.charAt(p) === '/')) {
      p++;
    }
    if (p >= n) {
      break;
    }
    const as = p;
    while (p < n && !isWsCode(tag.charCodeAt(p)) && tag.charAt(p) !== '=' &&
      tag.charAt(p) !== '>' && tag.charAt(p) !== '/') {
      p++;
    }
    if (p === as) {
      p++;
      continue;
    }
    const a: TagAttr = {
      nameLower: tag.slice(as, p).toLowerCase(),
      hasValue: false,
      quote: '',
      vs: 0,
      ve: 0
    };
    p = parseAttrValue(tag, p, a);
    attrs.push(a);
  }
  return attrs;
}

function skipMaskedUnit(t: string, i: number): number {
  const n = t.length;
  const code = t.charCodeAt(i);
  if (code < 0x80) {
    if (code === 0x26) {
      const el = tryEntity(t, i);
      return el > 0 ? el : 1;
    }
    return 1;
  }
  if (code >= 0xD800 && code <= 0xDBFF && i + 1 < n) {
    const low = t.charCodeAt(i + 1);
    if (low >= 0xDC00 && low <= 0xDFFF) {
      return 2;
    }
  }
  return 1;
}

// 文本内容脱敏：需要掩码的文字（非空白连续段，含实体/多字节字符）统一折叠为一个 '*'，空白/换行/缩进保留
function maskTextAll(t: string): string {
  let out = '';
  let i = 0;
  const n = t.length;
  let inMaskedRun = false;
  while (i < n) {
    const code = t.charCodeAt(i);
    if (code < 0x80 && isWsCode(code)) {
      out += t.charAt(i);
      i++;
      inMaskedRun = false;
      continue;
    }
    i += skipMaskedUnit(t, i);
    if (!inMaskedRun) {
      out += '*';
      inMaskedRun = true;
    }
  }
  return out;
}

function appendOpenTag(tag: string, name: string, parts: string[]): boolean {
  const attrs = parseTagAttrs(tag);
  parts.push('<');
  parts.push(name);
  for (let k = 0; k < attrs.length; k++) {
    const a = attrs[k];
    if (KEEP_ATTRS.indexOf(a.nameLower) < 0) {
      continue;
    }
    parts.push(' ');
    parts.push(a.nameLower);
    if (a.hasValue) {
      const q = a.quote.length > 0 ? a.quote : '"';
      parts.push('=');
      parts.push(q);
      parts.push(tag.slice(a.vs, a.ve));
      parts.push(q);
    }
  }
  const selfClose = isSelfClosing(tag);
  parts.push(selfClose ? '/>' : '>');
  return selfClose;
}

function appendScriptOrStyle(src: string, start: number, name: string, parts: string[]): number {
  const close = findCloseTag(src, start, name);
  if (close < 0) {
    return src.length;
  }
  parts.push('</');
  parts.push(name);
  parts.push('>');
  return collectTag(src, close).end;
}

function appendMaskedLiteralTag(src: string, start: number, name: string, parts: string[]): number {
  const close = findCloseTag(src, start, name);
  const end = close < 0 ? src.length : close;
  parts.push(maskTextAll(src.slice(start, end)));
  if (close < 0) {
    return src.length;
  }
  parts.push('</');
  parts.push(name);
  parts.push('>');
  return collectTag(src, close).end;
}

function handleDoctype(src: string, start: number, parts: string[]): number {
  const n = src.length;
  const pat = '<!doctype';
  const pr = collectTag(src, start);
  if (!pr.closed) {
    // 未闭合的 <! 声明：丢弃到结尾，避免剩余页面内容原样进入上报
    return n;
  }
  const isDoctype = start + pat.length < n &&
    src.slice(start, start + pat.length).toLowerCase() === pat;
  if (!isDoctype) {
    // 仅保留 DOCTYPE，其余 <! 声明（CDATA/ENTITY 等）整体丢弃
    return pr.end;
  }
  const sepPos = start + pat.length;
  const sep = src.charAt(sepPos);
  if (sep !== '>' && sep !== '/' && !isWsCode(src.charCodeAt(sepPos))) {
    return pr.end;
  }
  parts.push(pr.tag);
  parts.push('>');
  return pr.end;
}

function handleTag(src: string, start: number, parts: string[]): number {
  const pr = collectTag(src, start);
  const tag = pr.tag;
  const closing = tag.length > 1 && tag.charAt(1) === '/';
  const name = tagNameOf(tag);
  if (closing) {
    parts.push('</');
    parts.push(name);
    parts.push('>');
    return pr.end;
  }
  const selfClose = appendOpenTag(tag, name, parts);
  if (selfClose) {
    return pr.end;
  }
  if (name === 'script' || name === 'style') {
    return appendScriptOrStyle(src, pr.end, name, parts);
  }
  if (name === 'textarea' || name === 'title') {
    return appendMaskedLiteralTag(src, pr.end, name, parts);
  }
  return pr.end;
}

export function scrubPortalHtmlToSkeleton(src: string): string {
  const parts: string[] = [];
  const n = src.length;
  let i = 0;
  while (i < n) {
    if (src.charAt(i) === '<') {
      if (src.slice(i, i + 4) === '<!--') {
        const close = src.indexOf('-->', i + 4);
        i = close < 0 ? n : close + 3;
        continue;
      }
      if (i + 1 < n && src.charAt(i + 1) === '!') {
        i = handleDoctype(src, i, parts);
        continue;
      }
      if (i + 1 < n && (isAlphaCode(src.charCodeAt(i + 1)) || src.charAt(i + 1) === '/')) {
        i = handleTag(src, i, parts);
        continue;
      }
      parts.push(maskTextAll(src.charAt(i)));
      i++;
      continue;
    }
    let j = i;
    while (j < n && src.charAt(j) !== '<') {
      j++;
    }
    parts.push(maskTextAll(src.slice(i, j)));
    i = j;
  }
  return parts.join('');
}

// 按 UTF-8 字节数截断字符串（保证多字节字符不被截半）
function truncateUtf8(str: string, maxBytes: number): string {
  if (str.length === 0 || maxBytes <= 0) {
    return '';
  }
  let byteLen = 0;
  let end = 0;
  for (let i = 0; i < str.length; i++) {
    const code = str.charCodeAt(i);
    let charBytes = 0;
    if (code <= 0x7f) {
      charBytes = 1;
    } else if (code <= 0x7ff) {
      charBytes = 2;
    } else if (code >= 0xd800 && code <= 0xdbff && i + 1 < str.length) {
      charBytes = 4;
    } else {
      charBytes = 3;
    }
    if (byteLen + charBytes > maxBytes) {
      break;
    }
    byteLen += charBytes;
    if (charBytes === 4) {
      i++;
    }
    end = i + 1;
  }
  return str.slice(0, end);
}

// Portal HTML 上报前处理：骨架化掩码 + 150KB 截断
export function preparePortalHtmlForReport(src: string): string {
  return truncateUtf8(scrubPortalHtmlToSkeleton(src), 150 * 1024);
}
