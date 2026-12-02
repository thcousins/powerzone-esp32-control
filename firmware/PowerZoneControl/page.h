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
:root{--bg:#111315;--card:#1b1e21;--card2:#23272b;--line:#2c3137;--text:#e9ecef;--muted:#8a939b;--faint:#4d555d;--accent:#4fb3ff;--accent2:#2b7fc0;--master:#a99bff;--danger:#ff5a5a;--ok:#3ccf7a;--warn:#f0b43c;--th:30px}
*{box-sizing:border-box}
[hidden]{display:none!important}
html,body{margin:0;height:100%;background:var(--bg);color:var(--text);font:16px/1.35 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;-webkit-tap-highlight-color:transparent;overscroll-behavior:none}
button,select,input{font:inherit;color:inherit}
#app{display:grid;grid-template-columns:minmax(0,1fr);grid-template-rows:auto minmax(0,1fr) auto;grid-template-areas:"head" "main" "inputs";position:fixed;inset:0;padding-left:env(safe-area-inset-left);padding-right:env(safe-area-inset-right)}
header{grid-area:head}main,.page{grid-area:main}#inputs{grid-area:inputs}

/* header */
header{display:flex;align-items:center;gap:10px;padding:10px 16px;padding-top:max(10px,env(safe-area-inset-top));border-bottom:1px solid var(--line)}
header h1{font-size:20px;margin:0;flex:1;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.pill{font-size:13px;padding:5px 10px;border-radius:999px;background:var(--card);color:var(--muted);display:flex;align-items:center;gap:6px;max-width:46vw;min-width:0}
.pill span:last-child{white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.dot{width:8px;height:8px;border-radius:50%;background:var(--warn);flex:none}
.pill.ok .dot{background:var(--ok)}.pill.bad .dot{background:var(--danger)}
.icon-btn{flex:none;display:grid;place-items:center;width:44px;height:44px;border-radius:10px;background:var(--card);color:var(--text);text-decoration:none;font-size:22px;border:1px solid var(--line);cursor:pointer;padding:0}
.icon-btn svg{width:22px;height:22px}

/* hold-to-activate buttons: a fill sweeps across while held */
.hold{position:relative;overflow:hidden;-webkit-user-select:none;user-select:none;-webkit-touch-callout:none;touch-action:manipulation}
.hold::before{content:"";position:absolute;inset:0;background:rgba(255,255,255,.22);transform:scaleX(0);transform-origin:left;pointer-events:none}
.hold.pressing::before{transform:scaleX(1);transition:transform .5s linear}
.hold.done{animation:flash .3s}
@keyframes flash{50%{filter:brightness(1.6)}}

/* level meters: -48 dB .. +3 dB; green below -12, yellow to 0, red above */
.meter{position:relative;overflow:hidden;border-radius:4px;--lv:0%;background:linear-gradient(var(--dir,to top),#2ecc71 0 70.6%,#f0c43c 70.6% 94.1%,#ff4d4d 94.1%)}
.meter::after{content:"";position:absolute;inset:0;background:#2a2f35}
.meter.v::after{bottom:var(--lv)}
.meter.h{--dir:to right;height:6px;width:100%}
.meter.h::after{left:var(--lv)}
.meter.big{height:14px}
.mrow .meter{flex:1}
.clip{flex:none;width:9px;height:9px;border-radius:50%;background:#3a4047}
.clip.on{background:var(--danger);box-shadow:0 0 6px var(--danger)}

/* zones */
main{overflow:auto;padding:12px 16px;scroll-padding-left:16px}
#zones{display:grid;grid-template-columns:repeat(var(--n,1),minmax(84px,240px));grid-template-rows:minmax(300px,1fr);justify-content:center;gap:10px;height:100%}
#zones.offline,.inputs.offline{opacity:.4;pointer-events:none}
.empty{color:var(--muted);text-align:center;padding:40px 16px;grid-column:1/-1;align-self:start;max-width:420px;margin:0 auto}
.zone{background:var(--card);border:1px solid var(--line);border-radius:14px;padding:10px 8px;display:flex;flex-direction:column;gap:6px;min-width:0;min-height:0}
.zone h2{font-size:16px;margin:0;text-align:center;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.db{font-variant-numeric:tabular-nums;color:var(--muted);font-size:14px;text-align:center;height:18px}
.fwrap{flex:1;min-height:50px;display:flex;justify-content:center;gap:4px;margin:calc(var(--th)/2) 0}
.vroute{display:flex;gap:3px;writing-mode:vertical-rl;transform:rotate(180deg);font-size:10px;line-height:1.4;letter-spacing:.06em;text-transform:uppercase;color:var(--faint);overflow:hidden;padding:0 2px}
.vroute span{display:block;white-space:nowrap}
.fader{position:relative;width:76px;flex:none;touch-action:none;cursor:pointer;--tw:40px}
.fader .meter{position:absolute;left:50%;top:0;bottom:0;width:10px;margin-left:-5px}
.mk{position:absolute;left:calc(50% + var(--tw) / 2 + 6px);transform:translateY(50%);font-size:9px;line-height:1;color:#5d656d;font-variant-numeric:tabular-nums;pointer-events:none}
.mk::before{content:"";position:absolute;left:-6px;top:50%;width:4px;height:1px;background:#4d555d}
.thumb{position:absolute;left:calc(50% - var(--tw) / 2);width:var(--tw);height:var(--th);border-radius:8px;background:rgba(233,236,239,.32);border:1px solid rgba(255,255,255,.45);box-shadow:0 2px 8px #0007;color:#1b1e21;display:grid;place-items:center;transition:background .25s,border-color .25s;pointer-events:none}
.thumb::after{content:"";position:absolute;left:6px;right:6px;top:calc(50% - 1px);height:2px;background:rgba(255,255,255,.8)}
.fader.active .thumb{background:#e9ecef;border-color:#fff}
.fader.active .thumb::after{background:#666}
.thumb span{display:none;position:relative;z-index:1;font-size:11px;font-weight:700;font-variant-numeric:tabular-nums}
.zone.muted .db{color:var(--danger)}
.zone.muted .fader .meter{opacity:.35}
.zone.locked .fader{opacity:.35;pointer-events:none}
.mute{flex:none;width:100%;height:38px;border-radius:10px;border:1px solid var(--line);background:var(--card2);font-weight:600;cursor:pointer}
.mute.on{background:var(--danger);border-color:var(--danger);color:#fff}
.mute-ph{flex:none;height:38px}
.srcbtn{flex:none;position:relative;display:grid;place-items:center;height:40px;padding:0 16px;border-radius:10px;border:1px solid var(--line);background:var(--card2);font-size:14px;text-align:center;cursor:pointer;min-width:0}
.srcbtn::after{content:"";position:absolute;right:8px;top:50%;width:6px;height:6px;margin-top:-5px;border-right:2px solid var(--muted);border-bottom:2px solid var(--muted);transform:rotate(45deg);pointer-events:none}
.srclbl{max-width:100%;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.srcbtn select{position:absolute;inset:0;width:100%;height:100%;opacity:0;font-size:16px;cursor:pointer}
/* master */
.zone.master{background:#1c1b26;border-color:#3a3560}
.zone.master h2,.zone.master .db{color:var(--master)}
.zone.master .vroute{color:#5d5788}
.zone.master .thumb{border-color:rgba(169,155,255,.7);background:rgba(169,155,255,.28)}
.zone.master .thumb::after{background:var(--master)}
.zone.master .fader.active .thumb{background:#cfc6ff;border-color:#e6e1ff}
.zone.master .fader.active .thumb::after{background:#4a3fa0}
.allbtn{font-size:12px;line-height:1.15;color:var(--master);border-color:#3a3560;background:#23213a;padding:0 14px 0 8px}
.allbtn::after{border-color:var(--master)}
.lshort{display:none}

/* input strip (bottom) */
.inputs{display:flex;flex-wrap:wrap;gap:8px;padding:10px 16px calc(10px + env(safe-area-inset-bottom));border-top:1px solid var(--line)}
.inputs:empty{display:none}
.chip{display:flex;align-items:center;gap:8px;flex:1 1 160px;min-width:0;height:44px;padding:6px 10px;border-radius:10px;background:var(--card);border:1px solid var(--line);color:var(--text);text-decoration:none}
.chip:active{background:var(--card2)}
.cname{flex:0 1 auto;max-width:50%;font-size:14px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.cm{flex:1;display:flex;flex-direction:column;gap:3px;min-width:30px}
.cog{flex:none;color:var(--muted);font-size:15px}

.btn{display:inline-grid;place-items:center;height:44px;padding:0 18px;border-radius:10px;border:0;background:var(--accent2);color:#fff;font-weight:600;font-size:15px;cursor:pointer;text-decoration:none;white-space:nowrap}
.btn:disabled{opacity:.45;cursor:default}
.btn.ghost{background:var(--card2);border:1px solid var(--line);color:var(--text)}
select,input[type=text],input[type=number],input:not([type]){height:44px;border-radius:10px;background:var(--card2);border:1px solid var(--line);padding:0 10px;font-size:15px;min-width:0}

/* settings and input pages */
.page{overflow:auto;padding:16px 16px calc(24px + env(safe-area-inset-bottom))}
.pagein{max-width:760px;margin:0 auto}
.pagehead{display:flex;align-items:center;gap:12px;margin-bottom:16px}
.pagehead h2{margin:0;font-size:22px;min-width:0;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.page h3{margin:28px 0 8px}
.field{margin-bottom:20px}.field>label,.lbl{display:block;margin-bottom:8px;font-weight:600}
.row{display:flex;gap:10px;flex-wrap:wrap;align-items:center}.row input{flex:1;min-width:160px}
.hint{color:var(--muted);font-size:14px;margin:6px 0}
.found{display:flex;flex-direction:column;gap:6px;margin-top:8px}
.dev{text-align:left;padding:10px 12px;border-radius:10px;border:1px solid var(--line);background:var(--card);cursor:pointer}
.dev small{display:block;color:var(--muted)}
.tablewrap{overflow-x:auto}
.zt{width:100%;border-collapse:collapse}
.zt th,.zt td{text-align:left;padding:6px;border-bottom:1px solid var(--line);vertical-align:middle}
.zt th{color:var(--muted);font-weight:500;font-size:14px}
.zt input:not([type=checkbox]){width:100%}.zt input[type=checkbox]{width:22px;height:22px}
.zt .zc{max-width:110px}
.zt select{width:100%}
.muted{color:var(--muted)}
.mrow{display:flex;align-items:center;gap:10px;margin-bottom:8px}
.mrow>span:first-child{width:14px;color:var(--muted);font-size:13px}
.scale{position:relative;height:16px;margin:0 19px 0 24px;font-size:11px;color:var(--muted)}
.scale span{position:absolute;transform:translateX(-50%)}
.seg{display:flex;flex-wrap:wrap;gap:6px}
.seg button{height:44px;padding:0 16px;border-radius:10px;border:1px solid var(--line);background:var(--card2);font-weight:600;cursor:pointer}
.seg button.on{background:var(--accent2);border-color:var(--accent2);color:#fff}
.gainrow input[type=range]{flex:1;min-width:140px;height:44px;accent-color:var(--accent)}
.gainrow .sbtn{width:52px;height:44px;border-radius:10px;border:1px solid var(--line);background:var(--card2);font-size:22px;cursor:pointer}
.gtxt{min-width:72px;text-align:right;font-variant-numeric:tabular-nums;font-weight:600}

/* change-all popup */
.modal{position:fixed;inset:0;z-index:25;background:#000a;display:grid;place-items:center;padding:16px}
.sheet{width:min(440px,100%);max-height:100%;overflow:auto;background:var(--card);border:1px solid var(--line);border-radius:16px;padding:18px}
.sheet h2{margin:0 0 12px;font-size:19px}
.mlist{display:grid;grid-template-columns:repeat(auto-fill,minmax(150px,1fr));gap:8px;margin-bottom:10px}
.mlist button{height:48px;border-radius:10px;border:1px solid var(--line);background:var(--card2);font-weight:600;cursor:pointer;padding:0 10px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.mlist button.on{background:var(--accent2);border-color:var(--accent2);color:#fff}
.sheet .row{justify-content:flex-end;margin-top:12px}
#mOk{background:#6f5fe0;color:#fff;min-width:170px}

.banner{position:fixed;left:50%;top:calc(70px + env(safe-area-inset-top));transform:translateX(-50%);z-index:15;background:#3d3112;color:#ffd98a;border:1px solid #6b5420;padding:8px 14px;border-radius:10px;font-size:14px;max-width:calc(100% - 32px);text-align:center;box-shadow:0 4px 16px #0008}
.toast{position:fixed;left:50%;bottom:90px;transform:translate(-50%,20px);background:#2a2f34;color:var(--text);padding:10px 16px;border-radius:10px;opacity:0;pointer-events:none;transition:.2s;max-width:calc(100% - 32px);z-index:30;box-shadow:0 4px 16px #0008}
.toast.show{opacity:1;transform:translate(-50%,0)}.toast.bad{background:#5a1f22}

/* iPad in portrait: ask to rotate */
.rotate{display:none;position:fixed;inset:0;z-index:20;background:var(--bg);flex-direction:column;align-items:center;justify-content:center;gap:20px;text-align:center;padding:24px}
.rotate .tab{width:84px;height:112px;border:4px solid var(--text);border-radius:12px;animation:turn 2.6s ease-in-out infinite}
.rotate p{margin:0;font-size:18px;max-width:320px}
@keyframes turn{0%,35%{transform:rotate(0)}65%,100%{transform:rotate(-90deg)}}
@media (prefers-reduced-motion:reduce){.rotate .tab{animation:none;transform:rotate(-90deg)}}
@media (orientation:portrait) and (min-width:700px) and (max-width:1100px) and (hover:none) and (pointer:coarse){body[data-view="main"]:not(.portrait-ok) .rotate{display:flex}}

/* phones in portrait: swipe sideways through the faders */
@media (max-width:600px) and (orientation:portrait){
  main{scroll-snap-type:x mandatory}
  #zones{grid-template-columns:repeat(var(--n,1),minmax(calc((100vw - 52px) / 3.3),1fr));justify-content:stretch}
  .zone{scroll-snap-align:start}
  header h1{font-size:17px}
  #statusText{display:none}
  .pill{padding:6px}
  .lfull{display:none}.lshort{display:inline}
  .srcbtn{padding:0 15px 0 6px;font-size:13px}
  .allbtn{padding:0 13px 0 3px;font-size:12px}
}

/* phones in landscape (short screens): compact layout */
@media (max-height:500px){
  :root{--th:22px}
  header{padding:4px 12px;padding-top:max(4px,env(safe-area-inset-top));gap:8px}
  header h1{font-size:15px}
  .pill{font-size:11px;padding:3px 8px}
  .icon-btn{width:34px;height:34px;font-size:17px}
  .icon-btn svg{width:18px;height:18px}
  main{padding:6px 12px}
  #zones{gap:6px;grid-template-rows:minmax(180px,1fr);grid-template-columns:repeat(var(--n,1),minmax(76px,1fr));justify-content:stretch}
  .zone{padding:5px 4px;gap:4px;border-radius:10px}
  .zone h2{font-size:13px}
  .db{display:none}
  .fader{width:58px;--tw:32px}
  .thumb::after{display:none}
  .thumb span{display:block}
  .mk{font-size:8px;left:calc(50% + var(--tw) / 2 + 3px)}
  .mk::before{display:none}
  .vroute{font-size:8.5px;gap:2px}
  .mute,.mute-ph{height:28px;font-size:13px;border-radius:8px}
  .srcbtn{height:30px;font-size:12px;border-radius:8px;padding:0 16px}
  .srcbtn::after{right:6px;width:5px;height:5px}
  .allbtn{font-size:11px;padding:0 13px 0 3px}
  .lfull{display:none}.lshort{display:inline}
  .banner{top:8px}
  .toast{bottom:52px}
  /* main screen: inputs, status, power and settings share one bottom row */
  body[data-view="main"] #app{grid-template-columns:minmax(0,1fr) auto;grid-template-rows:minmax(0,1fr) auto;grid-template-areas:"main main" "inputs head"}
  body[data-view="main"] header{border:0;border-top:1px solid var(--line);padding:5px 12px calc(5px + env(safe-area-inset-bottom)) 6px}
  body[data-view="main"] header h1,body[data-view="main"] #statusText{display:none}
  body[data-view="main"] .pill{padding:6px}
  body[data-view="main"] .inputs{flex-wrap:nowrap;overflow-x:auto;gap:6px;padding:5px 0 calc(5px + env(safe-area-inset-bottom)) 12px;scrollbar-width:none}
  .inputs::-webkit-scrollbar{display:none}
  body[data-view="main"] .chip{flex:0 0 auto;height:34px;padding:3px 8px;gap:6px;border-radius:8px}
  body[data-view="main"] .cname{font-size:12px;max-width:90px}
  body[data-view="main"] .cm{flex:0 0 32px}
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

    <h3>Zones</h3>
    <div class="tablewrap"><table class="zt">
      <thead><tr><th>Zone</th><th>Name (saved on amp)</th><th>Show</th><th>Max volume (dB)</th></tr></thead>
      <tbody id="zoneRows"></tbody>
    </table></div>
    <p class="hint">Max volume limits how far each fader can go. Leave it blank to use the amplifier's own zone maximum.</p>

    <h3>Inputs</h3>
    <div class="tablewrap"><table class="zt">
      <thead><tr><th>Input</th><th>Show</th></tr></thead>
      <tbody id="inRows"></tbody>
    </table></div>
    <p class="hint">Hidden inputs are left out of the level strip and the source lists.</p>

    <h3>Power (saved on amp)</h3>
    <div class="tablewrap"><table class="zt">
      <tbody>
        <tr><td>Auto on</td><td><select id="pMode"></select></td></tr>
        <tr><td>Standby after no signal</td><td><select id="pStandby"></select></td></tr>
        <tr><td>Mute after no signal</td><td><select id="pMute"></select></td></tr>
      </tbody>
    </table></div>
    <p class="hint"><strong>Recommended: Audio</strong> (wakes when music starts) or <strong>Network only</strong>. Avoid the <strong>Eco</strong> modes: they switch the network off in standby, so this page can't reach the amplifier until it wakes by itself.</p>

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
        <button id="inMinus" class="sbtn" type="button" aria-label="Gain down">−</button>
        <input type="range" id="inGain" step="0.5" min="-15" max="15">
        <button id="inPlus" class="sbtn" type="button" aria-label="Gain up">+</button>
        <span id="inGainTxt" class="gtxt"></span>
        <button id="inZero" class="btn ghost" type="button">0 dB</button>
      </div>
    </div>
    <p class="hint" id="inStereo"></p>
    <p class="hint" id="inUsed"></p>
  </div></section>

  <div id="inputs" class="inputs" aria-label="Inputs"></div>
</div>

<div id="modal" class="modal" hidden>
  <div class="sheet" role="dialog" aria-modal="true" aria-labelledby="mTitle">
    <h2 id="mTitle">Change input for all zones</h2>
    <div id="mList" class="mlist"></div>
    <p class="hint" id="mNote"></p>
    <div class="row"><button id="mCancel" class="btn ghost" type="button">Cancel</button><button id="mOk" class="btn hold" type="button" disabled>Hold to confirm</button></div>
  </div>
</div>
<div id="banner" class="banner" role="status" hidden></div>
<div id="rotate" class="rotate">
  <div class="tab" aria-hidden="true"></div>
  <p>Turn your iPad sideways to see all the zones.</p>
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
   GET plus SUBSCRIBE REG. The master fader's state is kept on the amplifier in
   SETUP.SYSTEM.CUSTOM1 so every screen shares it. */
'use strict';
const LETTERS = 'ABCDEFGH';
const $ = (s, r = document) => r.querySelector(s);
const $$ = (s, r = document) => [...r.querySelectorAll(s)];
const esc = s => String(s ?? '').replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const sleep = ms => new Promise(r => setTimeout(r, ms));
const clamp = (v, lo, hi) => Math.min(hi, Math.max(lo, v));
const M_LO = -48, M_HI = 3, DYN_HZ = 10, HOLD_MS = 500;
const MODES = {OFF: 'Off', '4R': '4 Ω', '8R': '8 Ω', '70V': '70 V', '100V': '100 V', BTL: 'Bridged'};
const SENS = [['14DBU', '+14 dBu'], ['4DBU', '+4 dBu'], ['-10DBV', '−10 dBV'], ['MIC', 'Mic']];
const POWER_MODES = [
  ['AUDIO_ECO', 'Audio (Eco): wakes on analogue signal, network off in standby'],
  ['AUDIO', 'Audio: wakes on analogue signal (recommended)'],
  ['AUDIO_DSP', 'Audio (Digital): wakes on any audio, incl. S/PDIF and Dante'],
  ['TRIGGER_ECO', 'Trigger (Eco): 12 V trigger, network off in standby'],
  ['TRIGGER', 'Trigger: 12 V trigger'],
  ['NETWORK', 'Network only: wakes on network commands']];
const STANDBY_OPTS = [[0, 'Never'], [300, '5 minutes'], [900, '15 minutes'], [1800, '30 minutes'], [3600, '60 minutes']];
const MUTE_OPTS = [[0, 'Never'], [60, '1 minute'], [120, '2 minutes'], [300, '5 minutes'], [600, '10 minutes']];
const MASTER_MARKS = [100, 75, 50, 25, 0];
const ZONE_MARKS = [0, -5, -10, -20, -30, -40, -60];
const UNREACHABLE = "Can't reach the amplifier. It may be asleep in an Eco power mode, or switched off. Press its power button or play audio into it to wake it.";

let api = true;   // false when the page is opened without the ESP32 (e.g. as a file on a laptop)
let cfg = {ampIp: '', ui: {}, devices: [], scanning: false};
let ws = null, wsOpen = false, ready = false, gen = 0, retryTimer = null, ampIp = '', failCount = 0;
let regs = {}, zones = [], outs = [], inactive = {};
let queue = [], inflight = [];
let meters = {}, disp = {}, clipAt = {}, dynOn = false, meterRAF = 0, lastT = 0;
const drag = {}, lastLocal = {}, pend = {}, tmr = {};
let inId = 0, inDrag = false, inPend = null, inTmr = null, inLast = 0;
// master fader: m = 0..1, mm = master mute, base = each zone's own level (dB), pm = mute state before master mute
let master = {m: 1, mm: false, base: {}, pm: {}}, customOk = true, lastCustom = null, masterTimer = null, saveTimer = null;

/* ---------- settings storage (on the ESP32) ---------- */
function U() { if (!cfg.ui || typeof cfg.ui !== 'object') cfg.ui = {}; return cfg.ui; }
function Z(z) { const u = U(); u.zones = u.zones || {}; return u.zones[z] = u.zones[z] || {}; }
function I(id) { const u = U(); u.inputs = u.inputs || {}; return u.inputs[id] = u.inputs[id] || {}; }
const inHidden = id => { const v = U().inputs && U().inputs[id] && U().inputs[id].hide; return v == null ? id === 400 : !!v; };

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
  if (e) await Promise.all(ids.map(id => g(one(id))));
}
/* Several commands may be in flight at once. The amp echoes each command in its
   reply (*COMMAND or #COMMAND|error), which is how replies are matched up. */
const WINDOW = 8;
function pump() {
  while (inflight.length < WINDOW && queue.length && ws && ws.readyState === 1) {
    const q = queue.shift();
    try { ws.send(q.text + '\n'); } catch (e) { q.reject(e); continue; }
    q.t = setTimeout(() => timedOut(q), 4000);
    inflight.push(q);
  }
}
function settle(text, err) {
  if (!inflight.length) return false;
  let i = inflight.findIndex(q => q.text === text);
  if (i < 0) i = 0;   // echo didn't match exactly: assume replies come back in order
  const q = inflight.splice(i, 1)[0];
  clearTimeout(q.t);
  err ? q.reject(err) : q.resolve();
  pump();
  return true;
}
function timedOut(q) {   // no reply: the connection has silently died (e.g. phone was asleep)
  const i = inflight.indexOf(q); if (i < 0) return;
  inflight.splice(i, 1);
  q.reject(new Error('No reply to: ' + q.text));
  if (wsOpen) { status('Connection lost, reconnecting…', 'bad'); connect(); }
}
function dropQueue() {
  const all = inflight.concat(queue);
  inflight = []; queue = [];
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
  if (!zones.length) loadSnapshot(); else cached = true;   // keep showing what we last knew
  status(failCount > 1 ? "Can't reach amp, retrying…" : 'Connecting to ' + ampIp + '…', failCount > 1 ? 'bad' : '');
  render();
  let s;
  try { s = new WebSocket('ws://' + ampIp + '/ws'); } catch (e) { status('Invalid address', 'bad'); return; }
  ws = s;
  let opened = false;
  s.onopen = () => { if (my !== gen) return; opened = true; failCount = 0; wsOpen = true; status('Loading…'); load(my); };
  s.onmessage = ev => { if (my !== gen) return; String(ev.data).split('\n').forEach(l => { l = l.replace(/\r$/, ''); if (l) handleLine(l); }); };
  s.onclose = () => {
    if (my !== gen) return;
    if (!opened) failCount++;
    wsOpen = false; ready = false; dynOn = false; dropQueue(); resetMeters();
    status(failCount > 1 ? "Can't reach amp, retrying…" : 'Disconnected, retrying…', 'bad'); render();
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
    settle(l.slice(1));
  } else if (c === '#') {
    const bar = l.indexOf('|');
    const msg = bar >= 0 ? l.slice(bar + 1) : l.slice(1);
    if (!(bar > 0 && settle(l.slice(1, bar), new Error(msg)))) toast(msg, true);
  }
}

/* Read everything the page needs from the amplifier (in parallel), then subscribe to changes. */
async function load(my) {
  if (!cached) regs = {};
  inactive = {};
  const t0 = performance.now();
  const first = await Promise.all(['SYSTEM.DEVICE.MODEL_NAME', 'SYSTEM.DEVICE.FIRMWARE', 'SYSTEM.DEVICE.SERIAL', 'SYSTEM.STATUS.STATE',
    'SETUP.POWER.POWER_ON', 'SETUP.POWER.STANDBY_TIME', 'SETUP.POWER.MUTE_TIME', 'SETUP.SYSTEM.CUSTOM1',
    'ZONE.COUNT', 'OUT.COUNT', 'IN-*.NAME', 'IN-*.STEREO', 'MIX-*.NAME'].map(r => g('GET ' + r)));
  if (my !== gen) return;
  if (first[8]) { status('Amp error: ' + first[8].message, 'bad'); return; }
  zones = LETTERS.slice(0, Math.min(parseInt(regs['ZONE.COUNT'], 10) || 0, LETTERS.length)).split('');
  outs = Array.from({length: Math.min(parseInt(regs['OUT.COUNT'], 10) || 0, 16)}, (_, i) => i + 1);
  const ins = inputIds();

  const jobs = [
    getAll('GET IN-*.GAIN', ins, id => `GET IN-${id}.GAIN`),
    getAll('GET IN-*.SENS', ins.filter(id => id >= 100 && id < 200), id => `GET IN-${id}.SENS`)];
  for (const r of ['NAME', 'SRC', 'SRC_CHANNEL', 'OUTPUT_MODE', 'PRESET.NAME', 'PRESET.CUSTOMIZED'])
    jobs.push(getAll(`GET OUT-*.${r}`, outs, o => `GET OUT-${o}.${r}`));
  for (const z of zones) {
    for (const r of ['NAME', 'STEREO', 'GAIN', 'GAIN_MIN', 'GAIN_MAX', 'MUTE', 'MUTE_ENABLE', 'PRIMARY_SRC', 'GPIO_VC'])
      jobs.push(g(`GET ZONE-${z}.${r}`).then(e => { if (e && /E100|inactive/i.test(e.message)) inactive[z] = true; }));
    jobs.push(g(`GET ZONE-${z}.SRC-*.ENABLED`));   // if unsupported, every source is treated as allowed
  }
  await Promise.all(jobs);
  if (my !== gen) return;

  lastCustom = regs['SETUP.SYSTEM.CUSTOM1'] || '';
  customOk = parseCustom(lastCustom);
  reconcileBases();

  await g('SUBSCRIBE REG');
  if (my !== gen) return;
  ready = true;
  window.loadMs = Math.round(performance.now() - t0);
  status('Connected · ' + (regs['SYSTEM.DEVICE.MODEL_NAME'] || ampIp), 'ok');
  setDyn(!document.hidden);
  render();
  saveSnapshot();
}
// Keep the power state fresh (and spot a dead connection) every few seconds.
setInterval(() => { if (ready && !inflight.length && !queue.length) cmd('GET SYSTEM.STATUS.STATE').catch(() => {}); }, 5000);

/* ---------- last-known screen, shown at once while the amp reloads ---------- */
let cached = false, snapTimer = null;
function saveSnapshot() {
  clearTimeout(snapTimer);
  snapTimer = setTimeout(() => {
    if (!ready) return;
    try { localStorage.setItem('pzsnap', JSON.stringify({ip: ampIp, regs, zones, outs, inactive})); } catch (_) {}
  }, 1500);
}
function loadSnapshot() {
  cached = false;
  try {
    const s = JSON.parse(localStorage.getItem('pzsnap'));
    if (s && s.ip === ampIp && s.regs) {
      regs = s.regs; zones = s.zones || []; outs = s.outs || []; inactive = s.inactive || {};
      customOk = parseCustom(regs['SETUP.SYSTEM.CUSTOM1'] || '');
      cached = true;
    }
  } catch (_) {}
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
const pct = db => clamp((db - M_LO) / (M_HI - M_LO) * 100, 0, 100);
function startMeters() { if (!meterRAF && dynOn) meterRAF = requestAnimationFrame(meterLoop); }
function meterLoop(t) {
  meterRAF = 0;
  const dt = lastT ? Math.min(0.25, (t - lastT) / 1000) : 0;
  lastT = t;
  for (const el of $$('[data-m]')) {
    const k = el.dataset.m;
    const target = k === 'MASTER'
      ? Math.max(-144, ...zones.filter(visible).map(z => meters[`ZONE-${z}.DYN.SIGNAL`] ?? -144))
      : meters[k] ?? -144;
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
function allInputs() {   // one entry per input, stereo pairs counted once
  return inputIds().filter(id => !(id % 2 === 1 && regs[`IN-${id - 1}.STEREO`] === '1'));
}
const shownInputs = () => allInputs().filter(id => !inHidden(id));
function allSources() {
  const list = shownInputs().map(id => ({id, name: inName(id)}));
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
function vrouteHtml(z) {   // output(s), channel, mode and speaker preset, written up the side of the fader
  const rs = outs.filter(o => regs[`OUT-${o}.SRC`] === z);
  const lines = rs.length ? rs.map(o => {
    const ch = regs[`OUT-${o}.SRC_CHANNEL`], mode = regs[`OUT-${o}.OUTPUT_MODE`];
    const pre = regs[`OUT-${o}.PRESET.NAME`], mod = regs[`OUT-${o}.PRESET.CUSTOMIZED`] === '1';
    return [regs[`OUT-${o}.NAME`] || 'Output ' + o, ch === 'L' || ch === 'R' ? ch : '', MODES[mode] || mode || '',
            pre ? pre + (mod ? ' (edited)' : '') : 'No preset'].filter(Boolean).join(' · ');
  }) : ['No output'];
  return `<div class="vroute" title="${esc(lines.join('\n'))}">${lines.map(t => `<span>${esc(t)}</span>`).join('')}</div>`;
}

/* Zone fader range and taper: the top half of the fader covers the most-used part of the range. */
function range(z) {
  let lo = parseFloat(regs[`ZONE-${z}.GAIN_MIN`]), hi = parseFloat(regs[`ZONE-${z}.GAIN_MAX`]);
  if (!isFinite(lo)) lo = -80;
  if (!isFinite(hi)) hi = 0;
  const cap = parseFloat(Z(z).cap);
  if (isFinite(cap)) hi = Math.min(hi, cap);
  if (hi <= lo) hi = lo + 1;
  return [lo, hi];
}
const toPos = (db, [lo, hi]) => 1 - Math.sqrt(clamp((hi - db) / (hi - lo), 0, 1));
const toDb = (p, [lo, hi]) => Math.round((hi - (hi - lo) * (1 - p) ** 2) * 2) / 2;
function marksHtml(z) {
  const rg = range(z);
  return ZONE_MARKS.filter(d => d <= rg[1] + 0.01 && d >= rg[0])
    .map(d => `<span class="mk" style="bottom:${(toPos(d, rg) * 100).toFixed(1)}%">${d}</span>`).join('');
}

/* ---------- master fader ---------- */
// Stored on the amp as: pzc1 m:0.750 mm:0 A:-20.0:0 C:-12.5:1 ...  (zone:base dB:muted before master mute)
function parseCustom(s) {
  if (!s) { master = {m: 1, mm: false, base: {}, pm: {}}; return true; }
  if (!s.startsWith('pzc1')) return false;   // field is used by something else: don't touch it
  const st = {m: 1, mm: false, base: {}, pm: {}};
  s.split(' ').slice(1).forEach(t => {
    const [k, a, b] = t.split(':');
    if (k === 'm' && isFinite(+a)) st.m = clamp(+a, 0, 1);
    else if (k === 'mm') st.mm = a === '1';
    else if (/^[A-H]$/.test(k)) { if (a !== '' && isFinite(+a)) st.base[k] = +a; st.pm[k] = b === '1'; }
  });
  master = st;
  return true;
}
function customString() {
  return ['pzc1', 'm:' + master.m.toFixed(3), 'mm:' + (master.mm ? 1 : 0)]
    .concat(zones.filter(z => master.base[z] != null).map(z => `${z}:${master.base[z].toFixed(1)}:${master.pm[z] ? 1 : 0}`)).join(' ');
}
function saveMaster() {
  if (!customOk) return;
  clearTimeout(saveTimer);
  saveTimer = setTimeout(() => {
    const s = customString();
    lastCustom = s; regs['SETUP.SYSTEM.CUSTOM1'] = s;
    cmd(`SET SETUP.SYSTEM.CUSTOM1 "${s}"`, 'custom').catch(e => fail(e));
  }, 600);
}
function actualFromBase(z) {
  const rg = range(z), b = master.base[z];
  return b == null ? null : toDb(toPos(b, rg) * master.m, rg);
}
function baseFromActual(z, a) {
  const rg = range(z);
  if (master.m < 0.005) return master.base[z] ?? a;
  return toDb(Math.min(1, toPos(a, rg) / master.m), rg);
}
// Make each zone's remembered level agree with what the amp is actually doing
// (changes from wall controllers, the amp's own web page, other screens).
function reconcileBases() {
  for (const z of zones) {
    const a = parseFloat(regs[`ZONE-${z}.GAIN`]);
    if (!isFinite(a)) continue;
    const exp = actualFromBase(z);
    if (exp == null || Math.abs(exp - a) > 0.6) master.base[z] = baseFromActual(z, a);
  }
}
function setMaster(p, now) {
  master.m = clamp(Math.round(p * 100) / 100, 0, 1);
  updateMaster();
  for (const z of zones.filter(visible)) {
    if (locked(z)) continue;
    const a = actualFromBase(z);
    if (a == null) continue;
    regs[`ZONE-${z}.GAIN`] = a.toFixed(1); lastLocal[z] = Date.now(); pend[z] = a;
    updateZone(z);
  }
  const send = () => { masterTimer = null; zones.filter(visible).forEach(z => flush(z)); };
  if (now) { clearTimeout(masterTimer); send(); }
  else if (!masterTimer) masterTimer = setTimeout(send, 120);
}
function toggleMasterMute() {
  const vz = zones.filter(z => visible(z) && regs[`ZONE-${z}.MUTE_ENABLE`] !== '0');
  if (!master.mm) {
    vz.forEach(z => { master.pm[z] = regs[`ZONE-${z}.MUTE`] === '1'; });
    master.mm = true;
    vz.forEach(z => setMute(z, true));
  } else {
    master.mm = false;
    vz.forEach(z => setMute(z, !!master.pm[z]));
  }
  updateMaster(); saveMaster();
}
function updateMaster() {
  const el = card('M'); if (!el) return;
  $('.thumb', el).style.bottom = `calc(${master.m * 100}% - var(--th) / 2)`;
  $('.thumb span', el).textContent = Math.round(master.m * 100);
  $('.db', el).textContent = Math.round(master.m * 100) + '%';
  const mb = $('.mute', el);
  mb.classList.toggle('on', master.mm); mb.textContent = master.mm ? 'Unmute all' : 'Mute all';
  el.classList.toggle('muted', master.mm);
}

/* ---------- hold-to-activate ---------- */
function holdable(el, onDone, ms = HOLD_MS) {
  let t = null;
  const start = e => {
    if (el.disabled) return;
    if (e.cancelable) e.preventDefault();
    el.classList.add('pressing');
    clearTimeout(t);
    t = setTimeout(() => {
      t = null; el.classList.remove('pressing'); el.classList.add('done');
      setTimeout(() => el.classList.remove('done'), 300);
      if (navigator.vibrate) navigator.vibrate(15);
      onDone();
    }, ms);
  };
  const cancel = () => { if (t) { clearTimeout(t); t = null; } el.classList.remove('pressing'); };
  el.addEventListener('pointerdown', start);
  ['pointerup', 'pointerleave', 'pointercancel'].forEach(ev => el.addEventListener(ev, cancel));
  el.addEventListener('keydown', e => { if ((e.key === ' ' || e.key === 'Enter') && !e.repeat) start(e); });
  el.addEventListener('keyup', cancel);
  el.addEventListener('contextmenu', e => e.preventDefault());
}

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
    if (v === 'main') renderMain(); else if (v === 'input') renderInput();
  }, 60);
}
function render() {
  const v = view();
  document.body.dataset.view = v;
  const title = U().title || 'Zone Control';
  document.title = title; $('#title').textContent = title;
  $('#main').hidden = $('#inputs').hidden = v !== 'main';
  $('#settingsView').hidden = v !== 'settings';
  $('#inputView').hidden = v !== 'input';
  $('#cog').hidden = v !== 'main';
  if (v === 'settings') renderSettings(); else if (v === 'input') renderInput(); else renderMain();
  updatePower();
  startMeters();
}
const card = z => document.querySelector(`.zone[data-z="${z}"]`);

function renderInputs() {
  const box = $('#inputs');
  box.classList.toggle('offline', !ready);
  if (!ready && !cached) { box.innerHTML = ''; return; }
  box.innerHTML = shownInputs().map(id => {
    const ch = regs[`IN-${id}.STEREO`] === '1' ? [id, id + 1] : [id];
    return `<a class="chip" href="#input-${id}" aria-label="Adjust ${esc(inName(id))}">
      <span class="cname">${esc(inName(id))}</span>
      <span class="cm">${ch.map(c => `<span class="meter h" data-m="IN-${c}.DYN.SIGNAL"></span>`).join('')}</span>
      <span class="clip" data-clip="${ch.map(c => `IN-${c}.DYN.CLIP`).join(' ')}"></span>
      <span class="cog" aria-hidden="true">⚙</span></a>`;
  }).join('');
}

function masterCard() {
  return `<section class="zone master" data-z="M">
    <h2>Master</h2>
    <div class="db"></div>
    <div class="fwrap">
      <div class="vroute"><span>All zones</span></div>
      <div class="fader" role="slider" aria-label="Master volume">
        <div class="meter v" data-m="MASTER" aria-hidden="true"></div>
        ${MASTER_MARKS.map(v => `<span class="mk" style="bottom:${v}%">${v}</span>`).join('')}
        <div class="thumb"><span></span></div>
      </div>
    </div>
    <button class="mute hold" type="button" title="Hold to mute or unmute every zone">Mute all</button>
    <button class="srcbtn allbtn" type="button"><span class="srclbl lfull" style="white-space:normal">Change input for all zones</span><span class="srclbl lshort">Change all</span></button>
  </section>`;
}
function zoneCard(z) {
  const n = esc(zname(z));
  return `<section class="zone" data-z="${z}">
    <h2 title="${n}">${n}</h2>
    <div class="db"></div>
    <div class="fwrap">
      ${vrouteHtml(z)}
      <div class="fader" role="slider" aria-label="${n} volume">
        <div class="meter v" data-m="ZONE-${z}.DYN.SIGNAL" aria-hidden="true"></div>
        ${marksHtml(z)}
        <div class="thumb"><span></span></div>
      </div>
    </div>
    ${regs[`ZONE-${z}.MUTE_ENABLE`] === '0' ? '<div class="mute-ph"></div>' : '<button class="mute hold" type="button" title="Hold to mute or unmute">Mute</button>'}
    <div class="srcbtn"><span class="srclbl"></span><select class="src" aria-label="${n} source">${zoneOptions(z)}</select></div>
  </section>`;
}

function renderMain() {
  const box = $('#zones');
  renderInputs();
  box.classList.toggle('offline', !ready);
  if (!ready && !(cached && zones.length)) {
    box.innerHTML = `<p class="empty">${!ampIp ? 'No amplifier set. Open settings (⚙) to add one.'
      : failCount > 1 ? UNREACHABLE : 'Connecting to the amplifier…'}</p>`;
    return;
  }
  if (!ready && box.querySelector('.zone')) return;   // keep the greyed-out cards already on screen
  const vis = zones.filter(visible);
  box.style.setProperty('--n', vis.length + 1);
  box.innerHTML = masterCard() + vis.map(zoneCard).join('');
  bindMaster(); updateMaster();
  vis.forEach(z => { bindZone(z); updateZone(z); });
}

function updateZone(z) {
  const el = card(z); if (!el) return;
  const rg = range(z), gv = parseFloat(regs[`ZONE-${z}.GAIN`]);
  const p = isFinite(gv) ? toPos(gv, rg) : 0;
  $('.thumb', el).style.bottom = `calc(${p * 100}% - var(--th) / 2)`;
  $('.thumb span', el).textContent = !isFinite(gv) ? '' : gv <= -80 ? 'Off' : Math.round(gv);
  const muted = regs[`ZONE-${z}.MUTE`] === '1', lk = locked(z);
  el.classList.toggle('muted', muted); el.classList.toggle('locked', lk);
  $('.db', el).textContent = lk ? 'Wall control' : muted ? 'Muted' : !isFinite(gv) ? '–' : gv <= -80 ? 'Off' : gv.toFixed(1) + ' dB';
  $('.fader', el).setAttribute('aria-valuetext', $('.db', el).textContent);
  const mb = $('.mute', el);
  if (mb) { mb.classList.toggle('on', muted); mb.textContent = muted ? 'Unmute' : 'Mute'; }
  const s = $('.src', el), v = regs[`ZONE-${z}.PRIMARY_SRC`];
  $('.srclbl', el).textContent = v != null ? srcName(v) : '–';
  if (s && v != null && document.activeElement !== s) {
    if ([...s.options].some(o => o.value === v)) s.value = v; else scheduleRender();
  }
}

function bindFader(f, onPos, onStart, onEnd) {
  let id = null;
  const move = e => {
    const r = f.getBoundingClientRect();
    onPos(clamp(1 - (e.clientY - r.top) / r.height, 0, 1));
  };
  f.addEventListener('pointerdown', e => {
    if (id !== null) return;
    id = e.pointerId; f.setPointerCapture(id); f.classList.add('active');
    onStart && onStart(); move(e);
  });
  f.addEventListener('pointermove', e => { if (e.pointerId === id) move(e); });
  const end = e => { if (e.pointerId !== id) return; id = null; f.classList.remove('active'); onEnd && onEnd(); };
  f.addEventListener('pointerup', end); f.addEventListener('pointercancel', end);
}
function bindMaster() {
  const el = card('M');
  bindFader($('.fader', el), p => setMaster(p),
    () => { drag.M = true; reconcileBases(); },
    () => { drag.M = false; setMaster(master.m, true); saveMaster(); });
  holdable($('.mute', el), toggleMasterMute);
  $('.allbtn', el).onclick = openModal;
}
function bindZone(z) {
  const el = card(z);
  bindFader($('.fader', el), p => setGain(z, toDb(p, range(z))),
    () => { drag[z] = true; },
    () => { drag[z] = false; flush(z); master.base[z] = baseFromActual(z, parseFloat(regs[`ZONE-${z}.GAIN`])); saveMaster(); });
  const mb = $('.mute', el);
  if (mb) holdable(mb, () => setMute(z, regs[`ZONE-${z}.MUTE`] !== '1'));
  $('.src', el).onchange = e => {
    const v = e.target.value;
    regs[`ZONE-${z}.PRIMARY_SRC`] = v; updateZone(z);
    cmd(`SET ZONE-${z}.PRIMARY_SRC ${v}`).catch(err => fail(err, `GET ZONE-${z}.PRIMARY_SRC`));
    e.target.blur();
  };
}
function setMute(z, on) {
  regs[`ZONE-${z}.MUTE`] = on ? '1' : '0'; updateZone(z);
  cmd(`SET ZONE-${z}.MUTE ${on ? 1 : 0}`).catch(e => fail(e, `GET ZONE-${z}.MUTE`));
}

/* Volume: update the screen at once, send to the amp at most ~10 times a second. */
function setGain(z, db) {
  const [lo, hi] = range(z);
  db = Math.round(clamp(db, lo, hi) * 2) / 2;
  regs[`ZONE-${z}.GAIN`] = db.toFixed(1);
  lastLocal[z] = Date.now();
  updateZone(z);
  pend[z] = db;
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
  saveSnapshot();
  if (k === 'SYSTEM.STATUS.STATE') return updatePower();
  if (k === 'SETUP.SYSTEM.CUSTOM1') {   // another screen moved the master
    if (regs[k] !== lastCustom && !drag.M) { lastCustom = regs[k]; customOk = parseCustom(regs[k]); reconcileBases(); updateMaster(); }
    return;
  }
  let m = k.match(/^ZONE-([A-H])\.(\w+)/);
  if (m) {
    const z = m[1], r = m[2];
    if (r === 'PRIMARY_SRC' && v === 'input') updateInputView();
    if (['NAME', 'STEREO', 'MUTE_ENABLE', 'GPIO_VC', 'GAIN_MIN', 'GAIN_MAX', 'SRC'].includes(r)) return scheduleRender();
    if (r === 'GAIN' && (drag[z] || drag.M || Date.now() - (lastLocal[z] || 0) < 800)) { setTimeout(() => { if (!drag[z] && !drag.M) updateZone(z); }, 850); return; }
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

/* ---------- power ---------- */
function updatePower() {
  const st = ready ? regs['SYSTEM.STATUS.STATE'] : null;
  const bn = $('#banner');
  const lost = !ready && failCount > 1 && cached;
  bn.hidden = !(view() === 'main' && (lost || st === 'STANDBY' || st === 'STANDBY_FORCED'));
  bn.textContent = lost ? UNREACHABLE
    : st === 'STANDBY_FORCED' ? 'Amplifier is in protection standby (overheating or a fault). Check the amp.'
    : 'Amplifier is in standby. It will wake when audio starts playing.';
}

/* ---------- change input for all zones ---------- */
let mSel = null;
function openModal() {
  mSel = null;
  $('#mList').innerHTML = allSources().map(o => `<button type="button" data-v="${o.id}">${esc(o.name)}</button>`).join('');
  $('#mNote').textContent = 'Pick an input, then hold Confirm.';
  $('#mOk').disabled = true;
  $('#modal').hidden = false;
}
const closeModal = () => { $('#modal').hidden = true; };
$('#mList').onclick = e => {
  const b = e.target.closest('button'); if (!b) return;
  mSel = +b.dataset.v;
  $$('#mList button').forEach(x => x.classList.toggle('on', x === b));
  const skip = zones.filter(visible).filter(z => !allowed(z, mSel)).map(zname);
  $('#mNote').textContent = skip.length ? `Not allowed in: ${skip.join(', ')}. Those zones will stay as they are.` : 'All zones will switch to this input.';
  $('#mOk').disabled = false;
};
$('#mCancel').onclick = closeModal;
$('#modal').addEventListener('click', e => { if (e.target.id === 'modal') closeModal(); });
document.addEventListener('keydown', e => { if (e.key === 'Escape' && !$('#modal').hidden) closeModal(); });
holdable($('#mOk'), async () => {
  if (mSel == null) return;
  const v = mSel; closeModal();
  let done = 0; const skipped = [];
  await Promise.all(zones.filter(visible).map(z => {
    if (!allowed(z, v)) { skipped.push(zname(z)); return null; }
    regs[`ZONE-${z}.PRIMARY_SRC`] = String(v); updateZone(z);
    return cmd(`SET ZONE-${z}.PRIMARY_SRC ${v}`).then(
      () => { done++; },
      () => { skipped.push(zname(z)); cmd(`GET ZONE-${z}.PRIMARY_SRC`).catch(() => {}); });
  }));
  toast(`${done} zone${done === 1 ? '' : 's'} changed to ${srcName(v)}` + (skipped.length ? ` · skipped: ${skipped.join(', ')}` : ''), skipped.length > 0);
});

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
  v = Math.round(clamp(v, +r.min, +r.max) * 2) / 2;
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
function opts(list, cur) {
  const has = list.some(([v]) => String(v) === String(cur));
  return (has || cur == null ? '' : `<option value="${esc(cur)}">${esc(cur)}</option>`) +
    list.map(([v, t]) => `<option value="${v}">${esc(t)}</option>`).join('');
}
function renderSettings() {
  const d = cfg.devices || [];
  $('#ip').value = cfg.ampIp || '';
  $('#ip').placeholder = d[0] ? 'Automatic: ' + d[0].ip : 'e.g. 192.168.1.50';
  $('#ttl').value = U().title || '';
  $('#scan').hidden = !api; $('#apiNote').hidden = api;
  renderFound(); renderSettingsAmp();
}
function renderSettingsAmp() {
  $('#zoneRows').innerHTML = zones.map(z => {
    const act = isActive(z), c = Z(z);
    return `<tr data-z="${z}">
      <td>${z}</td>
      <td><input class="zn" maxlength="32" value="${esc(regs[`ZONE-${z}.NAME`] || '')}" ${act && ready ? '' : 'disabled'}></td>
      <td>${act ? `<input type="checkbox" class="zs" ${c.hide ? '' : 'checked'}>` : '–'}</td>
      <td>${act ? `<input class="zc" type="number" step="1" min="-80" max="0" placeholder="${esc(regs[`ZONE-${z}.GAIN_MAX`] ?? '0')}" value="${esc(c.cap ?? '')}">` : '<span class="muted">Stereo pair</span>'}</td>
    </tr>`;
  }).join('') || `<tr><td colspan="4" class="muted">${ready ? 'This amplifier reported no zones.' : 'Connect to an amplifier to see its zones.'}</td></tr>`;
  $('#inRows').innerHTML = allInputs().map(id => `<tr data-i="${id}"><td>${esc(inName(id))}${regs[`IN-${id}.STEREO`] === '1' ? ' <span class="muted">(stereo)</span>' : ''}</td>
      <td><input type="checkbox" class="is" ${inHidden(id) ? '' : 'checked'}></td></tr>`).join('')
    || '<tr><td colspan="2" class="muted">Connect to an amplifier to see its inputs.</td></tr>';
  const pm = regs['SETUP.POWER.POWER_ON'], ps = regs['SETUP.POWER.STANDBY_TIME'], pu = regs['SETUP.POWER.MUTE_TIME'];
  $('#pMode').innerHTML = opts(POWER_MODES, pm); if (pm != null) $('#pMode').value = pm;
  $('#pStandby').innerHTML = opts(STANDBY_OPTS, ps); if (ps != null) $('#pStandby').value = ps;
  $('#pMute').innerHTML = opts(MUTE_OPTS, pu); if (pu != null) $('#pMute').value = pu;
  ['#pMode', '#pStandby', '#pMute'].forEach(s => { $(s).disabled = !ready; });
  $('#info').textContent = ready
    ? [regs['SYSTEM.DEVICE.MODEL_NAME'], 'firmware ' + (regs['SYSTEM.DEVICE.FIRMWARE'] || '?'), 'serial ' + (regs['SYSTEM.DEVICE.SERIAL'] || '?'),
       zones.length + ' zones', outs.length + ' outputs'].filter(Boolean).join(' · ')
      + (customOk ? '' : ' · Master fader levels are not shared between screens (the amp\'s CUSTOM1 field is already in use).')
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
  const u = U(); u.title = $('#ttl').value.trim();
  const ampCmds = [];
  $$('#zoneRows tr[data-z]').forEach(tr => {
    const z = tr.dataset.z, c = Z(z);
    const show = $('.zs', tr); if (show) c.hide = !show.checked;
    const capEl = $('.zc', tr);
    if (capEl) { const v = capEl.value.trim(); if (v === '' || !isFinite(parseFloat(v))) delete c.cap; else c.cap = clamp(parseFloat(v), -80, 0); }
    const nEl = $('.zn', tr), n = nEl.value.replace(/"/g, '').trim().slice(0, 32);
    if (!nEl.disabled && n && n !== regs[`ZONE-${z}.NAME`]) ampCmds.push(`SET ZONE-${z}.NAME "${n}"`);
  });
  $$('#inRows tr[data-i]').forEach(tr => { I(tr.dataset.i).hide = !$('.is', tr).checked; });
  if (ready) {
    [['#pMode', 'SETUP.POWER.POWER_ON'], ['#pStandby', 'SETUP.POWER.STANDBY_TIME'], ['#pMute', 'SETUP.POWER.MUTE_TIME']].forEach(([s, r]) => {
      const v = $(s).value;
      if (v !== '' && v !== regs[r]) ampCmds.push(`SET ${r} ${v}`);
    });
  }
  try { await saveCfg(); } catch (e) { return toast(e.message, true); }
  ampCmds.forEach(c => cmd(c).then(() => cmd('GET ' + c.split(' ')[1]).catch(() => {}), e => fail(e)));
  toast('Settings saved');
  location.hash = '';
  if (cfg.ampIp !== oldIp || !wsOpen) connect(); else render();
};

/* ---------- misc ---------- */
let toastTimer;
function toast(msg, bad) {
  const t = $('#toast');
  t.textContent = msg; t.className = 'toast show' + (bad ? ' bad' : '');
  clearTimeout(toastTimer); toastTimer = setTimeout(() => t.className = 'toast', bad ? 6000 : 2500);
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
  else { cmd('GET SYSTEM.STATUS.STATE').catch(() => {}); setDyn(true); }   // a dead connection times out and reconnects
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
