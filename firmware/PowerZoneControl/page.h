// GENERATED FILE - do not edit. Edit web/index.html and run tools/build_page.py
#pragma once

static const char INDEX_HTML[] PROGMEM = R"pzpage(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="mobile-web-app-capable" content="yes">
<meta name="theme-color" content="#111315">
<title>Zone Control</title>
<style>
:root{--bg:#111315;--card:#1b1e21;--card2:#23272b;--line:#2c3137;--text:#e9ecef;--muted:#8a939b;--accent:#4fb3ff;--accent2:#2b7fc0;--danger:#ff5a5a;--ok:#3ccf7a;--warn:#f0b43c}
*{box-sizing:border-box}
[hidden]{display:none!important}
html,body{margin:0;background:var(--bg);color:var(--text);font:16px/1.35 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;-webkit-tap-highlight-color:transparent}
button,select,input{font:inherit;color:inherit}
header{display:flex;align-items:center;gap:12px;padding:12px 16px;border-bottom:1px solid var(--line);position:sticky;top:0;background:var(--bg);z-index:5}
header h1{font-size:20px;margin:0;flex:1;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.pill{font-size:13px;padding:5px 10px;border-radius:999px;background:var(--card);color:var(--muted);display:flex;align-items:center;gap:6px;max-width:50vw}
.pill span:last-child{white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.dot{width:8px;height:8px;border-radius:50%;background:var(--warn);flex:none}
.pill.ok .dot{background:var(--ok)}.pill.bad .dot{background:var(--danger)}
.icon-btn{display:grid;place-items:center;width:44px;height:44px;border-radius:10px;background:var(--card);color:var(--text);text-decoration:none;font-size:22px;border:1px solid var(--line)}
main{padding:16px 16px 100px}
#zones{display:grid;grid-template-columns:repeat(auto-fit,minmax(128px,1fr));gap:12px}
#zones.offline{opacity:.4;pointer-events:none}
.empty{color:var(--muted);text-align:center;padding:40px 0;grid-column:1/-1}
.zone{background:var(--card);border:1px solid var(--line);border-radius:14px;padding:12px 10px;display:flex;flex-direction:column;align-items:center;gap:8px;min-width:0}
.zone h2{font-size:16px;margin:0;text-align:center;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;max-width:100%}
.db{font-variant-numeric:tabular-nums;color:var(--muted);font-size:14px;height:18px}
.step{width:64px;height:44px;border-radius:10px;border:1px solid var(--line);background:var(--card2);font-size:24px;line-height:1;cursor:pointer}
.step:active{background:var(--line)}
.fader{position:relative;width:64px;height:clamp(140px,calc(100vh - 500px),420px);margin:14px 0;touch-action:none;cursor:pointer}
.fader::before{content:"";position:absolute;left:50%;top:0;bottom:0;width:8px;margin-left:-4px;border-radius:4px;background:#2f353b}
.fill{position:absolute;left:50%;bottom:0;width:8px;margin-left:-4px;border-radius:4px;background:var(--accent)}
.thumb{position:absolute;left:4px;right:4px;height:28px;border-radius:8px;background:#e9ecef;box-shadow:0 2px 6px #0009}
.thumb::after{content:"";position:absolute;left:10px;right:10px;top:13px;height:2px;background:#666}
.zone.muted .fill{background:#555}.zone.muted .db{color:var(--danger)}
.zone.locked .fader,.zone.locked .step{opacity:.35;pointer-events:none}
.mute{width:100%;height:40px;border-radius:10px;border:1px solid var(--line);background:var(--card2);font-weight:600;cursor:pointer}
.mute.on{background:var(--danger);border-color:var(--danger);color:#fff}
select,input[type=text],input[type=number],input:not([type]){height:44px;border-radius:10px;background:var(--card2);border:1px solid var(--line);padding:0 10px;font-size:15px;min-width:0}
.zone select{width:100%}
footer.master{position:fixed;left:0;right:0;bottom:0;background:#15181bf2;border-top:1px solid var(--line);padding:12px 16px calc(12px + env(safe-area-inset-bottom));display:flex;gap:10px;align-items:center;justify-content:center;z-index:5}
footer select{flex:1;max-width:420px}
.btn{display:inline-grid;place-items:center;height:44px;padding:0 18px;border-radius:10px;border:0;background:var(--accent2);color:#fff;font-weight:600;font-size:15px;cursor:pointer;text-decoration:none;white-space:nowrap}
.btn:disabled{opacity:.45;cursor:default}
.btn.ghost{background:var(--card2);border:1px solid var(--line);color:var(--text)}
.toast{position:fixed;left:50%;bottom:88px;transform:translate(-50%,20px);background:#2a2f34;color:var(--text);padding:10px 16px;border-radius:10px;opacity:0;pointer-events:none;transition:.2s;max-width:calc(100% - 32px);z-index:10;box-shadow:0 4px 16px #0008}
.toast.show{opacity:1;transform:translate(-50%,0)}.toast.bad{background:#5a1f22}
.settings{padding:16px;max-width:760px;margin:0 auto}
.settings h2{margin:0 0 16px}.settings h3{margin:24px 0 8px}
.field{margin-bottom:16px}.field>label{display:block;margin-bottom:6px;font-weight:600}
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
</style>
</head>
<body>
<header>
  <h1 id="title">Zone Control</h1>
  <span id="status" class="pill"><span class="dot"></span><span id="statusText">Starting…</span></span>
  <a href="#settings" id="cog" class="icon-btn" aria-label="Settings">⚙</a>
</header>

<main id="main"><div id="zones"></div></main>

<section id="settingsView" class="settings" hidden>
  <h2>Settings</h2>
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
</section>

<footer id="master" class="master">
  <select id="allSrc" aria-label="Source for all zones"></select>
  <button id="allBtn" class="btn" type="button">Apply to all</button>
</footer>

<div id="toast" class="toast" role="status"></div>

<script>
/* PowerZone Connect zone control
   Talks directly to the amplifier's WebSocket API (ws://<amp>/ws) using the
   line protocol from Sonance's "Open API for Installers":
     +REG value    register data or subscription push
     *COMMAND      command succeeded
     #COMMAND|msg  command failed */
'use strict';
const LETTERS = 'ABCDEFGH';
const $ = (s, r = document) => r.querySelector(s);
const esc = s => String(s ?? '').replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const sleep = ms => new Promise(r => setTimeout(r, ms));

let api = true;   // false when the page is opened without the ESP32 (e.g. as a file on a laptop)
let cfg = {ampIp: '', ui: {}, devices: [], scanning: false};
let ws = null, wsOpen = false, ready = false, gen = 0, retryTimer = null, ampIp = '';
let regs = {}, zones = [], inactive = {};
let queue = [], inflight = null;
const drag = {}, lastLocal = {}, pend = {}, tmr = {};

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
function status(text, cls = '') { $('#statusText').textContent = text; $('#status').className = 'pill ' + cls; }

function connect() {
  clearTimeout(retryTimer);
  const my = ++gen;
  if (ws) { ws.onclose = ws.onmessage = ws.onopen = null; try { ws.close(); } catch (_) {} }
  ws = null; wsOpen = false; ready = false; dropQueue();
  ampIp = (cfg.ampIp || (cfg.devices && cfg.devices[0] && cfg.devices[0].ip) || '').trim();
  if (!ampIp) { status('No amplifier set', 'bad'); render(); return; }
  status('Connecting to ' + ampIp + '…');
  renderMain();
  let s;
  try { s = new WebSocket('ws://' + ampIp + '/ws'); } catch (e) { status('Invalid address', 'bad'); return; }
  ws = s;
  s.onopen = () => { if (my !== gen) return; wsOpen = true; status('Loading…'); load(my); };
  s.onmessage = ev => { if (my !== gen) return; String(ev.data).split('\n').forEach(l => { l = l.replace(/\r$/, ''); if (l) handleLine(l); }); };
  s.onclose = () => {
    if (my !== gen) return;
    wsOpen = false; ready = false; dropQueue();
    status('Disconnected, retrying…', 'bad'); renderMain();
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
  regs = {}; inactive = {}; zones = [];
  const g = t => cmd(t).then(() => null, e => e);   // resolves to null, or the Error
  for (const r of ['MODEL_NAME', 'FIRMWARE', 'SERIAL']) await g('GET SYSTEM.DEVICE.' + r);
  const err = await g('GET ZONE.COUNT');
  if (my !== gen) return;
  if (err) { status('Amp error: ' + err.message, 'bad'); return; }
  const n = Math.min(parseInt(regs['ZONE.COUNT'], 10) || 0, LETTERS.length);
  zones = LETTERS.slice(0, n).split('');
  await g('GET IN-*.NAME'); await g('GET IN-*.STEREO'); await g('GET MIX-*.NAME');
  for (const z of zones) {
    for (const r of ['NAME', 'STEREO', 'GAIN', 'GAIN_MIN', 'GAIN_MAX', 'MUTE', 'MUTE_ENABLE', 'PRIMARY_SRC', 'GPIO_VC']) {
      const e = await g(`GET ZONE-${z}.${r}`);
      if (my !== gen) return;
      if (e && /E100|inactive/i.test(e.message)) { inactive[z] = true; break; }
    }
    if (!inactive[z]) await g(`GET ZONE-${z}.SRC-*.ENABLED`);   // if unsupported, every source is treated as allowed
  }
  await g('SUBSCRIBE REG');
  if (my !== gen) return;
  ready = true;
  status('Connected · ' + (regs['SYSTEM.DEVICE.MODEL_NAME'] || ampIp), 'ok');
  if (location.hash === '#settings') renderSettingsZones();
  render();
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

function allSources() {
  const list = [];
  for (const k in regs) {
    let m = k.match(/^IN-(\d+)\.NAME$/);
    if (m) {
      const id = +m[1];
      if (id === 400 && !U().showGen) continue;
      if (id % 2 === 1 && regs[`IN-${id - 1}.STEREO`] === '1') continue;   // right half of a stereo input
      list.push({id, name: regs[k]});
      continue;
    }
    m = k.match(/^MIX-(\d+)\.NAME$/);
    if (m) list.push({id: 499 + +m[1], name: regs[k]});
  }
  return list.sort((a, b) => a.id - b.id);
}
function srcName(id) {
  id = +id;
  if (id === 0) return 'None';
  if (id >= 500 && id < 600) return regs[`MIX-${id - 499}.NAME`] || 'Mix ' + (id - 499);
  return regs[`IN-${id}.NAME`] || 'Input ' + id;
}
function zoneOptions(z) {
  const cur = regs[`ZONE-${z}.PRIMARY_SRC`];
  const list = allSources().filter(o => allowed(z, o.id));
  if (cur != null && !list.some(o => String(o.id) === cur)) list.unshift({id: cur, name: srcName(cur)});
  return list.map(o => `<option value="${o.id}">${esc(o.name)}</option>`).join('');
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

/* ---------- rendering ---------- */
let renderTimer = null;
function scheduleRender() {
  clearTimeout(renderTimer);
  renderTimer = setTimeout(() => {
    if (Object.values(drag).some(Boolean)) return scheduleRender();
    if (location.hash !== '#settings') renderMain(); else renderMaster();
  }, 60);
}
function render() {
  const st = location.hash === '#settings';
  const title = U().title || 'Zone Control';
  document.title = title; $('#title').textContent = title;
  $('#main').hidden = st; $('#master').hidden = st; $('#settingsView').hidden = !st; $('#cog').hidden = st;
  if (st) renderSettings(); else renderMain();
}
const card = z => document.querySelector(`.zone[data-z="${z}"]`);

function renderMain() {
  const box = $('#zones');
  renderMaster();
  if (!ready) {
    box.classList.add('offline');
    if (!box.querySelector('.zone')) box.innerHTML = `<p class="empty">${ampIp ? 'Connecting to the amplifier…' : 'No amplifier set. Open settings (⚙) to add one.'}</p>`;
    return;
  }
  box.classList.remove('offline');
  const vis = zones.filter(visible);
  box.innerHTML = vis.map(z => `
    <section class="zone" data-z="${z}">
      <h2 title="${esc(zname(z))}">${esc(zname(z))}</h2>
      <div class="db"></div>
      <button class="step" data-d="1" type="button" aria-label="${esc(zname(z))} volume up">+</button>
      <div class="fader" role="slider" aria-label="${esc(zname(z))} volume"><div class="fill"></div><div class="thumb"></div></div>
      <button class="step" data-d="-1" type="button" aria-label="${esc(zname(z))} volume down">−</button>
      ${regs[`ZONE-${z}.MUTE_ENABLE`] === '0' ? '' : '<button class="mute" type="button">Mute</button>'}
      <select class="src" aria-label="${esc(zname(z))} source">${zoneOptions(z)}</select>
    </section>`).join('') || '<p class="empty">No zones to show. Check settings.</p>';
  vis.forEach(z => { bindZone(z); updateZone(z); });
}

function updateZone(z) {
  const el = card(z); if (!el) return;
  const rg = range(z), g = parseFloat(regs[`ZONE-${z}.GAIN`]);
  const p = isFinite(g) ? toPos(g, rg) : 0;
  $('.fill', el).style.height = (p * 100) + '%';
  $('.thumb', el).style.bottom = `calc(${p * 100}% - 14px)`;
  const muted = regs[`ZONE-${z}.MUTE`] === '1', lk = locked(z);
  el.classList.toggle('muted', muted); el.classList.toggle('locked', lk);
  $('.db', el).textContent = lk ? 'Wall control' : muted ? 'Muted' : !isFinite(g) ? '–' : g <= -80 ? 'Off' : g.toFixed(1) + ' dB';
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
  const m = k.match(/^ZONE-([A-H])\.(\w+)/);
  if (m) {
    const z = m[1], r = m[2];
    if (['NAME', 'STEREO', 'MUTE_ENABLE', 'GPIO_VC', 'GAIN_MIN', 'GAIN_MAX', 'SRC'].includes(r)) return scheduleRender();
    if (r === 'GAIN' && (drag[z] || Date.now() - (lastLocal[z] || 0) < 800)) { setTimeout(() => { if (!drag[z]) updateZone(z); }, 850); return; }
    return updateZone(z);
  }
  if (/^(IN|MIX)-/.test(k)) scheduleRender();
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
    ? [regs['SYSTEM.DEVICE.MODEL_NAME'], 'firmware ' + (regs['SYSTEM.DEVICE.FIRMWARE'] || '?'), 'serial ' + (regs['SYSTEM.DEVICE.SERIAL'] || '?'), zones.length + ' zones'].filter(Boolean).join(' · ')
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
  document.querySelectorAll('#zoneRows tr[data-z]').forEach(tr => {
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
window.addEventListener('hashchange', render);
document.addEventListener('visibilitychange', () => { if (!document.hidden && !wsOpen) connect(); });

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
