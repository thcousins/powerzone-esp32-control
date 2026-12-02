// GENERATED FILE - do not edit. Edit web/index.html and run tools/build_page.py
#pragma once

static const char INDEX_HTML[] PROGMEM = R"pzpage(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="mobile-web-app-capable" content="yes">
<meta name="theme-color" content="#111315">
<link rel="manifest" href="manifest.json">
<title>Zone Control</title>
<style>
:root{--bg:#111315;--card:#1b1e21;--card2:#23272b;--line:#2c3137;--text:#e9ecef;--muted:#8a939b;--accent:#4fb3ff;--accent2:#2b7fc0;--danger:#ff5a5a;--ok:#3ccf7a;--warn:#f0b43c;--th:28px}
*{box-sizing:border-box}
[hidden]{display:none!important}
html,body{margin:0;height:100%;background:var(--bg);color:var(--text);font:16px/1.35 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;-webkit-tap-highlight-color:transparent;overscroll-behavior:none}
button,select,input{font:inherit;color:inherit}
#app{display:grid;grid-template-columns:minmax(0,1fr);grid-template-rows:auto auto minmax(0,1fr) auto;grid-template-areas:"head" "inputs" "main" "master";height:100vh;height:100dvh;padding-left:env(safe-area-inset-left);padding-right:env(safe-area-inset-right)}
header{grid-area:head}#inputs{grid-area:inputs}main,.page{grid-area:main}footer.master{grid-area:master}

/* header */
header{flex:none;display:flex;align-items:center;gap:12px;padding:10px 16px;padding-top:max(10px,env(safe-area-inset-top));border-bottom:1px solid var(--line)}
header h1{font-size:20px;margin:0;flex:1;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.pill{font-size:13px;padding:5px 10px;border-radius:999px;background:var(--card);color:var(--muted);display:flex;align-items:center;gap:6px;max-width:50vw;min-width:0}
.pill span:last-child{white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.dot{width:8px;height:8px;border-radius:50%;background:var(--warn);flex:none}
.pill.ok .dot{background:var(--ok)}.pill.bad .dot{background:var(--danger)}
.icon-btn{flex:none;display:grid;place-items:center;width:44px;height:44px;border-radius:10px;background:var(--card);color:var(--text);text-decoration:none;font-size:22px;border:1px solid var(--line)}

/* level meters: -48 dB .. +3 dB; green below -12, yellow to 0, red above */
.meter{position:relative;overflow:hidden;border-radius:3px;--lv:0%;background:linear-gradient(var(--dir,to top),#2ecc71 0 70.6%,#f0c43c 70.6% 94.1%,#ff4d4d 94.1%)}
.meter::after{content:"";position:absolute;inset:0;background:#2a2f35}
.meter.v{width:8px}
.meter.v::after{bottom:var(--lv)}
.meter.h{--dir:to right;height:6px;width:100%}
.mrow .meter{flex:1}
.meter.h::after{left:var(--lv)}
.meter.big{height:14px}
.clip{flex:none;width:9px;height:9px;border-radius:50%;background:#3a4047}
.clip.on{background:var(--danger);box-shadow:0 0 6px var(--danger)}

/* input strip */
.inputs{flex:none;display:flex;flex-wrap:wrap;gap:8px;padding:10px 16px 0}
.chip{display:flex;align-items:center;gap:8px;flex:1 1 150px;max-width:260px;min-width:0;height:44px;padding:6px 10px;border-radius:10px;background:var(--card);border:1px solid var(--line);color:var(--text);text-decoration:none}
.chip:active{background:var(--card2)}
.cname{flex:0 1 auto;max-width:96px;font-size:14px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.cm{flex:1;display:flex;flex-direction:column;gap:3px;min-width:30px}
.cog{flex:none;color:var(--muted);font-size:16px}

/* zones */
main{flex:1;min-height:0;overflow:auto;padding:12px 16px}
#zones{display:grid;grid-template-columns:repeat(var(--n,1),minmax(84px,180px));grid-template-rows:minmax(370px,1fr);justify-content:center;gap:10px;height:100%}
#zones.offline{opacity:.4;pointer-events:none}
.empty{color:var(--muted);text-align:center;padding:40px 0;grid-column:1/-1;align-self:start}
.zone{background:var(--card);border:1px solid var(--line);border-radius:14px;padding:10px 8px;display:flex;flex-direction:column;gap:6px;min-width:0;min-height:0}
.zone h2{font-size:16px;margin:0;text-align:center;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.db{font-variant-numeric:tabular-nums;color:var(--muted);font-size:14px;text-align:center;height:18px}
.step{align-self:center;width:100%;max-width:72px;height:40px;border-radius:10px;border:1px solid var(--line);background:var(--card2);font-size:22px;line-height:1;cursor:pointer;flex:none}
.step:active{background:var(--line)}
.fwrap{flex:1;min-height:50px;display:flex;justify-content:center;gap:10px;margin:calc(var(--th)/2) 0}
.fader{position:relative;width:56px;touch-action:none;cursor:pointer}
.fader::before{content:"";position:absolute;left:50%;top:0;bottom:0;width:8px;margin-left:-4px;border-radius:4px;background:#2f353b}
.fill{position:absolute;left:50%;bottom:0;width:8px;margin-left:-4px;border-radius:4px;background:var(--accent)}
.thumb{position:absolute;left:2px;right:2px;height:var(--th);border-radius:8px;background:#e9ecef;box-shadow:0 2px 6px #0009;color:#1b1e21;display:grid;place-items:center}
.thumb::after{content:"";position:absolute;left:10px;right:10px;top:calc(50% - 1px);height:2px;background:#666}
.thumb span{display:none;font-size:11px;font-weight:700;font-variant-numeric:tabular-nums}
.zone.muted .fill{background:#555}.zone.muted .db{color:var(--danger)}
.zone.locked .fader,.zone.locked .step{opacity:.35;pointer-events:none}
.mute{flex:none;width:100%;height:38px;border-radius:10px;border:1px solid var(--line);background:var(--card2);font-weight:600;cursor:pointer}
.mute.on{background:var(--danger);border-color:var(--danger);color:#fff}
select,input[type=text],input[type=number],input:not([type]){height:44px;border-radius:10px;background:var(--card2);border:1px solid var(--line);padding:0 10px;font-size:15px;min-width:0}
.zone select{flex:none;width:100%;height:40px;padding:0 6px;font-size:14px}
.routes{flex:none;display:flex;flex-direction:column;gap:4px;font-size:12px;color:var(--muted)}
.route{display:flex;flex-direction:column;min-width:0;line-height:1.25}
.route span{white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.route b{color:var(--text);font-weight:600}
.route .rp{font-size:11px}
.rshort{display:none;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}

/* change-all bar */
footer.master{flex:none;border-top:1px solid var(--line);padding:10px 16px calc(10px + env(safe-area-inset-bottom));display:flex;gap:10px;align-items:center;justify-content:center}
footer select{flex:1;max-width:420px}
.btn{display:inline-grid;place-items:center;height:44px;padding:0 18px;border-radius:10px;border:0;background:var(--accent2);color:#fff;font-weight:600;font-size:15px;cursor:pointer;text-decoration:none;white-space:nowrap}
.btn:disabled{opacity:.45;cursor:default}
.btn.ghost{background:var(--card2);border:1px solid var(--line);color:var(--text)}

/* settings and input pages */
.page{flex:1;min-height:0;overflow:auto;padding:16px 16px calc(24px + env(safe-area-inset-bottom))}
.pagein{max-width:760px;margin:0 auto}
.pagehead{display:flex;align-items:center;gap:12px;margin-bottom:16px}
.pagehead h2{margin:0;font-size:22px;min-width:0;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.page h3{margin:24px 0 8px}
.field{margin-bottom:20px}.field>label,.lbl{display:block;margin-bottom:8px;font-weight:600}
.row{display:flex;gap:10px;flex-wrap:wrap;align-items:center}.row input{flex:1;min-width:160px}
.hint{color:var(--muted);font-size:14px;margin:6px 0}
.found{display:flex;flex-direction:column;gap:6px;margin-top:8px}
.dev{text-align:left;padding:10px 12px;border-radius:10px;border:1px solid var(--line);background:var(--card);cursor:pointer}
.dev small{display:block;color:var(--muted)}
.check{display:flex;gap:10px;align-items:center;margin:8px 0}.check input{width:22px;height:22px}
.tablewrap{overflow-x:auto}
.zt{width:100%;border-collapse:collapse}
.zt th,.zt td{text-align:left;padding:6px;border-bottom:1px solid var(--line);vertical-align:middle}
.zt th{color:var(--muted);font-weight:500;font-size:14px}
.zt input:not([type=checkbox]){width:100%}.zt input[type=checkbox]{width:22px;height:22px}
.zt .zc{max-width:110px}
.muted{color:var(--muted)}
.mrow{display:flex;align-items:center;gap:10px;margin-bottom:8px}
.mrow>span:first-child{width:14px;color:var(--muted);font-size:13px}
.scale{position:relative;height:16px;margin:0 19px 0 24px;font-size:11px;color:var(--muted)}
.scale span{position:absolute;transform:translateX(-50%)}
.seg{display:flex;flex-wrap:wrap;gap:6px}
.seg button{height:44px;padding:0 16px;border-radius:10px;border:1px solid var(--line);background:var(--card2);font-weight:600;cursor:pointer}
.seg button.on{background:var(--accent2);border-color:var(--accent2);color:#fff}
.gainrow input[type=range]{flex:1;min-width:140px;height:44px;accent-color:var(--accent)}
.gainrow .step{width:52px}
.gtxt{min-width:72px;text-align:right;font-variant-numeric:tabular-nums;font-weight:600}

.toast{position:fixed;left:50%;bottom:88px;transform:translate(-50%,20px);background:#2a2f34;color:var(--text);padding:10px 16px;border-radius:10px;opacity:0;pointer-events:none;transition:.2s;max-width:calc(100% - 32px);z-index:30;box-shadow:0 4px 16px #0008}
.toast.show{opacity:1;transform:translate(-50%,0)}.toast.bad{background:#5a1f22}

/* portrait phone: ask to rotate */
.rotate{display:none;position:fixed;inset:0;z-index:20;background:var(--bg);flex-direction:column;align-items:center;justify-content:center;gap:20px;text-align:center;padding:24px}
.rotate .phone{width:52px;height:90px;border:4px solid var(--text);border-radius:12px;position:relative;animation:turn 2.6s ease-in-out infinite}
.rotate .phone::after{content:"";position:absolute;left:50%;bottom:5px;width:14px;height:3px;margin-left:-7px;border-radius:2px;background:var(--text)}
.rotate p{margin:0;font-size:18px;max-width:280px}
@keyframes turn{0%,35%{transform:rotate(0)}65%,100%{transform:rotate(-90deg)}}
@media (prefers-reduced-motion:reduce){.rotate .phone{animation:none;transform:rotate(-90deg)}}
@media (orientation:portrait) and (max-width:600px){body[data-view="main"]:not(.portrait-ok) .rotate{display:flex}}

/* compact layout for phones in landscape (short screens) */
@media (max-height:500px){
  :root{--th:22px}
  header{padding:4px 12px;padding-top:max(4px,env(safe-area-inset-top));gap:8px}
  header h1{font-size:15px}
  .pill{font-size:11px;padding:3px 8px}
  .icon-btn{width:32px;height:32px;font-size:17px}
  .inputs{flex-wrap:nowrap;overflow-x:auto;gap:6px;padding:6px 12px 0;scrollbar-width:none}
  .inputs::-webkit-scrollbar{display:none}
  .chip{flex:0 0 auto;width:auto;max-width:none;height:30px;padding:3px 8px;gap:6px;border-radius:8px}
  .cname{font-size:12px;max-width:84px}
  .cm{flex:0 0 32px}
  .cog{font-size:13px}
  main{padding:6px 12px}
  #zones{gap:6px;grid-template-rows:minmax(180px,1fr);grid-template-columns:repeat(var(--n,1),minmax(76px,170px))}
  .zone{padding:5px 4px;gap:4px;border-radius:10px}
  .zone h2{font-size:13px}
  .db,.step{display:none}
  .fwrap{gap:6px;min-height:40px}
  .fader{width:44px}
  .thumb::after{display:none}
  .thumb span{display:block}
  .mute{height:28px;font-size:13px;border-radius:8px}
  .zone select{height:30px;font-size:12px;padding:0 2px;border-radius:8px}
  .routes{font-size:11px}
  .route{display:none}
  .rshort{display:block}
  footer.master{padding:4px 12px calc(4px + env(safe-area-inset-bottom));gap:8px}
  footer select,footer .btn{height:32px;font-size:13px}
  .toast{bottom:48px}
  /* main screen: title bar, input levels and "change all" share one row */
  body[data-view="main"] #app{grid-template-columns:minmax(0,1fr) auto auto;grid-template-rows:auto minmax(0,1fr);grid-template-areas:"inputs master head" "main main main"}
  body[data-view="main"] header{border:0;padding:6px 12px 6px 0;padding-top:max(6px,env(safe-area-inset-top))}
  body[data-view="main"] header h1,body[data-view="main"] #statusText{display:none}
  body[data-view="main"] .pill{padding:6px}
  body[data-view="main"] .inputs{padding:6px 0 6px 12px;align-items:center;padding-top:max(6px,env(safe-area-inset-top))}
  body[data-view="main"] footer.master{border:0;padding:6px 4px;padding-top:max(6px,env(safe-area-inset-top))}
  body[data-view="main"] footer select{flex:none;width:150px}
  body[data-view="main"] main{border-top:1px solid var(--line);padding-bottom:max(6px,env(safe-area-inset-bottom))}
}
</style>
</head>
<body data-view="main">
<div id="app">
  <header>
    <h1 id="title">Zone Control</h1>
    <span id="status" class="pill"><span class="dot"></span><span id="statusText">Starting…</span></span>
    <a href="#settings" id="cog" class="icon-btn" aria-label="Settings">⚙</a>
  </header>

  <div id="inputs" class="inputs" aria-label="Input levels"></div>
  <main id="main"><div id="zones"></div></main>

  <section id="settingsView" class="page" hidden><div class="pagein">
    <div class="pagehead"><a href="#" class="btn ghost">← Back</a><h2>Settings</h2></div>
    <div class="field">
      <label for="ip">Amplifier IP address</label>
      <div class="row"><input id="ip" inputmode="decimal" autocomplete="off" spellcheck="false"><button id="scan" class="btn ghost" type="button">Find amplifiers</button></div>
      <div id="found" class="found"></div>
      <p class="hint">Leave blank to use the first amplifier found automatically.</p>
      <p class="hint" id="apiNote" hidden>Running without the ESP32, so automatic search isn't available and settings are saved in this browser only.</p>
    </div>
    <div class="field">
      <label for="ttl">Screen title</label>
      <input id="ttl" maxlength="40" placeholder="Zone Control" style="width:100%">
    </div>
    <label class="check"><input type="checkbox" id="gen"> Show the noise generator as a source</label>
    <h3>Zones</h3>
    <div class="tablewrap">
      <table class="zt">
        <thead><tr><th>Zone</th><th>Name (saved on amp)</th><th>Show</th><th>Max volume (dB)</th></tr></thead>
        <tbody id="zoneRows"></tbody>
      </table>
    </div>
    <p class="hint">Max volume limits how far each fader can go. Leave it blank to use the amplifier's own zone maximum.</p>
    <p class="hint" id="info"></p>
    <div class="row" style="margin-top:16px"><button id="save" class="btn" type="button">Save</button><a href="#" class="btn ghost">Cancel</a></div>
  </div></section>

  <section id="inputView" class="page" hidden><div class="pagein">
    <div class="pagehead"><a href="#" class="btn ghost">← Back</a><h2 id="inName">Input</h2></div>
    <div class="field">
      <span class="lbl">Level</span>
      <div id="inMeters"></div>
      <div class="scale" id="inScale"></div>
      <p class="hint">Aim for the level to peak in the yellow. Red means the input is too hot: lower the gain or choose a less sensitive setting.</p>
    </div>
    <div class="field" id="sensField">
      <span class="lbl">Sensitivity</span>
      <div class="seg" id="sens" role="group" aria-label="Sensitivity"></div>
      <p class="hint">+14 dBu or +4 dBu for professional equipment, −10 dBV for consumer kit such as TVs, streamers and phones. Mic adds a lot of gain.</p>
    </div>
    <div class="field">
      <label for="inGain">Gain / trim</label>
      <div class="row gainrow">
        <button id="inMinus" class="step" type="button" aria-label="Gain down">−</button>
        <input type="range" id="inGain" step="0.5" min="-15" max="15">
        <button id="inPlus" class="step" type="button" aria-label="Gain up">+</button>
        <span id="inGainTxt" class="gtxt"></span>
        <button id="inZero" class="btn ghost" type="button">0 dB</button>
      </div>
    </div>
    <p class="hint" id="inStereo"></p>
    <p class="hint" id="inUsed"></p>
  </div></section>

  <footer id="master" class="master">
    <select id="allSrc" aria-label="Source for all zones"></select>
    <button id="allBtn" class="btn" type="button">Apply to all</button>
  </footer>
</div>

<div id="rotate" class="rotate">
  <div class="phone" aria-hidden="true"></div>
  <p>Turn your phone sideways to see all the zones.</p>
  <button id="rotateSkip" class="btn ghost" type="button">Continue in portrait</button>
</div>
<div id="toast" class="toast" role="status"></div>

<script>
/* PowerZone Connect zone control
   Talks directly to the amplifier's WebSocket API (ws://<amp>/ws) using the
   line protocol from Sonance's "Open API for Installers":
     +REG value    register data or subscription push
     *COMMAND      command succeeded
     #COMMAND|msg  command failed
   Level meters come from SUBSCRIBE DYN (rate-limited), everything else from
   GET plus SUBSCRIBE REG. */
'use strict';
const LETTERS = 'ABCDEFGH';
const $ = (s, r = document) => r.querySelector(s);
const $$ = (s, r = document) => [...r.querySelectorAll(s)];
const esc = s => String(s ?? '').replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const sleep = ms => new Promise(r => setTimeout(r, ms));
const M_LO = -48, M_HI = 3, DYN_HZ = 10;
const MODES = {OFF: 'Off', '4R': '4 Ω', '8R': '8 Ω', '70V': '70 V', '100V': '100 V', BTL: 'Bridged'};
const SENS = [['14DBU', '+14 dBu'], ['4DBU', '+4 dBu'], ['-10DBV', '−10 dBV'], ['MIC', 'Mic']];

let api = true;   // false when the page is opened without the ESP32 (e.g. as a file on a laptop)
let cfg = {ampIp: '', ui: {}, devices: [], scanning: false};
let ws = null, wsOpen = false, ready = false, gen = 0, retryTimer = null, ampIp = '';
let regs = {}, zones = [], outs = [], inactive = {};
let queue = [], inflight = null;
let meters = {}, disp = {}, clipAt = {}, dynOn = false, meterRAF = 0, lastT = 0;
const drag = {}, lastLocal = {}, pend = {}, tmr = {};
let inId = 0, inDrag = false, inPend = null, inTmr = null, inLast = 0;

/* ---------- settings storage ---------- */
function U() { if (!cfg.ui || typeof cfg.ui !== 'object') cfg.ui = {}; return cfg.ui; }
function Z(z) { const u = U(); u.zones = u.zones || {}; return u.zones[z] = u.zones[z] || {}; }

async function loadCfg() {
  try {
    const r = await fetch('api/config', {cache: 'no-store'});
    if (!r.ok) throw 0;
    cfg = Object.assign(cfg, await r.json()); api = true;
  } catch (e) {
    api = false;
    try { const s = JSON.parse(localStorage.getItem('pzcfg')); if (s) cfg = Object.assign(cfg, s); } catch (_) {}
  }
}
async function refreshDevices() {
  if (!api) return;
  try { const r = await fetch('api/config', {cache: 'no-store'}); const c = await r.json(); cfg.devices = c.devices || []; cfg.scanning = !!c.scanning; } catch (_) {}
}
async function saveCfg() {
  if (api) {
    const body = new URLSearchParams({ampIp: cfg.ampIp || '', ui: JSON.stringify(U())});
    const r = await fetch('api/config', {method: 'POST', body});
    if (!r.ok) throw new Error('Save failed: ' + await r.text());
  } else {
    try { localStorage.setItem('pzcfg', JSON.stringify({ampIp: cfg.ampIp, ui: U()})); } catch (_) {}
  }
}

/* ---------- command queue: one command in flight at a time ---------- */
function cmd(text, key) {
  return new Promise((resolve, reject) => {
    if (key) {   // replace an unsent command for the same control (fader drags)
      const i = queue.findIndex(q => q.key === key);
      if (i >= 0) { queue[i].reject(new Error('superseded')); queue.splice(i, 1); }
    }
    queue.push({text, key, resolve, reject});
    pump();
  });
}
const g = t => cmd(t).then(() => null, e => e);   // resolves to null, or the Error
async function getAll(pattern, ids, one) {         // wildcard GET, falling back to one GET per item
  const e = await g(pattern);
  if (e) for (const id of ids) await g(one(id));
}
function pump() {
  if (inflight || !queue.length || !ws || ws.readyState !== 1) return;
  inflight = queue.shift();
  try { ws.send(inflight.text + '\n'); } catch (e) { finish(e); return; }
  const text = inflight.text;
  inflight.t = setTimeout(() => finish(new Error('No reply to: ' + text)), 4000);
}
function finish(err) {
  const q = inflight; if (!q) return;
  inflight = null; clearTimeout(q.t);
  err ? q.reject(err) : q.resolve();
  pump();
}
function dropQueue() {
  const all = (inflight ? [inflight] : []).concat(queue);
  inflight = null; queue = [];
  all.forEach(q => { clearTimeout(q.t); q.reject(new Error('Disconnected')); });
}

/* ---------- connection ---------- */
function status(text, cls = '') { $('#statusText').textContent = text; $('#status').title = text; $('#status').className = 'pill ' + cls; }

function connect() {
  clearTimeout(retryTimer);
  const my = ++gen;
  if (ws) { ws.onclose = ws.onmessage = ws.onopen = null; try { ws.close(); } catch (_) {} }
  ws = null; wsOpen = false; ready = false; dynOn = false; dropQueue(); resetMeters();
  ampIp = (cfg.ampIp || (cfg.devices && cfg.devices[0] && cfg.devices[0].ip) || '').trim();
  if (!ampIp) { status('No amplifier set', 'bad'); render(); return; }
  status('Connecting to ' + ampIp + '…');
  render();
  let s;
  try { s = new WebSocket('ws://' + ampIp + '/ws'); } catch (e) { status('Invalid address', 'bad'); return; }
  ws = s;
  s.onopen = () => { if (my !== gen) return; wsOpen = true; status('Loading…'); load(my); };
  s.onmessage = ev => { if (my !== gen) return; String(ev.data).split('\n').forEach(l => { l = l.replace(/\r$/, ''); if (l) handleLine(l); }); };
  s.onclose = () => {
    if (my !== gen) return;
    wsOpen = false; ready = false; dynOn = false; dropQueue(); resetMeters();
    status('Disconnected, retrying…', 'bad'); render();
    retryTimer = setTimeout(connect, 3000);
  };
  s.onerror = () => {};
}

function handleLine(l) {
  const c = l[0];
  if (c === '+') {
    const sp = l.indexOf(' ');
    const key = sp < 0 ? l.slice(1) : l.slice(1, sp);
    let v = sp < 0 ? '' : l.slice(sp + 1).trim();
    if (key.indexOf('.DYN.') > 0) {   // live metering: kept out of regs, drawn by the meter loop
      if (key.endsWith('.CLIP')) { if (v === '1') clipAt[key] = performance.now(); }
      else meters[key] = parseFloat(v);
      return;
    }
    if (v.length >= 2 && v[0] === '"' && v[v.length - 1] === '"') v = v.slice(1, -1);
    regs[key] = v;
    if (ready) onReg(key);
  } else if (c === '*') {
    finish();
  } else if (c === '#') {
    const bar = l.indexOf('|');
    const msg = bar >= 0 ? l.slice(bar + 1) : l.slice(1);
    if (inflight && bar >= 0) finish(new Error(msg)); else toast(msg, true);
  }
}

/* Read everything the page needs from the amplifier, then subscribe to changes. */
async function load(my) {
  regs = {}; inactive = {}; zones = []; outs = [];
  for (const r of ['MODEL_NAME', 'FIRMWARE', 'SERIAL']) await g('GET SYSTEM.DEVICE.' + r);
  const err = await g('GET ZONE.COUNT');
  if (my !== gen) return;
  if (err) { status('Amp error: ' + err.message, 'bad'); return; }
  zones = LETTERS.slice(0, Math.min(parseInt(regs['ZONE.COUNT'], 10) || 0, LETTERS.length)).split('');

  await g('GET IN-*.NAME'); await g('GET IN-*.STEREO'); await g('GET MIX-*.NAME');
  const ins = inputIds();
  await getAll('GET IN-*.GAIN', ins, id => `GET IN-${id}.GAIN`);
  await getAll('GET IN-*.SENS', ins.filter(id => id >= 100 && id < 200), id => `GET IN-${id}.SENS`);
  if (my !== gen) return;

  for (const z of zones) {
    for (const r of ['NAME', 'STEREO', 'GAIN', 'GAIN_MIN', 'GAIN_MAX', 'MUTE', 'MUTE_ENABLE', 'PRIMARY_SRC', 'GPIO_VC']) {
      const e = await g(`GET ZONE-${z}.${r}`);
      if (my !== gen) return;
      if (e && /E100|inactive/i.test(e.message)) { inactive[z] = true; break; }
    }
    if (!inactive[z]) await g(`GET ZONE-${z}.SRC-*.ENABLED`);   // if unsupported, every source is treated as allowed
  }

  await g('GET OUT.COUNT');
  outs = Array.from({length: Math.min(parseInt(regs['OUT.COUNT'], 10) || 0, 16)}, (_, i) => i + 1);
  for (const r of ['NAME', 'SRC', 'SRC_CHANNEL', 'OUTPUT_MODE', 'PRESET.NAME', 'PRESET.CUSTOMIZED'])
    await getAll(`GET OUT-*.${r}`, outs, o => `GET OUT-${o}.${r}`);
  if (my !== gen) return;

  await g('SUBSCRIBE REG');
  if (my !== gen) return;
  ready = true;
  status('Connected · ' + (regs['SYSTEM.DEVICE.MODEL_NAME'] || ampIp), 'ok');
  setDyn(!document.hidden);
  render();
}

/* ---------- live meters ---------- */
function setDyn(on) {
  if (!ready) return;
  if (on && !dynOn) { dynOn = true; cmd(`SUBSCRIBE DYN ${DYN_HZ}`).catch(() => { dynOn = false; }); startMeters(); }
  else if (!on && dynOn) { dynOn = false; cmd('UNSUBSCRIBE DYN').catch(() => {}); resetMeters(); }
}
function resetMeters() {
  meters = {}; disp = {}; clipAt = {};
  $$('[data-m]').forEach(el => el.style.setProperty('--lv', '0%'));
  $$('[data-clip]').forEach(el => el.classList.remove('on'));
}
const pct = db => Math.min(100, Math.max(0, (db - M_LO) / (M_HI - M_LO) * 100));
function startMeters() { if (!meterRAF && dynOn) meterRAF = requestAnimationFrame(meterLoop); }
function meterLoop(t) {
  meterRAF = 0;
  const dt = lastT ? Math.min(0.25, (t - lastT) / 1000) : 0;
  lastT = t;
  for (const el of $$('[data-m]')) {
    const k = el.dataset.m, target = meters[k] ?? -144;
    let d = disp[k] ?? -144;
    d = target >= d ? target : Math.max(target, d - 30 * dt);   // instant rise, 30 dB/s fall
    disp[k] = d;
    el.style.setProperty('--lv', pct(d).toFixed(1) + '%');
  }
  for (const el of $$('[data-clip]')) {
    el.classList.toggle('on', el.dataset.clip.split(' ').some(k => t - (clipAt[k] || -1e9) < 1500));
  }
  if (dynOn && !document.hidden) meterRAF = requestAnimationFrame(meterLoop); else lastT = 0;
}

/* ---------- model helpers ---------- */
function isActive(z) {
  if (inactive[z]) return false;
  const i = LETTERS.indexOf(z);
  return !(i % 2 === 1 && regs[`ZONE-${LETTERS[i - 1]}.STEREO`] === '1');   // second zone of a stereo pair
}
const visible = z => isActive(z) && !Z(z).hide;
const zname = z => regs[`ZONE-${z}.NAME`] || 'Zone ' + z;
const locked = z => { const v = regs[`ZONE-${z}.GPIO_VC`]; return v != null && v !== '' && v !== '0'; };
const allowed = (z, id) => regs[`ZONE-${z}.SRC-${id}.ENABLED`] !== '0';
const inName = id => regs[`IN-${id}.NAME`] || 'Input ' + id;

function inputIds() {
  return Object.keys(regs).map(k => k.match(/^IN-(\d+)\.NAME$/)).filter(Boolean).map(m => +m[1]).sort((a, b) => a - b);
}
function primaryInputs() {   // one entry per input, stereo pairs counted once
  return inputIds().filter(id => !(id === 400 && !U().showGen) && !(id % 2 === 1 && regs[`IN-${id - 1}.STEREO`] === '1'));
}
function allSources() {
  const list = primaryInputs().map(id => ({id, name: inName(id)}));
  for (const k in regs) { const m = k.match(/^MIX-(\d+)\.NAME$/); if (m) list.push({id: 499 + +m[1], name: regs[k]}); }
  return list.sort((a, b) => a.id - b.id);
}
function srcName(id) {
  id = +id;
  if (id === 0) return 'None';
  if (id >= 500 && id < 600) return regs[`MIX-${id - 499}.NAME`] || 'Mix ' + (id - 499);
  return inName(id);
}
function zoneOptions(z) {
  const cur = regs[`ZONE-${z}.PRIMARY_SRC`];
  const list = allSources().filter(o => allowed(z, o.id));
  if (cur != null && !list.some(o => String(o.id) === cur)) list.unshift({id: cur, name: srcName(cur)});
  return list.map(o => `<option value="${o.id}">${esc(o.name)}</option>`).join('');
}
function routeHtml(z) {
  const rs = outs.filter(o => regs[`OUT-${o}.SRC`] === z);
  if (!rs.length) return '<div class="route"><span>No output</span></div><div class="rshort">No output</div>';
  const groups = {};   // compact one-liner: outputs grouped by speaker preset
  rs.forEach(o => { const k = regs[`OUT-${o}.PRESET.NAME`] || ''; (groups[k] = groups[k] || []).push(o); });
  const short = Object.entries(groups).map(([pre, os]) => `Out ${os.join('+')}${pre ? ' · ' + pre : ''}`).join(', ');
  return `<div class="rshort" title="${esc(short)}">${esc(short)}</div>` + rs.map(o => {
    const ch = regs[`OUT-${o}.SRC_CHANNEL`], mode = regs[`OUT-${o}.OUTPUT_MODE`];
    const pre = regs[`OUT-${o}.PRESET.NAME`], mod = regs[`OUT-${o}.PRESET.CUSTOMIZED`] === '1';
    const bits = [ch === 'L' || ch === 'R' ? ch : '', MODES[mode] || mode || ''].filter(Boolean).join(' · ');
    const name = regs[`OUT-${o}.NAME`] || 'Output ' + o;
    return `<div class="route" title="${esc(name + (bits ? ' · ' + bits : '') + ' · ' + (pre || 'No speaker preset'))}">
      <span><b>${esc(name)}</b>${bits ? ' · ' + esc(bits) : ''}</span>
      <span class="rp">${pre ? esc(pre) + (mod ? ' (edited)' : '') : 'No speaker preset'}</span></div>`;
  }).join('');
}

/* Fader range and taper: the top half of the fader covers the most-used part of the range. */
function range(z) {
  let lo = parseFloat(regs[`ZONE-${z}.GAIN_MIN`]), hi = parseFloat(regs[`ZONE-${z}.GAIN_MAX`]);
  if (!isFinite(lo)) lo = -80;
  if (!isFinite(hi)) hi = 0;
  const cap = parseFloat(Z(z).cap);
  if (isFinite(cap)) hi = Math.min(hi, cap);
  if (hi <= lo) hi = lo + 1;
  return [lo, hi];
}
const toPos = (db, [lo, hi]) => 1 - Math.sqrt(Math.min(1, Math.max(0, (hi - db) / (hi - lo))));
const toDb = (p, [lo, hi]) => Math.round((hi - (hi - lo) * (1 - p) ** 2) * 2) / 2;

/* ---------- views ---------- */
function view() {
  const h = location.hash;
  if (h === '#settings') return 'settings';
  if (/^#input-\d+$/.test(h)) return 'input';
  return 'main';
}
let renderTimer = null;
function scheduleRender() {
  clearTimeout(renderTimer);
  renderTimer = setTimeout(() => {
    if (Object.values(drag).some(Boolean) || inDrag) return scheduleRender();
    const v = view();
    if (v === 'main') renderMain(); else if (v === 'input') renderInput(); else renderMaster();
  }, 60);
}
function render() {
  const v = view();
  document.body.dataset.view = v;
  const title = U().title || 'Zone Control';
  document.title = title; $('#title').textContent = title;
  $('#main').hidden = $('#inputs').hidden = $('#master').hidden = v !== 'main';
  $('#settingsView').hidden = v !== 'settings';
  $('#inputView').hidden = v !== 'input';
  $('#cog').hidden = v !== 'main';
  if (v === 'settings') renderSettings(); else if (v === 'input') renderInput(); else renderMain();
  startMeters();
}
const card = z => document.querySelector(`.zone[data-z="${z}"]`);

function renderInputs() {
  const box = $('#inputs');
  if (!ready) { box.innerHTML = ''; return; }
  box.innerHTML = primaryInputs().map(id => {
    const ch = regs[`IN-${id}.STEREO`] === '1' ? [id, id + 1] : [id];
    return `<a class="chip" href="#input-${id}" aria-label="Adjust ${esc(inName(id))}">
      <span class="cname">${esc(inName(id))}</span>
      <span class="cm">${ch.map(c => `<span class="meter h" data-m="IN-${c}.DYN.SIGNAL"></span>`).join('')}</span>
      <span class="clip" data-clip="${ch.map(c => `IN-${c}.DYN.CLIP`).join(' ')}"></span>
      <span class="cog" aria-hidden="true">⚙</span></a>`;
  }).join('');
}

function renderMain() {
  const box = $('#zones');
  renderMaster(); renderInputs();
  if (!ready) {
    box.classList.add('offline');
    if (!box.querySelector('.zone')) box.innerHTML = `<p class="empty">${ampIp ? 'Connecting to the amplifier…' : 'No amplifier set. Open settings (⚙) to add one.'}</p>`;
    return;
  }
  box.classList.remove('offline');
  const vis = zones.filter(visible);
  box.style.setProperty('--n', vis.length || 1);
  box.innerHTML = vis.map(z => `
    <section class="zone" data-z="${z}">
      <h2 title="${esc(zname(z))}">${esc(zname(z))}</h2>
      <div class="db"></div>
      <button class="step" data-d="1" type="button" aria-label="${esc(zname(z))} volume up">+</button>
      <div class="fwrap">
        <div class="meter v" data-m="ZONE-${z}.DYN.SIGNAL" aria-hidden="true"></div>
        <div class="fader" role="slider" aria-label="${esc(zname(z))} volume"><div class="fill"></div><div class="thumb"><span></span></div></div>
      </div>
      <button class="step" data-d="-1" type="button" aria-label="${esc(zname(z))} volume down">−</button>
      ${regs[`ZONE-${z}.MUTE_ENABLE`] === '0' ? '' : '<button class="mute" type="button">Mute</button>'}
      <select class="src" aria-label="${esc(zname(z))} source">${zoneOptions(z)}</select>
      <div class="routes">${routeHtml(z)}</div>
    </section>`).join('') || '<p class="empty">No zones to show. Check settings.</p>';
  vis.forEach(z => { bindZone(z); updateZone(z); });
  alignRoutes();
}
function alignRoutes() {   // give every card's output block the same height so the faders line up
  const rs = $$('#zones .routes');
  rs.forEach(r => r.style.minHeight = '');
  const h = Math.max(0, ...rs.map(r => r.offsetHeight));
  rs.forEach(r => r.style.minHeight = h + 'px');
}
window.addEventListener('resize', () => { if (view() === 'main') alignRoutes(); });

function updateZone(z) {
  const el = card(z); if (!el) return;
  const rg = range(z), gv = parseFloat(regs[`ZONE-${z}.GAIN`]);
  const p = isFinite(gv) ? toPos(gv, rg) : 0;
  $('.fill', el).style.height = (p * 100) + '%';
  $('.thumb', el).style.bottom = `calc(${p * 100}% - var(--th) / 2)`;
  $('.thumb span', el).textContent = !isFinite(gv) ? '' : gv <= -80 ? 'Off' : Math.round(gv);
  const muted = regs[`ZONE-${z}.MUTE`] === '1', lk = locked(z);
  el.classList.toggle('muted', muted); el.classList.toggle('locked', lk);
  $('.db', el).textContent = lk ? 'Wall control' : muted ? 'Muted' : !isFinite(gv) ? '–' : gv <= -80 ? 'Off' : gv.toFixed(1) + ' dB';
  $('.fader', el).setAttribute('aria-valuetext', $('.db', el).textContent);
  const mb = $('.mute', el);
  if (mb) { mb.classList.toggle('on', muted); mb.textContent = muted ? 'Unmute' : 'Mute'; }
  const s = $('.src', el), v = regs[`ZONE-${z}.PRIMARY_SRC`];
  if (s && v != null && document.activeElement !== s) {
    if ([...s.options].some(o => o.value === v)) s.value = v; else scheduleRender();
  }
}

function bindZone(z) {
  const el = card(z), f = $('.fader', el);
  const move = e => {
    const r = f.getBoundingClientRect();
    const p = Math.min(1, Math.max(0, 1 - (e.clientY - r.top) / r.height));
    setGain(z, toDb(p, range(z)));
  };
  f.addEventListener('pointerdown', e => { if (locked(z)) return; drag[z] = true; f.setPointerCapture(e.pointerId); move(e); });
  f.addEventListener('pointermove', e => { if (drag[z]) move(e); });
  const end = () => { if (!drag[z]) return; drag[z] = false; flush(z); };
  f.addEventListener('pointerup', end); f.addEventListener('pointercancel', end);
  el.querySelectorAll('.step').forEach(b => b.onclick = () => {
    if (locked(z)) return;
    const rg = range(z);
    let cur = parseFloat(regs[`ZONE-${z}.GAIN`]); if (!isFinite(cur)) cur = rg[0];
    setGain(z, Math.min(cur, rg[1]) + +b.dataset.d, true);
  });
  const mb = $('.mute', el);
  if (mb) mb.onclick = () => {
    const on = regs[`ZONE-${z}.MUTE`] === '1';
    regs[`ZONE-${z}.MUTE`] = on ? '0' : '1'; updateZone(z);
    cmd(`SET ZONE-${z}.MUTE ${on ? 0 : 1}`).catch(e => fail(e, `GET ZONE-${z}.MUTE`));
  };
  $('.src', el).onchange = e => {
    const v = e.target.value;
    regs[`ZONE-${z}.PRIMARY_SRC`] = v;
    cmd(`SET ZONE-${z}.PRIMARY_SRC ${v}`).catch(err => fail(err, `GET ZONE-${z}.PRIMARY_SRC`));
    e.target.blur();
  };
}

/* Volume: update the screen at once, send to the amp at most ~10 times a second. */
function setGain(z, db, now) {
  const [lo, hi] = range(z);
  db = Math.round(Math.min(hi, Math.max(lo, db)) * 2) / 2;
  regs[`ZONE-${z}.GAIN`] = db.toFixed(1);
  lastLocal[z] = Date.now();
  updateZone(z);
  pend[z] = db;
  if (now) return flush(z);
  if (!tmr[z]) tmr[z] = setTimeout(() => flush(z), 100);
}
function flush(z) {
  clearTimeout(tmr[z]); tmr[z] = null;
  if (pend[z] == null) return;
  const db = pend[z]; pend[z] = null; lastLocal[z] = Date.now();
  cmd(`SET ZONE-${z}.GAIN ${db.toFixed(1)}`, 'gain-' + z).catch(e => fail(e, `GET ZONE-${z}.GAIN`));
}

/* A register changed on the amp (this page, another screen, a wall controller or the web UI). */
function onReg(k) {
  const v = view();
  let m = k.match(/^ZONE-([A-H])\.(\w+)/);
  if (m) {
    const z = m[1], r = m[2];
    if (r === 'PRIMARY_SRC' && v === 'input') updateInputView();
    if (['NAME', 'STEREO', 'MUTE_ENABLE', 'GPIO_VC', 'GAIN_MIN', 'GAIN_MAX', 'SRC'].includes(r)) return scheduleRender();
    if (r === 'GAIN' && (drag[z] || Date.now() - (lastLocal[z] || 0) < 800)) { setTimeout(() => { if (!drag[z]) updateZone(z); }, 850); return; }
    return updateZone(z);
  }
  m = k.match(/^IN-(\d+)\.(\w+)$/);
  if (m) {
    if (m[2] === 'NAME' || m[2] === 'STEREO') return scheduleRender();
    if (v === 'input' && +m[1] === inId && !(m[2] === 'GAIN' && Date.now() - inLast < 800)) updateInputView();
    return;
  }
  if (/^(MIX|OUT)-/.test(k)) scheduleRender();
}

function fail(e, refresh) {
  if (e.message === 'superseded') return;
  toast(e.message, true);
  if (refresh) cmd(refresh).catch(() => {});
}

/* ---------- change all zones ---------- */
function renderMaster() {
  const s = $('#allSrc'), cur = s.value;
  const list = ready ? allSources() : [];
  s.innerHTML = '<option value="">Change all zones to…</option>' + list.map(o => `<option value="${o.id}">${esc(o.name)}</option>`).join('');
  if (list.some(o => String(o.id) === cur)) s.value = cur;
  $('#allBtn').disabled = !ready; s.disabled = !ready;
}
$('#allBtn').onclick = async () => {
  const v = $('#allSrc').value;
  if (!v) return toast('Pick a source first');
  let done = 0; const skipped = [];
  await Promise.all(zones.filter(visible).map(z => {
    if (!allowed(z, +v)) { skipped.push(zname(z)); return null; }
    regs[`ZONE-${z}.PRIMARY_SRC`] = v; updateZone(z);
    return cmd(`SET ZONE-${z}.PRIMARY_SRC ${v}`).then(
      () => { done++; },
      () => { skipped.push(zname(z)); cmd(`GET ZONE-${z}.PRIMARY_SRC`).catch(() => {}); });
  }));
  toast(`${done} zone${done === 1 ? '' : 's'} changed to ${srcName(v)}` + (skipped.length ? ` · skipped: ${skipped.join(', ')}` : ''), skipped.length > 0);
  $('#allSrc').value = '';
};

/* ---------- input page ---------- */
$('#sens').innerHTML = SENS.map(([v, t]) => `<button type="button" data-v="${v}">${t}</button>`).join('');
$('#inScale').innerHTML = [-48, -36, -24, -12, -6, 0, 3].map(d => `<span style="left:${pct(d)}%">${d > 0 ? '+' + d : d}</span>`).join('');

function renderInput() {
  inId = +location.hash.slice(7);
  if (!ready) { $('#inName').textContent = 'Connecting…'; $('#inMeters').innerHTML = ''; return; }
  if (regs[`IN-${inId}.NAME`] == null) { location.hash = ''; return; }
  const st = regs[`IN-${inId}.STEREO`] === '1';
  $('#inName').textContent = inName(inId);
  $('#inMeters').innerHTML = (st ? [[inId, 'L'], [inId + 1, 'R']] : [[inId, '']]).map(([c, l]) =>
    `<div class="mrow"><span>${l}</span><div class="meter h big" data-m="IN-${c}.DYN.SIGNAL"></div><span class="clip" data-clip="IN-${c}.DYN.CLIP"></span></div>`).join('');
  $('#sensField').hidden = regs[`IN-${inId}.SENS`] == null;
  const r = $('#inGain');
  r.min = inId === 400 ? -48 : -15; r.max = inId === 400 ? 0 : 15;
  $('#inStereo').textContent = st ? 'Stereo input: left and right are adjusted together.' : '';
  updateInputView();
  startMeters();
}
function updateInputView() {
  if (view() !== 'input' || !ready) return;
  const s = regs[`IN-${inId}.SENS`];
  $$('#sens button').forEach(b => b.classList.toggle('on', b.dataset.v === s));
  const gv = parseFloat(regs[`IN-${inId}.GAIN`]);
  if (!inDrag && isFinite(gv)) $('#inGain').value = gv;
  $('#inGainTxt').textContent = isFinite(gv) ? (gv > 0 ? '+' : '') + gv.toFixed(1) + ' dB' : '–';
  const used = zones.filter(isActive).filter(z => +regs[`ZONE-${z}.PRIMARY_SRC`] === inId).map(zname);
  $('#inUsed').textContent = used.length ? 'Playing in: ' + used.join(', ') : 'Not selected in any zone right now.';
}
function setInGain(v, now) {
  const r = $('#inGain');
  v = Math.round(Math.min(+r.max, Math.max(+r.min, v)) * 2) / 2;
  regs[`IN-${inId}.GAIN`] = v.toFixed(1);
  inLast = Date.now();
  updateInputView();
  inPend = {id: inId, v};
  if (now) return flushIn();
  if (!inTmr) inTmr = setTimeout(flushIn, 100);
}
function flushIn() {
  clearTimeout(inTmr); inTmr = null;
  if (!inPend) return;
  const {id, v} = inPend; inPend = null; inLast = Date.now();
  cmd(`SET IN-${id}.GAIN ${v.toFixed(1)}`, 'ingain-' + id).catch(e => fail(e, `GET IN-${id}.GAIN`));
}
$('#sens').onclick = e => {
  const b = e.target.closest('button'); if (!b) return;
  const v = b.dataset.v, k = `IN-${inId}.SENS`;
  if (v === regs[k]) return;
  if (v === 'MIC' && !confirm('Mic sensitivity adds a lot of gain and can be very loud with a line-level source. Switch to Mic?')) return;
  regs[k] = v; updateInputView();
  cmd(`SET ${k} ${v}`).catch(err => fail(err, `GET ${k}`));
};
(() => {
  const r = $('#inGain');
  r.addEventListener('pointerdown', () => { inDrag = true; });
  ['pointerup', 'pointercancel', 'change'].forEach(ev => r.addEventListener(ev, () => { inDrag = false; flushIn(); }));
  r.addEventListener('input', () => setInGain(+r.value));
  $('#inMinus').onclick = () => setInGain((parseFloat(regs[`IN-${inId}.GAIN`]) || 0) - 0.5, true);
  $('#inPlus').onclick = () => setInGain((parseFloat(regs[`IN-${inId}.GAIN`]) || 0) + 0.5, true);
  $('#inZero').onclick = () => setInGain(0, true);
})();

/* ---------- settings ---------- */
function renderSettings() {
  const d = cfg.devices || [];
  $('#ip').value = cfg.ampIp || '';
  $('#ip').placeholder = d[0] ? 'Automatic: ' + d[0].ip : 'e.g. 192.168.1.50';
  $('#ttl').value = U().title || '';
  $('#gen').checked = !!U().showGen;
  $('#scan').hidden = !api; $('#apiNote').hidden = api;
  renderFound(); renderSettingsZones();
}
function renderSettingsZones() {
  $('#zoneRows').innerHTML = zones.map(z => {
    const act = isActive(z), c = Z(z);
    return `<tr data-z="${z}">
      <td>${z}</td>
      <td><input class="zn" maxlength="32" value="${esc(regs[`ZONE-${z}.NAME`] || '')}" ${act && ready ? '' : 'disabled'}></td>
      <td>${act ? `<input type="checkbox" class="zs" ${c.hide ? '' : 'checked'}>` : '–'}</td>
      <td>${act ? `<input class="zc" type="number" step="1" min="-80" max="0" placeholder="${esc(regs[`ZONE-${z}.GAIN_MAX`] ?? '0')}" value="${esc(c.cap ?? '')}">` : '<span class="muted">Stereo pair</span>'}</td>
    </tr>`;
  }).join('') || `<tr><td colspan="4" class="muted">${ready ? 'This amplifier reported no zones.' : 'Connect to an amplifier to see its zones.'}</td></tr>`;
  $('#info').textContent = ready
    ? [regs['SYSTEM.DEVICE.MODEL_NAME'], 'firmware ' + (regs['SYSTEM.DEVICE.FIRMWARE'] || '?'), 'serial ' + (regs['SYSTEM.DEVICE.SERIAL'] || '?'), zones.length + ' zones', outs.length + ' outputs'].filter(Boolean).join(' · ')
    : 'Not connected to an amplifier.';
}
function renderFound() {
  const f = $('#found');
  if (!api) { f.innerHTML = ''; return; }
  const d = cfg.devices || [];
  f.innerHTML = cfg.scanning ? '<span class="muted">Searching…</span>'
    : d.length ? d.map(x => `<button class="dev" type="button" data-ip="${esc(x.ip)}">${esc(x.ip)} · ${esc(x.model || 'Amplifier')}<small>${esc(x.host || '')}</small></button>`).join('')
    : '<span class="muted">No amplifiers found yet.</span>';
  f.querySelectorAll('.dev').forEach(b => b.onclick = () => { $('#ip').value = b.dataset.ip; });
}
$('#scan').onclick = async () => {
  cfg.scanning = true; renderFound();
  try {
    await fetch('api/scan', {method: 'POST'});
    for (let i = 0; i < 15; i++) { await sleep(1000); await refreshDevices(); if (!cfg.scanning) break; }
  } catch (_) {}
  cfg.scanning = false; renderFound();
};
$('#save').onclick = async () => {
  const oldIp = cfg.ampIp || '';
  cfg.ampIp = $('#ip').value.trim();
  const u = U(); u.title = $('#ttl').value.trim(); u.showGen = $('#gen').checked;
  const renames = [];
  $$('#zoneRows tr[data-z]').forEach(tr => {
    const z = tr.dataset.z, c = Z(z);
    const show = $('.zs', tr); if (show) c.hide = !show.checked;
    const capEl = $('.zc', tr);
    if (capEl) { const v = capEl.value.trim(); if (v === '' || !isFinite(parseFloat(v))) delete c.cap; else c.cap = Math.max(-80, Math.min(0, parseFloat(v))); }
    const nEl = $('.zn', tr), n = nEl.value.replace(/"/g, '').trim().slice(0, 32);
    if (!nEl.disabled && n && n !== regs[`ZONE-${z}.NAME`]) renames.push([z, n]);
  });
  try { await saveCfg(); } catch (e) { return toast(e.message, true); }
  renames.forEach(([z, n]) => cmd(`SET ZONE-${z}.NAME "${n}"`).then(() => { regs[`ZONE-${z}.NAME`] = n; scheduleRender(); }, e => fail(e)));
  toast('Settings saved');
  location.hash = '';
  if (cfg.ampIp !== oldIp || !wsOpen) connect(); else render();
};

/* ---------- misc ---------- */
let toastTimer;
function toast(msg, bad) {
  const t = $('#toast');
  t.textContent = msg; t.className = 'toast show' + (bad ? ' bad' : '');
  clearTimeout(toastTimer); toastTimer = setTimeout(() => t.className = 'toast', bad ? 5000 : 2500);
}
$('#rotateSkip').onclick = () => {
  document.body.classList.add('portrait-ok');
  try { sessionStorage.setItem('portraitOk', '1'); } catch (_) {}
};
try { if (sessionStorage.getItem('portraitOk')) document.body.classList.add('portrait-ok'); } catch (_) {}
window.addEventListener('hashchange', render);
document.addEventListener('visibilitychange', () => {
  if (document.hidden) setDyn(false);          // stop meter traffic while the screen is off
  else if (!wsOpen) connect();
  else setDyn(true);
});

(async () => {
  await loadCfg();
  if (api && !cfg.ampIp && !(cfg.devices || []).length) {   // nothing known yet: give the ESP32 a moment to search
    status('Searching for amplifiers…');
    try { await fetch('api/scan', {method: 'POST'}); } catch (_) {}
    for (let i = 0; i < 6; i++) { await sleep(1000); await refreshDevices(); if (!cfg.scanning) break; }
  }
  if (!cfg.ampIp && !(cfg.devices || []).length) location.hash = '#settings';
  render();
  connect();
})();
</script>
</body>
</html>
)pzpage";
