// GENERATED FILE - do not edit. Edit VERSION and the files in web/, then run tools/build_page.py
#pragma once

#define APP_VERSION "2.1"
#define PAGE_ETAG "e494941aeca9"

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
:root{--bg:#111315;--card:#1b1e21;--card2:#23272b;--line:#2c3137;--text:#e9ecef;--muted:#8a939b;--accent:#4fb3ff;--accent2:#2b7fc0;--master:#a99bff;--danger:#ff5a5a;--ok:#3ccf7a;--warn:#f0b43c;--th:30px}
*{box-sizing:border-box}
/* No double-tap zoom on iPad/iPhone. On every element, because Safari starts afresh at each scrolling
   area; stricter rules below (faders, wheel, main) still win. */
*{touch-action:manipulation}
[hidden]{display:none!important}
html{-webkit-text-size-adjust:100%;text-size-adjust:100%}
html,body{margin:0;height:100%;background:var(--bg);color:var(--text);font:16px/1.35 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;-webkit-tap-highlight-color:transparent;overscroll-behavior:none}
button,select,input{font:inherit;color:inherit}
/* The control surface is never text: no selection handles or long-press callout
   on iOS when a finger lands on a label next to a fader. Settings stay selectable. */
#main,#inputs,header,#wheel,#hot,.modal,.banner,.toast{-webkit-user-select:none;user-select:none;-webkit-touch-callout:none}
#app{display:grid;grid-template-columns:minmax(0,1fr);grid-template-rows:auto auto minmax(0,1fr) auto auto;grid-template-areas:"hot" "head" "main" "wheel" "inputs";position:fixed;inset:0;padding-left:env(safe-area-inset-left);padding-right:env(safe-area-inset-right)}
header{grid-area:head}main,.page{grid-area:main}#inputs{grid-area:inputs}#wheel{grid-area:wheel}

/* header */
header{display:flex;align-items:center;gap:10px;padding:10px 16px;padding-top:max(10px,env(safe-area-inset-top));border-bottom:1px solid var(--line)}
header h1{font-size:20px;margin:0;flex:1;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.pill{font-size:13px;padding:5px 10px;border-radius:999px;background:var(--card);color:var(--muted);display:flex;align-items:center;gap:6px;max-width:46vw;min-width:0}
.pill span:last-child{white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.dot{width:8px;height:8px;border-radius:50%;background:var(--warn);flex:none}
.pill.ok .dot{background:var(--ok)}.pill.bad .dot{background:var(--danger)}
.ver{flex:none;margin-left:-4px;writing-mode:vertical-rl;transform:rotate(180deg);font-size:10px;line-height:1;letter-spacing:.08em;color:#5d656d;font-variant-numeric:tabular-nums;white-space:nowrap;-webkit-user-select:none;user-select:none}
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
main{overflow:auto;padding:12px 16px;touch-action:pan-y}   /* sideways drags are handled in script: only from a card or an empty rail, never from knobs or buttons */
#zones{display:grid;grid-template-columns:repeat(var(--n,1),minmax(84px,240px));grid-template-rows:minmax(300px,1fr);justify-content:center;gap:10px;height:100%;width:fit-content;min-width:100%}
#zones.offline,.inputs.offline{opacity:.4;pointer-events:none}
.empty{color:var(--muted);text-align:center;padding:40px 16px;grid-column:1/-1;align-self:start;max-width:420px;margin:0 auto}
.zone{background:var(--card);border:1px solid var(--line);border-radius:14px;padding:10px 8px;display:flex;flex-direction:column;gap:6px;min-width:0;min-height:0;container-type:inline-size}
.zone h2{font-size:16px;margin:0;text-align:center;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.db{font-variant-numeric:tabular-nums;color:var(--muted);font-size:14px;text-align:center;height:18px}
/* label | rail | scale. The two outer columns are always equal, so the rail sits
   on the card's centre line; the scale marks hang into the right-hand column. */
.fwrap{flex:1;min-height:50px;display:grid;grid-template-columns:minmax(0,1fr) auto minmax(0,1fr);margin:calc(var(--th)/2) 0}
/* output / speaker info written up the side of the fader. Each line is its own
   rotated box with a fixed width, so Safari can't clip the letters. */
.vroute{justify-self:end;max-width:100%;min-height:0;overflow:hidden;margin-right:4px;display:flex;gap:2px;font-size:11.5px;letter-spacing:.05em;text-transform:uppercase;color:#7a838c}
.vroute span{flex:none;display:block;writing-mode:vertical-rl;transform:rotate(180deg);width:1.5em;line-height:1.5em;max-height:100%;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.fader{grid-column:2;position:relative;width:var(--tw);touch-action:none;cursor:default}
.zone{--tw:40px}

.fader .meter{position:absolute;left:50%;top:0;bottom:0;width:10px;margin-left:-5px}
.mk{position:absolute;left:calc(100% + 6px);transform:translateY(50%);font-size:9px;line-height:1;color:#5d656d;font-variant-numeric:tabular-nums;pointer-events:none;white-space:nowrap}
.mk::before{content:"";position:absolute;left:-6px;top:50%;width:4px;height:1px;background:#4d555d}
/* fader cap: machined, brushed aluminium with an engraved centre line */
.thumb{position:absolute;left:calc(50% - var(--tw) / 2);width:var(--tw);height:var(--th);border-radius:5px;color:#16191c;display:grid;place-items:center;pointer-events:none;z-index:1;
  background:
    repeating-linear-gradient(to bottom,rgba(255,255,255,.07) 0 1px,rgba(0,0,0,.05) 1px 2px),
    linear-gradient(to right,rgba(0,0,0,.28),rgba(255,255,255,.14) 28%,rgba(255,255,255,.14) 72%,rgba(0,0,0,.32)),
    linear-gradient(to bottom,#f3f5f7,#d3d7db 24%,#b4bac0 48%,#a1a7ad 52%,#c0c5ca 78%,#e6e9ec);
  border:1px solid #101315;
  box-shadow:inset 0 1px 0 rgba(255,255,255,.9),inset 0 -1px 0 rgba(0,0,0,.35),0 1px 0 #000,0 4px 8px rgba(0,0,0,.55),0 10px 18px rgba(0,0,0,.3);
  transition:transform .12s ease-out,box-shadow .12s ease-out,filter .12s}
.thumb::after{content:"";position:absolute;left:5px;right:5px;top:calc(50% - 1px);height:2px;border-radius:1px;background:#1a1d20;box-shadow:0 1px 0 rgba(255,255,255,.65)}
.fader.active .thumb{transform:scale(1.07);filter:brightness(1.07);box-shadow:inset 0 1px 0 #fff,inset 0 -1px 0 rgba(0,0,0,.35),0 1px 0 #000,0 8px 14px rgba(0,0,0,.6),0 16px 28px rgba(0,0,0,.35)}
.thumb span{display:none;position:relative;z-index:1;font-size:11px;font-weight:700;font-variant-numeric:tabular-nums;text-shadow:0 1px 0 rgba(255,255,255,.55)}
/* where the zone is actually playing when the master isn't at 100 % */
.act{position:absolute;left:calc(50% - 10px);width:20px;height:3px;margin-bottom:-1.5px;border-radius:2px;background:var(--master);box-shadow:0 0 6px var(--master);pointer-events:none;transition:bottom .1s}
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
.zone.master{background:linear-gradient(180deg,#352d63,#231e40 60%,#1f1a38);border:1px solid #7d6cf0;box-shadow:0 0 0 1px rgba(125,108,240,.25),0 8px 28px rgba(111,95,224,.28)}
.zone.master h2{color:#fff;letter-spacing:.06em;text-transform:uppercase;font-size:15px}
.zone.master .db{color:#d9d2ff;font-weight:700}
.zone.master .vroute{color:#b3a8ff}
.zone.master .mk{color:#9d92e8}
.zone.master .mk::before{background:#6f63c4}
.zone.master .mk.unity{color:#fff;font-weight:700;font-size:10px}
.zone.master .mk.unity::before{left:-9px;width:7px;height:2px;margin-top:-1px;background:#fff}
.zone.master .fader .meter::after{background:#18152c}
.zone.master .thumb::after{background:#6f5fe0;box-shadow:0 0 5px rgba(169,155,255,.9),0 1px 0 rgba(255,255,255,.5)}
.zone.master .mute{background:#3b3470;border-color:#7d6cf0;color:#fff}
.zone.master .mute.on{background:var(--danger);border-color:var(--danger)}
.allbtn{font-size:12px;line-height:1.15;color:#e3ddff;border-color:#7d6cf0;background:#3b3470;padding:0 14px 0 8px}
.allbtn::after{border-color:#e3ddff}
.lshort{display:none}

/* input strip (bottom) */
.inputs{display:flex;flex-wrap:wrap;gap:8px;padding:10px 16px calc(10px + env(safe-area-inset-bottom));border-top:1px solid var(--line)}
.inputs:empty{display:none}
.chip{display:flex;align-items:center;gap:8px;flex:1 1 160px;min-width:0;height:44px;padding:4px 4px 4px 10px;border-radius:10px;background:var(--card);border:1px solid var(--line);color:var(--text)}
.cname{flex:0 1 auto;max-width:50%;font-size:14px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.cm{flex:1;display:flex;flex-direction:column;gap:3px;min-width:30px}
.cog{flex:none;display:grid;place-items:center;width:40px;height:34px;padding:0;border-radius:8px;border:1px solid var(--line);background:var(--card2);color:var(--muted);font-size:17px;line-height:1;cursor:pointer}

/* knurled thumbwheel for scrolling sideways through the faders */
.wheel{position:relative;margin:0 16px 10px;height:40px;border-radius:9px;border:1px solid #0b0d0f;cursor:ew-resize;touch-action:none;-webkit-user-select:none;user-select:none;
  background-color:#1e2226;
  background-image:
    linear-gradient(to right,rgba(0,0,0,.85),rgba(0,0,0,.25) 16%,rgba(255,255,255,.07) 50%,rgba(0,0,0,.25) 84%,rgba(0,0,0,.85)),
    linear-gradient(to bottom,rgba(255,255,255,.08),rgba(0,0,0,0) 30%,rgba(0,0,0,0) 70%,rgba(0,0,0,.35)),
    repeating-linear-gradient(to right,#15181b 0 2px,#3b4249 2px 3px,#2a3036 3px 5px,#1a1d21 5px 7px);
  background-position:0 0,0 0,var(--kx,0px) 0;
  box-shadow:inset 0 1px 3px #000c,0 1px 0 #ffffff10}
.wheel::after{content:"";position:absolute;left:50%;top:-1px;bottom:-1px;width:2px;margin-left:-1px;background:linear-gradient(var(--master),transparent 30%,transparent 70%,var(--master));opacity:.55;pointer-events:none}
.wheel.active{border-color:#3a3560}

.btn{display:inline-grid;place-items:center;height:44px;padding:0 18px;border-radius:10px;border:0;background:var(--accent2);color:#fff;font-weight:600;font-size:15px;cursor:pointer;text-decoration:none;white-space:nowrap}
.btn:disabled{opacity:.45;cursor:default}
.btn.ghost{background:var(--card2);border:1px solid var(--line);color:var(--text)}
select,input[type=text],input[type=number],input:not([type]){height:44px;border-radius:10px;background:var(--card2);border:1px solid var(--line);padding:0 10px;font-size:15px;min-width:0}

/* settings and input pages */
.page{overflow:auto;padding:16px 16px calc(24px + env(safe-area-inset-bottom))}
.pagein{max-width:760px;margin:0 auto}
.pagehead{display:flex;align-items:center;gap:12px;margin-bottom:16px}
.pagehead h2{margin:0;font-size:22px;min-width:0;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.pagehead .grow{flex:1}
/* Save stays in reach while scrolling the settings */
.pagehead.sticky{position:sticky;top:-16px;z-index:3;margin:-16px 0 16px;padding:16px 0 10px;background:var(--bg)}
.adv{margin-top:8px;border-top:1px solid var(--line);padding-top:8px}
.adv>summary{cursor:pointer;font-weight:600;padding:10px 0;color:var(--muted)}
.adv[open]>summary{color:var(--text)}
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
.check{display:flex;gap:10px;align-items:center;margin:0 0 6px;font-weight:600;cursor:pointer}.check input{width:22px;height:22px;accent-color:#6f5fe0}
.demotag{flex:none;font-size:11px;font-weight:700;letter-spacing:.08em;text-transform:uppercase;color:var(--master);background:#23213a;border:1px solid #3a3560;border-radius:6px;padding:3px 7px}
.hostrow{display:flex;align-items:center;gap:6px;flex-wrap:wrap}.hostrow input{flex:1;min-width:120px;max-width:260px}
.wifibox{display:flex;flex-direction:column;gap:10px;align-items:flex-start}
.netgrid{display:grid;grid-template-columns:repeat(auto-fill,minmax(170px,1fr));gap:10px 14px;width:100%;max-width:560px}
.netgrid label{display:block;margin-bottom:4px;font-size:14px;color:var(--muted)}.netgrid input{width:100%}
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
dialog.sheet{color:var(--text)}dialog::backdrop{background:#000a}
#mOk{background:#6f5fe0;color:#fff;min-width:170px}

.banner .btn{height:32px;padding:0 12px;margin-left:10px;font-size:14px;vertical-align:middle}
.banner{position:fixed;left:50%;top:calc(70px + env(safe-area-inset-top));transform:translateX(-50%);z-index:15;background:#3d3112;color:#ffd98a;border:1px solid #6b5420;padding:8px 14px;border-radius:10px;font-size:14px;max-width:calc(100% - 32px);text-align:center;box-shadow:0 4px 16px #0008}
.toast{position:fixed;left:50%;bottom:90px;transform:translate(-50%,20px);background:#2a2f34;color:var(--text);padding:10px 16px;border-radius:10px;opacity:0;pointer-events:none;transition:.2s;max-width:calc(100% - 32px);z-index:30;box-shadow:0 4px 16px #0008}
.toast.show{opacity:1;transform:translate(-50%,0)}.toast.bad{background:#5a1f22}

/* "input too loud" banner: drops down from the top and pushes the page down, so it never covers a fader */
#hot{grid-area:hot;display:grid;grid-template-rows:0fr;transition:grid-template-rows .3s ease-out;background:#6d1518;color:#fff}
#hot.show{grid-template-rows:1fr}
#hot.good{background:#14532d}
.hotin{overflow:hidden;min-height:0;visibility:hidden;transition:visibility .3s;display:flex;align-items:center;gap:6px 18px;padding:0 8px 0 16px}
#hot.show .hotin{visibility:visible}
.hotbody{flex:1;min-width:0;display:flex;flex-wrap:wrap;align-items:center;gap:6px 18px;padding:10px 0;padding-top:max(10px,env(safe-area-inset-top))}
.hotbody b{font-size:17px}
.hotsteps{display:flex;flex-wrap:wrap;gap:6px 10px}
.hotstep{display:flex;align-items:center;gap:8px;background:#0005;border-radius:9px;padding:6px 12px 6px 8px;font-size:15px}
.hotstep i{flex:none;display:grid;place-items:center;width:24px;height:24px;border-radius:50%;background:#fff;color:#6d1518;font:800 16px/1 system-ui,sans-serif}
.hotstep.up i{color:#14532d}
#hotX{flex:none;width:44px;height:44px;border:0;background:none;color:#fff;font-size:20px;cursor:pointer}
body.hot header{padding-top:10px}
@media (prefers-reduced-motion:reduce){#hot,.hotin{transition:none}}
@media (max-width:600px),(max-height:500px){.hotbody{gap:4px 12px;padding-bottom:7px}.hotbody b{font-size:15px}.hotstep{font-size:14px;padding:3px 10px 3px 5px}.hotstep i{width:20px;height:20px;font-size:13px}}

#fwKey{height:44px;width:240px;max-width:100%;padding:0 12px;border-radius:10px;border:1px solid var(--line);background:var(--card2);color:var(--text)}
.fwbar{width:100%;max-width:420px;height:10px;accent-color:var(--accent)}

/* narrow cards: a slimmer knob and a tighter scale, so the label and the numbers stay inside the card */
@container (max-width:118px){
  .zone{--tw:34px}
  .mk{left:calc(100% + 4px)}
  .mk::before{left:-4px;width:3px}
  .zone.master .mk.unity{font-size:9px}
  .zone.master .mk.unity::before{left:-5px;width:4px}
  .vroute{margin-right:3px;font-size:10.5px;gap:1px}
  .vroute span{width:1.3em;line-height:1.3em}
  /* stereo zones: two lines of text, set a touch smaller so both fit */
  .vroute:has(span + span){font-size:9px;gap:0}
  .vroute:has(span + span) span{width:1.2em;line-height:1.2em}
}

/* iPad in portrait: ask to rotate */
.rotate{display:none;position:fixed;inset:0;z-index:20;background:var(--bg);flex-direction:column;align-items:center;justify-content:center;gap:20px;text-align:center;padding:24px}
.rotate .tab{width:84px;height:112px;border:4px solid var(--text);border-radius:12px;animation:turn 2.6s ease-in-out infinite}
.rotate p{margin:0;font-size:18px;max-width:320px}
@keyframes turn{0%,35%{transform:rotate(0)}65%,100%{transform:rotate(-90deg)}}
@media (prefers-reduced-motion:reduce){.rotate .tab{animation:none;transform:rotate(-90deg)}}
@media (orientation:portrait) and (min-width:700px) and (max-width:1100px) and (hover:none) and (pointer:coarse){body[data-view="main"]:not(.portrait-ok) .rotate{display:flex}}

/* phones in portrait: swipe sideways through the faders */
@media (max-width:600px) and (orientation:portrait){
  #zones{grid-template-columns:repeat(var(--n,1),minmax(calc((100vw - 52px) / 3.3),1fr));justify-content:stretch}
  .zone{padding:10px 6px}
  header h1{font-size:17px}
  #statusText{display:none}
  .chip{gap:6px}.cname{flex:1;max-width:none}.cm{flex:0 0 30px}
  .pill{padding:6px}
  .lfull{display:none}.lshort{display:inline}
  .srcbtn{padding:0 20px 0 6px;font-size:13px}
  .allbtn{padding:0 19px 0 4px;font-size:12px}
}
@media (max-width:380px) and (orientation:portrait){.srcbtn{padding:0 17px 0 3px;font-size:12px}.allbtn{font-size:11px}}

/* phones in landscape (short screens): compact layout */
@media (max-height:500px){
  :root{--th:22px}
  header{padding:4px 12px;padding-top:max(4px,env(safe-area-inset-top));gap:8px}
  header h1{font-size:15px}
  .pill{font-size:11px;padding:3px 8px}
  .icon-btn{width:34px;height:34px;font-size:17px}
  .ver{font-size:8.5px;margin-left:-3px}
  .icon-btn svg{width:18px;height:18px}
  main{padding:6px 12px}
  #zones{gap:6px;grid-template-rows:minmax(180px,1fr);grid-template-columns:repeat(var(--n,1),minmax(76px,1fr));justify-content:stretch}
  .zone{padding:5px 4px;gap:4px;border-radius:10px}
  .zone h2{font-size:13px}
  .db{display:none}
  .zone{--tw:32px}
  .thumb::after{display:none}
  .thumb span{display:block}
  .mk{font-size:8px;left:calc(100% + 3px)}
  .zone.master .mk.unity{font-size:9px}
  .zone.master .mk.unity::before{display:block;left:-3px;width:2px}
  .vroute{margin-right:3px}
  .vroute:has(span + span){font-size:9px;gap:0}
  .vroute:has(span + span) span{width:1.2em;line-height:1.2em}
  .mk::before{display:none}
  .vroute{font-size:10px;gap:1px}
  .mute,.mute-ph{height:28px;font-size:13px;border-radius:8px}
  .srcbtn{height:30px;font-size:12px;border-radius:8px;padding:0 16px}
  .srcbtn::after{right:6px;width:5px;height:5px}
  .allbtn{font-size:11px;padding:0 17px 0 3px}
  .zone.master h2{font-size:12px;letter-spacing:.04em}
  .lfull{display:none}.lshort{display:inline}
  .banner{top:8px}
  .toast{bottom:52px}
  /* main screen: inputs, status, power and settings share one bottom row */
  body[data-view="main"] #app{grid-template-columns:minmax(0,1fr) auto;grid-template-rows:auto minmax(0,1fr) auto auto;grid-template-areas:"hot hot" "main main" "wheel wheel" "inputs head"}
  body[data-view="main"] header{border:0;border-top:1px solid var(--line);padding:5px 12px calc(5px + env(safe-area-inset-bottom)) 6px}
  body[data-view="main"] header h1,body[data-view="main"] #statusText{display:none}
  body[data-view="main"] .pill{padding:6px}
  body[data-view="main"] .inputs{flex-wrap:nowrap;overflow-x:auto;gap:6px;padding:5px 0 calc(5px + env(safe-area-inset-bottom)) 12px;scrollbar-width:none}
  .inputs::-webkit-scrollbar{display:none}
  body[data-view="main"] .chip{flex:0 0 auto;height:34px;padding:2px 2px 2px 8px;gap:6px;border-radius:8px}
  body[data-view="main"] .cog{width:32px;height:28px;font-size:14px}
  .wheel{height:30px;margin:0 12px 6px}
  body[data-view="main"] .cname{font-size:12px;max-width:90px}
  body[data-view="main"] .cm{flex:0 0 32px}
}
</style>
</head>
<body data-view="main">
<div id="app">
  <div id="hot" role="alert"><div class="hotin">
    <div class="hotbody"><b id="hotTitle"></b><span id="hotSteps" class="hotsteps">
      <span class="hotstep"><i aria-hidden="true">↓</i><span id="hotDown"></span></span>
      <span class="hotstep up"><i aria-hidden="true">↑</i><span id="hotUp"></span></span></span></div>
    <button id="hotX" type="button" aria-label="Hide for 5 minutes" title="Hide for 5 minutes">✕</button>
  </div></div>
  <header>
    <h1 id="title">Zone Control</h1>
    <span id="demoTag" class="demotag" hidden title="Demo mode: not controlling a real amplifier">Demo</span>
    <span id="status" class="pill"><span class="dot"></span><span id="statusText">Starting…</span></span>
    <a href="#settings" id="cog" class="icon-btn" aria-label="Settings">⚙</a>
    <span id="ver" class="ver" aria-label="Version"></span>
  </header>

  <main id="main"><div id="zones"></div></main>

  <section id="settingsView" class="page" hidden><div class="pagein">
    <div class="pagehead sticky"><a href="#" id="setBack" class="btn ghost">← Back</a><h2>Settings</h2>
      <span class="grow"></span><button id="save" class="btn" type="button" disabled>Save</button></div>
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
    <div class="field">
      <label for="hotLvl">Warn when a playing input is too loud</label>
      <select id="hotLvl"></select>
      <p class="hint">A banner tells staff to turn the source down (for example the DJ's mixer) and the faders up. Pick a lower level to be warned sooner.</p>
    </div>

    <p class="hint" id="info"></p>

    <div class="field" style="margin-top:28px">
      <label class="check"><input type="checkbox" id="demo"> Demo mode</label>
      <p class="hint">Simulates an 8-zone amplifier so you can try everything without hardware. Only affects this device; nothing is sent to a real amplifier.</p>
    </div>

    <details class="adv">
    <summary>Advanced options</summary>
    <h3>Power (saved on amp)</h3>
    <div class="tablewrap"><table class="zt">
      <tbody>
        <tr><td>Auto on</td><td><select id="pMode"></select></td></tr>
        <tr><td>Standby after no signal</td><td><select id="pStandby"></select></td></tr>
        <tr><td>Mute after no signal</td><td><select id="pMute"></select></td></tr>
      </tbody>
    </table></div>
    <p class="hint"><strong>Recommended: Audio</strong> (wakes when music starts) or <strong>Network only</strong>. Avoid the <strong>Eco</strong> modes: they switch the network off in standby, so this page can't reach the amplifier until it wakes by itself.</p>

    <section id="hostSec" hidden>
      <h3>Web address</h3>
      <div class="field">
        <label for="host">Controller name</label>
        <div class="hostrow"><span>http://</span><input id="host" maxlength="63" autocapitalize="off" autocomplete="off" spellcheck="false" placeholder="zonecontrol"><span>.local</span></div>
        <p class="hint">Letters, digits and hyphens. After saving, this page moves to the new address, and the old one stops working; update any home-screen icons and bookmarks. The controller's IP address keeps working either way.</p>
      </div>
    </section>

    <section id="wifiSec" hidden>
      <h3>Controller Wi‑Fi</h3>
      <div class="wifibox">
        <p class="hint" id="wifiInfo" style="margin:0"></p>
        <button id="wifiForget" class="btn ghost hold" type="button">Hold to change Wi‑Fi network</button>
      </div>
      <p class="hint">The controller restarts as a Wi‑Fi hotspot called <b id="apName">ZoneControl</b>. Join it from a phone and a setup page opens where you can choose the new network. This page stops working until that's done. You can also hold the BOOT button on the board for 5 seconds.</p>
    </section>

    <section id="ethSec" hidden>
      <h3>Controller network (Ethernet)</h3>
      <div class="wifibox">
        <p class="hint" id="ethInfo" style="margin:0"></p>
        <div class="seg" id="ethMode">
          <button type="button" data-m="dhcp">Automatic (DHCP)</button>
          <button type="button" data-m="static">Fixed IP</button>
        </div>
        <div class="netgrid" id="ethFields">
          <div><label for="ethIp">IP address</label><input id="ethIp" class="netin" inputmode="decimal" autocomplete="off" placeholder="192.168.1.20"></div>
          <div><label for="ethMask">Subnet mask</label><input id="ethMask" class="netin" inputmode="decimal" autocomplete="off" placeholder="255.255.255.0"></div>
          <div><label for="ethGw">Gateway (router)</label><input id="ethGw" class="netin" inputmode="decimal" autocomplete="off" placeholder="192.168.1.1"></div>
          <div><label for="ethDns">DNS server (optional)</label><input id="ethDns" class="netin" inputmode="decimal" autocomplete="off" placeholder="Same as gateway"></div>
        </div>
        <button id="ethApply" class="btn ghost hold" type="button">Hold to apply and restart</button>
      </div>
      <p class="hint">The controller restarts with the new settings, and this page follows it to the new address. Choose a fixed IP outside the router's DHCP range. If the controller can't be reached afterwards, hold the button on the board for 5 seconds: it goes back to Automatic.</p>
    </section>

    <section id="fwSec" hidden>
      <h3>Firmware update</h3>
      <div class="wifibox">
        <p class="hint" id="fwInfo" style="margin:0"></p>
        <input type="file" id="fwFile" class="netin" accept=".bin,application/octet-stream" hidden>
        <button id="fwPick" class="btn ghost" type="button">Choose firmware file…</button>
        <input type="password" id="fwKey" class="netin" placeholder="Update password" aria-label="Update password" autocomplete="off" hidden>
        <button id="fwGo" class="btn hold" type="button" hidden>Hold to install</button>
        <progress id="fwBar" class="fwbar" max="100" value="0" aria-label="Upload progress" hidden></progress>
      </div>
      <p class="hint">Updates the controller and this page over the network; settings are kept and the music isn't affected. In Arduino IDE use Sketch → Export Compiled Binary, then choose the file ending <b>.ino.bin</b>. If new firmware can't start or get online, the controller goes back to the old one by itself.</p>
    </section>
    </details>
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

  <div id="wheel" class="wheel" hidden role="scrollbar" aria-controls="main" aria-orientation="horizontal" aria-label="Scroll through zones"></div>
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
<div id="banner" class="banner" role="status" hidden><span id="bannerText"></span><button id="wake" class="btn" type="button" hidden>Wake up</button></div>
<div id="rotate" class="rotate">
  <div class="tab" aria-hidden="true"></div>
  <p>Turn your iPad sideways to see all the zones.</p>
  <button id="rotateSkip" class="btn ghost" type="button">Continue in portrait</button>
</div>
<dialog id="leave" class="sheet"><form method="dialog">
  <p>Changes made. Are you sure you want to go back?</p>
  <div class="row"><button value="no" class="btn ghost">No</button><button value="yes" class="btn">Yes</button></div>
</form></dialog>
<div id="toast" class="toast" role="status"></div>

<script>
document.addEventListener('dblclick',e=>e.preventDefault());   // backstop for iPadOS versions that still zoom on a double tap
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
// Stamped from the VERSION file by tools/build_page.py; shows "dev" when the file is opened unbuilt.
const APP_VERSION = (v => v.startsWith('__') ? 'dev' : v)('2.1');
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
const M_MAX = 1.2;                             // master runs 0–120 %; 100 % sits at 5/6 of the travel
const MASTER_MARKS = [120, 100, 75, 50, 25, 0];
const ZONE_MARKS = [0, -5, -10, -20, -30, -40, -60];
const UNREACHABLE = "Can't reach the amplifier. It may be asleep in an Eco power mode, or switched off. Press its power button or play audio into it to wake it.";

let api = true;   // false when the page is opened without the ESP32 (e.g. as a file on a laptop)
let cfg = {ampIp: '', ui: {}, devices: [], scanning: false};
let ws = null, wsOpen = false, ready = false, gen = 0, retryTimer = null, ampIp = '', failCount = 0;
let noAmpWait = 10;   // seconds between searches while no amplifier is known: 10, 30, then every 60
let regs = {}, zones = [], outs = [], inactive = {};
let queue = [], inflight = [];
let peaks = {}, hot = {}, hotShown = [], hotGoodUntil = 0;   // input-too-loud warning
let meters = {}, disp = {}, clipAt = {}, dynOn = false, meterRAF = 0, lastT = 0;
const drag = {}, lastLocal = {}, pend = {}, tmr = {};
let inId = 0, inDrag = false, inPend = null, inTmr = null, inLast = 0;
// master fader: m = 0..1.2, mm = master mute, base = each zone's own level (dB), pm = mute state before master mute
let master = {m: 1, mm: false, base: {}, pm: {}}, customOk = true, lastCustom = null, masterTimer = null, saveTimer = null;

/* ---------- demo mode: a simulated 8-zone amplifier that runs inside the page ----------
   It answers the same text commands as a real amplifier, so the rest of the page
   can't tell the difference. Turned on per device (Settings, or ?demo=1 in the URL). */
let demoMode = false, demoUi = {}, demoRegs = null;
(() => {
  let ls = null;
  try { ls = localStorage.getItem('pzdemo'); demoUi = JSON.parse(localStorage.getItem('pzdemoui')) || {}; } catch (_) {}
  const qs = new URLSearchParams(location.search);
  demoMode = qs.has('demo') ? qs.get('demo') !== '0' : ls === '1';
  if (qs.has('demo')) try { localStorage.setItem('pzdemo', demoMode ? '1' : '0'); } catch (_) {}
})();
function setDemo(on) {
  demoMode = on;
  try { localStorage.setItem('pzdemo', on ? '1' : '0'); } catch (_) {}
  if (location.search) history.replaceState(null, '', location.pathname + location.hash);
}
function makeDemoRegs() {
  const R = {
    'SYSTEM.DEVICE.MODEL_NAME': 'Demo amplifier (8 zones)', 'SYSTEM.DEVICE.FIRMWARE': 'demo', 'SYSTEM.DEVICE.SERIAL': 'DEMO-0001',
    'SYSTEM.STATUS.STATE': 'ON', 'SETUP.POWER.POWER_ON': 'AUDIO', 'SETUP.POWER.STANDBY_TIME': '1800', 'SETUP.POWER.MUTE_TIME': '300',
    'SETUP.SYSTEM.CUSTOM1': '', 'ZONE.COUNT': '8', 'OUT.COUNT': '8', 'MIX-1.NAME': 'Background mix', 'MIX-2.NAME': 'Event mix'};
  [[100, 'Streamer', 1], [101, 'Streamer R', 0], [102, 'TV', 0], [103, 'DJ booth', 0],
   [200, 'Jukebox', 1], [201, 'Jukebox R', 0], [400, 'Noise generator', 0]].forEach(([id, name, st]) => {
    R[`IN-${id}.NAME`] = name; R[`IN-${id}.STEREO`] = String(st);
    R[`IN-${id}.GAIN`] = id === 400 ? '-20.00' : '0.00';
    if (id < 200) R[`IN-${id}.SENS`] = id === 103 ? '4DBU' : '-10DBV';
  });
  const zs = [['Main Bar', -18, 100, '8R', 'Ceiling 6.5in'], ['Lounge', -22, 100, '8R', 'Ceiling 6.5in'],
    ['Snug', -26, 100, '8R', 'Bookshelf 5in'], ['Restaurant', -24, 500, '8R', 'Pendant 6in'],
    ['Garden', -28, 200, '70V', 'Outdoor 8in'], ['Function Room', -30, 103, '8R', 'Surface 8in'],
    ['Toilets', -35, 100, '70V', ''], ['Smoking Area', -32, 200, '70V', 'Outdoor 5in']];
  zs.forEach(([name, gain, src, mode, preset], i) => {
    const z = LETTERS[i], o = i + 1;
    Object.assign(R, {
      [`ZONE-${z}.NAME`]: name, [`ZONE-${z}.STEREO`]: '0', [`ZONE-${z}.GAIN`]: gain.toFixed(2),
      [`ZONE-${z}.GAIN_MIN`]: '-80.00', [`ZONE-${z}.GAIN_MAX`]: '0.00', [`ZONE-${z}.MUTE`]: '0',
      [`ZONE-${z}.MUTE_ENABLE`]: '1', [`ZONE-${z}.PRIMARY_SRC`]: String(src), [`ZONE-${z}.GPIO_VC`]: '0',
      [`OUT-${o}.NAME`]: `Output ${o}`, [`OUT-${o}.SRC`]: z, [`OUT-${o}.SRC_CHANNEL`]: '', [`OUT-${o}.OUTPUT_MODE`]: mode,
      [`OUT-${o}.PRESET.NAME`]: preset, [`OUT-${o}.PRESET.CUSTOMIZED`]: o === 4 ? '1' : '0'});
    [100, 102, 103, 200, 400, 500, 501].forEach(s => { R[`ZONE-${z}.SRC-${s}.ENABLED`] = (z === 'G' && s === 103) ? '0' : '1'; });
  });
  return R;
}
class DemoSocket {
  constructor() {
    if (!demoRegs) demoRegs = makeDemoRegs();
    this.readyState = 0; this.reg = false; this.dyn = null;
    this.t0 = setTimeout(() => { this.readyState = 1; this.onopen && this.onopen(); }, 120);
  }
  send(text) {
    String(text).split('\n').forEach(c => {
      c = c.trim(); if (!c) return;
      const out = this.handle(c);
      setTimeout(() => this.emit(out), 12);
    });
  }
  emit(lines) { if (this.readyState === 1 && this.onmessage && lines.length) this.onmessage({data: lines.join('\n') + '\n'}); }
  close() { this.readyState = 3; clearTimeout(this.t0); clearInterval(this.dyn); }
  line(k) { const v = demoRegs[k]; return /NAME|FIRMWARE|SERIAL|CUSTOM/.test(k) ? `+${k} "${v}"` : `+${k} ${v}`; }
  handle(c) {
    const R = demoRegs, m = c.match(/^(\S+)\s*(\S*)\s*(.*)$/), verb = m[1].toUpperCase(), key = m[2], val = m[3];
    const err = e => [`#${c}|${e}`], ok = k => (this.reg && k ? [this.line(k)] : []).concat('*' + c);
    if (verb === 'GET') {
      const re = new RegExp('^' + key.replace(/[.+?^${}()|[\]\\]/g, '\\$&').replace(/\*/g, '[^.]*') + '$');
      const ks = Object.keys(R).filter(k => re.test(k));
      return ks.length ? ks.map(k => this.line(k)).concat('*' + c) : err('E107: Unknown parameter');
    }
    if (verb === 'SET') {
      if (!(key in R)) return err('E107: Unknown parameter');
      let v = val.replace(/^"(.*)"$/, '$1');
      if (/\.GAIN$/.test(key)) {
        v = parseFloat(v); if (!isFinite(v)) return err('E104: Invalid value');
        v = (key.startsWith('ZONE-') ? clamp(v, -80, 0) : clamp(v, -48, 15)).toFixed(2);
      }
      if (/^ZONE-.\.PRIMARY_SRC$/.test(key) && R[key.replace('PRIMARY_SRC', `SRC-${v}.ENABLED`)] === '0') return err('E130: Source is disabled');
      R[key] = v;
      return ok(key);
    }
    if (verb === 'SUBSCRIBE' || verb === 'UNSUBSCRIBE') {
      const on = verb === 'SUBSCRIBE';
      if (key === 'REG' || !key) this.reg = on;
      if (key === 'DYN' || !key) {
        clearInterval(this.dyn); this.dyn = null;
        if (on) this.dyn = setInterval(() => this.emit(this.levels()), 1000 / clamp(parseFloat(val) || 10, 1, 30));
      }
      return ['*' + c];
    }
    if (verb === 'POWER_ON' || verb === 'POWER_OFF') { R['SYSTEM.STATUS.STATE'] = verb === 'POWER_ON' ? 'ON' : 'STANDBY'; return ok('SYSTEM.STATUS.STATE'); }
    return err('E101: Command not recognised');
  }
  levels() {   // made-up but plausible music levels
    const R = demoRegs, t = performance.now() / 1000, on = R['SYSTEM.STATUS.STATE'] === 'ON', L = [], lv = {};
    const wave = (base, ph, sw = 6) => base + sw * Math.sin(t * 2.1 + ph) + 3 * Math.sin(t * 7.3 + ph * 2) + (Math.random() - 0.5) * 4;
    const raw = {100: wave(-14, 0), 101: wave(-15, 0.7), 102: t % 9 < 0.5 ? 1.5 : wave(-24, 2, 8),
      103: (t + 45) % 60 < 25 ? wave(0, 3, 3) : wave(-16, 3),   // the DJ is too loud for 25 s of every minute, to show the warning
      200: wave(-18, 4), 201: wave(-18.5, 4.6), 400: -144};
    for (const id in raw) {
      const db = !on || raw[id] < -100 ? -144 : Math.min(3, raw[id] + (parseFloat(R[`IN-${id}.GAIN`]) || 0));
      lv[id] = db;
      L.push(`+IN-${id}.DYN.SIGNAL ${db.toFixed(2)}`, `+IN-${id}.DYN.CLIP ${db > 0 ? 1 : 0}`);
    }
    const srcLv = s => s >= 500 ? Math.max(lv[100], lv[200]) - 3 : R[`IN-${s}.STEREO`] === '1' ? Math.max(lv[s], lv[s + 1]) : lv[s] ?? -144;
    for (let i = 0; i < 8; i++) {
      const z = LETTERS[i], g = parseFloat(R[`ZONE-${z}.GAIN`]);
      let db = srcLv(+R[`ZONE-${z}.PRIMARY_SRC`]);
      db = !on || R[`ZONE-${z}.MUTE`] === '1' || db < -100 || g <= -80 ? -144 : Math.min(3, db + (g + 20) * 0.7 + 6);
      L.push(`+ZONE-${z}.DYN.SIGNAL ${db.toFixed(2)}`);
    }
    return L;
  }
}

/* ---------- settings storage (on the ESP32) ---------- */
function U() { if (demoMode) return demoUi; if (!cfg.ui || typeof cfg.ui !== 'object') cfg.ui = {}; return cfg.ui; }
function Z(z) { const u = U(); u.zones = u.zones || {}; return u.zones[z] = u.zones[z] || {}; }
function I(id) { const u = U(); u.inputs = u.inputs || {}; return u.inputs[id] = u.inputs[id] || {}; }
const inHidden = id => { const v = U().inputs && U().inputs[id] && U().inputs[id].hide; return v == null ? id === 400 : !!v; };

// The ESP32 refuses POSTs without this header, so other web pages can't change its settings.
const post = body => ({method: 'POST', headers: {'X-PZC': '1'}, body});

async function loadCfg() {
  const r = await fetch('api/config', {cache: 'no-store'});
  if (!r.ok) throw new Error('No settings from the controller');
  Object.assign(cfg, await r.json());
  // ui arrives as a string; a damaged value must not lock out settings
  try { cfg.ui = JSON.parse(cfg.ui); } catch (_) { cfg.ui = {}; }
}
async function firstLoadCfg() {
  for (let i = 0; i < 5; i++) {   // one missed reply must not make the page think there's no controller
    try { return await loadCfg(); } catch (_) {}
    if (location.protocol === 'file:') break;
    await sleep(1000);
  }
  api = false;
  try { Object.assign(cfg, JSON.parse(localStorage.getItem('pzcfg'))); } catch (_) {}
}
async function refreshDevices() {
  if (!api) return;
  try { const r = await fetch('api/config', {cache: 'no-store'}); const c = await r.json(); cfg.devices = c.devices; cfg.scanning = c.scanning; } catch (_) {}
}
async function findAmps(secs, force) {   // ask the ESP32 to search for amplifiers, then wait for the result
  if (!api) return;
  // Without force, the controller may answer with a search under 20 s old instead of starting one.
  try { await fetch('api/scan', post(force ? new URLSearchParams({force: '1'}) : undefined)); } catch (_) { return; }
  for (let i = 0; i < secs; i++) { await sleep(1000); await refreshDevices(); if (!cfg.scanning) break; }
}
async function saveCfg(host, ip, ui) {   // stores the settings; throws if they weren't stored
  if (demoMode) { try { localStorage.setItem('pzdemoui', JSON.stringify(ui)); } catch (_) {} return; }
  if (api) {
    const body = new URLSearchParams({ampIp: ip, ui: JSON.stringify(ui), host: host || cfg.host});
    let r;
    try { r = await fetch('api/config', post(body)); } catch (_) { throw new Error("Couldn't reach the controller. Nothing was saved."); }
    if (!r.ok) throw new Error((await r.text()) || 'The controller didn\'t store the settings.');
  } else {
    try { localStorage.setItem('pzcfg', JSON.stringify({ampIp: ip, ui})); } catch (_) {}
  }
}

/* ---------- command queue: one command in flight at a time ---------- */
function cmd(text, key, ms = 4000) {   // ms: how long to wait for a reply before treating the connection as dead
  return new Promise((resolve, reject) => {
    if (key) {   // replace an unsent command for the same control (fader drags)
      const i = queue.findIndex(q => q.key === key);
      if (i >= 0) { queue[i].reject(new Error('superseded')); queue.splice(i, 1); }
    }
    queue.push({text, key, ms, resolve, reject});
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
    q.t = setTimeout(() => timedOut(q), q.ms);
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
  // A search that finds nothing keeps the last address: the amp may only be switched off.
  const addr = demoMode ? 'demo' : cfg.ampIp || cfg.devices[0]?.ip || (ampIp === 'demo' ? '' : ampIp);
  if (addr !== ampIp) {   // a different amp: nothing known about the last one applies
    ampIp = addr; regs = {}; zones = []; outs = []; inactive = {}; cached = false; failCount = 0;
    clearTimeout(saveTimer); parseCustom('');
  }
  if (!ampIp) {
    status('No amplifier set', 'bad'); render();
    if (api) {
      const wait = noAmpWait;
      noAmpWait = Math.min(noAmpWait * 3, 60);
      // a hidden page (screen off) doesn't search; it starts again when it's shown
      retryTimer = setTimeout(async () => { if (!document.hidden) await findAmps(6); if (my === gen) connect(); }, wait * 1000);
    }
    return;
  }
  noAmpWait = 10;
  if (!zones.length) loadSnapshot(); else cached = true;   // keep showing what we last knew
  status(failCount > 1 ? "Can't reach amp, retrying…" : demoMode ? 'Starting demo…' : 'Connecting to ' + ampIp + '…', failCount > 1 ? 'bad' : '');
  render();
  let s;
  try { s = demoMode ? new DemoSocket() : new WebSocket('ws://' + ampIp + '/ws'); } catch (e) { status('Invalid address', 'bad'); return; }
  ws = s;
  let opened = false;
  retryTimer = setTimeout(() => s.close(), 10000);   // a switched-off amp can leave the browser waiting for minutes
  s.onopen = () => { if (my !== gen) return; clearTimeout(retryTimer); opened = true; failCount = 0; wsOpen = true; status('Loading…'); load(my); };
  s.onmessage = ev => { if (my !== gen) return; String(ev.data).split('\n').forEach(l => { l = l.replace(/\r$/, ''); if (l) handleLine(l); }); };
  s.onclose = () => {
    if (my !== gen) return;
    clearTimeout(retryTimer);
    if (!opened) failCount++;
    // Automatic address and the amp keeps failing: it may have a new IP, so search again now and then.
    if (!opened && !demoMode && !cfg.ampIp && failCount % 10 === 3) findAmps(6);
    wsOpen = false; ready = false; dynOn = false; dropQueue(); resetMeters();
    status(failCount > 1 ? "Can't reach amp, retrying…" : 'Disconnected, retrying…', 'bad'); render();
    retryTimer = setTimeout(connect, 3000);
  };
}

function handleLine(l) {
  const c = l[0];
  if (c === '+') {
    const sp = l.indexOf(' ');
    const key = sp < 0 ? l.slice(1) : l.slice(1, sp);
    let v = sp < 0 ? '' : l.slice(sp + 1).trim();
    if (key.indexOf('.DYN.') > 0) {   // live metering: kept out of regs, drawn by the meter loop
      if (key.endsWith('.CLIP')) { if (v === '1') clipAt[key] = performance.now(); }
      else { const n = meters[key] = parseFloat(v); if (n > (peaks[key] ?? -144)) peaks[key] = n; }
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
  const first = await Promise.all(['SYSTEM.DEVICE.MODEL_NAME', 'SYSTEM.DEVICE.FIRMWARE', 'SYSTEM.DEVICE.SERIAL', 'SYSTEM.STATUS.STATE',
    'SETUP.POWER.POWER_ON', 'SETUP.POWER.STANDBY_TIME', 'SETUP.POWER.MUTE_TIME', 'SETUP.SYSTEM.CUSTOM1',
    'ZONE.COUNT', 'OUT.COUNT', 'IN-*.NAME', 'IN-*.STEREO', 'MIX-*.NAME'].map(r => g('GET ' + r)));
  if (my !== gen) return;
  if (first[8]) { status('Amp error: ' + first[8].message, 'bad'); retryTimer = setTimeout(connect, 3000); return; }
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
  if (demoMode) return;
  clearTimeout(snapTimer);
  snapTimer = setTimeout(() => {
    if (!ready) return;
    try { localStorage.setItem('pzsnap', JSON.stringify({ip: ampIp, regs, zones, outs, inactive})); } catch (_) {}
  }, 1500);
}
function loadSnapshot() {
  cached = false;
  if (demoMode) return;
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
  meters = {}; disp = {}; clipAt = {}; peaks = {}; hot = {}; hotShown = []; hotGoodUntil = 0;
  $$('[data-m]').forEach(el => el.style.setProperty('--lv', '0%'));
  $$('[data-clip]').forEach(el => el.classList.remove('on'));
}
const pct = db => clamp((db - M_LO) / (M_HI - M_LO) * 100, 0, 100);
function startMeters() { if (!meterRAF && dynOn) meterRAF = requestAnimationFrame(meterLoop); }
let meterEls = null, clipEls = null;   // found once per render, not every frame; set to null when the page is rebuilt
function meterLoop(t) {
  meterRAF = 0;
  const dt = lastT ? Math.min(0.25, (t - lastT) / 1000) : 0;
  lastT = t;
  if (!meterEls) { meterEls = $$('[data-m]'); clipEls = $$('[data-clip]'); }
  for (const el of meterEls) {
    const k = el.dataset.m;
    const target = k === 'MASTER'
      ? Math.max(-144, ...zones.filter(visible).map(z => meters[`ZONE-${z}.DYN.SIGNAL`] ?? -144))
      : meters[k] ?? -144;
    let d = disp[k] ?? -144;
    d = target >= d ? target : Math.max(target, d - 30 * dt);   // instant rise, 30 dB/s fall
    disp[k] = d;
    el.style.setProperty('--lv', pct(d).toFixed(1) + '%');
  }
  for (const el of clipEls) {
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
  return list.map(o => `<option value="${esc(o.id)}">${esc(o.name)}</option>`).join('');   // cur is raw text from the amp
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
const toDb = (p, [lo, hi]) => Math.round((hi - (hi - lo) * (1 - p) ** 2) * 10) / 10;   // nearest 0.1 dB, like the amp's own entry box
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
    if (k === 'm' && isFinite(+a)) st.m = clamp(+a, 0, M_MAX);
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
    cmd(`SET SETUP.SYSTEM.CUSTOM1 "${s}"`, 'custom').catch(fail);
  }, 600);
}
/* Each zone fader shows the zone's own level (its "base") and never moves with the
   master. What the amp plays is the base scaled by the master along the fader's
   travel; above 100 % a zone can rise only as far as its maximum or volume cap. */
function actualFromBase(z) {
  const rg = range(z), b = master.base[z];
  return b == null ? null : toDb(Math.min(1, toPos(b, rg) * master.m), rg);
}
function baseFromActual(z, a) {
  const rg = range(z);
  if (master.m < 0.005) return master.base[z] ?? a;
  return toDb(Math.min(1, toPos(a, rg) / master.m), rg);
}
// Make each zone's remembered level agree with what the amp is actually doing
// (changes from wall controllers, the amp's own web page, other screens).
function reconcileZone(z) {
  const a = parseFloat(regs[`ZONE-${z}.GAIN`]);
  if (!isFinite(a)) return;
  const exp = actualFromBase(z);
  if (exp == null || Math.abs(exp - a) > 0.15) master.base[z] = baseFromActual(z, a);
}
function reconcileBases() { zones.forEach(reconcileZone); }
// p = fader position 0..1. 100 % has a small detent so it's easy to land on.
function setMaster(p, now) {
  let m = clamp(Math.round(p * M_MAX * 100) / 100, 0, M_MAX);
  if (Math.abs(m - 1) < 0.025) m = 1;
  master.m = m;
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
  $('.thumb', el).style.bottom = `calc(${master.m / M_MAX * 100}% - var(--th) / 2)`;
  $('.thumb span', el).textContent = Math.round(master.m * 100);
  $('.db', el).textContent = Math.round(master.m * 100) + '%';
  const mb = $('.mute', el);
  mb.classList.toggle('on', master.mm); mb.textContent = master.mm ? 'Unmute all' : 'Mute all';
  el.classList.toggle('muted', master.mm);
}

/* ---------- hold-to-activate ---------- */
function holdable(el, onDone) {
  let t = null, sx = 0, sy = 0;
  const start = e => {
    if (el.disabled) return;
    if (e.cancelable) e.preventDefault();
    sx = e.clientX || 0; sy = e.clientY || 0;
    el.classList.add('pressing');
    clearTimeout(t);
    t = setTimeout(() => {
      t = null; el.classList.remove('pressing'); el.classList.add('done');
      setTimeout(() => el.classList.remove('done'), 300);
      onDone();
    }, HOLD_MS);
  };
  const cancel = () => { if (t) { clearTimeout(t); t = null; } el.classList.remove('pressing'); };
  el.addEventListener('pointerdown', start);
  el.addEventListener('pointermove', e => { if (t && Math.hypot(e.clientX - sx, e.clientY - sy) > 10) cancel(); });   // a slide is not a press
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
    // not under a finger: a rebuilt button would never see its release
    if (Object.values(drag).some(Boolean) || inDrag || $('.hold.pressing')) return scheduleRender();
    const v = view();
    if (v === 'main') renderMain(); else if (v === 'input') renderInput();
  }, 60);
}
function render() {
  const v = view();
  document.body.dataset.view = v;
  if (v !== 'settings') loadedForm = '';   // leaving Settings discards unsaved edits (Back asks first)
  const title = U().title || 'Zone Control';
  document.title = title; $('#title').textContent = title;
  $('#demoTag').hidden = !demoMode;
  $('#main').hidden = $('#inputs').hidden = v !== 'main';
  $('#settingsView').hidden = v !== 'settings';
  $('#inputView').hidden = v !== 'input';
  $('#cog').hidden = v !== 'main';
  if (v === 'settings') renderSettings(); else if (v === 'input') renderInput(); else renderMain();
  updateWheel();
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
    return `<div class="chip">
      <span class="cname">${esc(inName(id))}</span>
      <span class="cm">${ch.map(c => `<span class="meter h" data-m="IN-${c}.DYN.SIGNAL"></span>`).join('')}</span>
      <span class="clip" data-clip="${ch.map(c => `IN-${c}.DYN.CLIP`).join(' ')}"></span>
      <button class="cog hold" type="button" data-in="${id}" title="Hold to adjust" aria-label="Hold to adjust ${esc(inName(id))}">⚙</button></div>`;
  }).join('');
  $$('#inputs .cog').forEach(b => holdable(b, () => { location.hash = '#input-' + b.dataset.in; }));
}

function masterCard() {
  return `<section class="zone master" data-z="M">
    <h2>Master</h2>
    <div class="db"></div>
    <div class="fwrap">
      <div class="vroute"><span>All zones</span></div>
      <div class="fader" role="slider" aria-label="Master volume">
        <div class="meter v" data-m="MASTER" aria-hidden="true"></div>
        ${MASTER_MARKS.map(v => `<span class="mk${v === 100 ? ' unity' : ''}" style="bottom:${(v / M_MAX).toFixed(2)}%">${v}</span>`).join('')}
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
        <div class="act" hidden></div>
        <div class="thumb"><span></span></div>
      </div>
    </div>
    ${regs[`ZONE-${z}.MUTE_ENABLE`] === '0' ? '<div class="mute-ph"></div>' : '<button class="mute hold" type="button" title="Hold to mute or unmute">Mute</button>'}
    <div class="srcbtn"><span class="srclbl"></span><select class="src" aria-label="${n} source">${zoneOptions(z)}</select></div>
  </section>`;
}

function renderMain() {
  meterEls = null;
  const box = $('#zones');
  renderInputs();
  box.classList.toggle('offline', !ready);
  if (!ready && !(cached && zones.length)) {
    box.innerHTML = `<p class="empty">${!ampIp ? 'No amplifier set. Open settings (⚙) to add one, or turn on demo mode to try it out.'
      : failCount > 1 ? UNREACHABLE : 'Connecting to the amplifier…'}</p>`;
    return;
  }
  if (!ready && box.querySelector('.zone')) return;   // keep the greyed-out cards already on screen
  const vis = zones.filter(visible);
  box.style.setProperty('--n', vis.length + 1);
  // Rebuilding removes any fader being held, and its pointerup will never come: release it here,
  // or the "dragging" flag would block every later render and update for that zone.
  if (drag.M) saveMaster();
  for (const k in drag) drag[k] = false;
  box.innerHTML = masterCard() + vis.map(zoneCard).join('');
  bindMaster(); updateMaster();
  vis.forEach(z => { bindZone(z); updateZone(z); });
  requestAnimationFrame(updateWheel);
}

function updateZone(z) {
  const el = card(z); if (!el) return;
  const rg = range(z), gv = parseFloat(regs[`ZONE-${z}.GAIN`]);
  const b = master.base[z], sv = b != null ? b : gv;   // the fader shows the zone's own level
  const p = isFinite(sv) ? toPos(sv, rg) : 0;
  $('.thumb', el).style.bottom = `calc(${p * 100}% - var(--th) / 2)`;
  $('.thumb span', el).textContent = !isFinite(sv) ? '' : sv <= -80 ? 'Off' : Math.round(sv);
  // the master marker: where the zone is really playing, when that differs from the fader
  const act = $('.act', el), ap = isFinite(gv) ? toPos(gv, rg) : p;
  act.hidden = Math.abs(ap - p) < 0.005;
  act.style.bottom = (ap * 100).toFixed(2) + '%';
  const muted = regs[`ZONE-${z}.MUTE`] === '1', lk = locked(z);
  el.classList.toggle('muted', muted); el.classList.toggle('locked', lk);
  $('.db', el).textContent = lk ? 'Wall control' : muted ? 'Muted' : !isFinite(sv) ? '–' : sv <= -80 ? 'Off' : sv.toFixed(1) + ' dB';
  $('.db', el).title = isFinite(gv) && !act.hidden ? `Playing at ${gv <= -80 ? 'off' : gv.toFixed(1) + ' dB'} (master ${Math.round(master.m * 100)} %)` : '';
  $('.fader', el).setAttribute('aria-valuetext', $('.db', el).textContent + ($('.db', el).title ? ', ' + $('.db', el).title : ''));
  const mb = $('.mute', el);
  if (mb) { mb.classList.toggle('on', muted); mb.textContent = muted ? 'Unmute' : 'Mute'; }
  const s = $('.src', el), v = regs[`ZONE-${z}.PRIMARY_SRC`];
  $('.srclbl', el).textContent = v != null ? srcName(v) : '–';
  if (v != null && document.activeElement !== s) {
    if ([...s.options].some(o => o.value === v)) s.value = v; else scheduleRender();
  }
}

// Only the knob moves a fader: a touch above or below it is ignored, and the knob
// follows the finger from where it was grabbed (no jump on touch).
const KNOB_SLOP = 10;   // px of extra grab area above and below the knob
function bindFader(f, onPos, onStart, onEnd) {
  let id = null, grabOff = 0, moved = false;
  const move = e => {
    const r = f.getBoundingClientRect();
    onPos(clamp(1 - (e.clientY - grabOff - r.top) / r.height, 0, 1));
  };
  f.addEventListener('pointerdown', e => {
    if (id !== null) return;
    const t = $('.thumb', f).getBoundingClientRect();
    if (e.clientY < t.top - KNOB_SLOP || e.clientY > t.bottom + KNOB_SLOP) return;   // not on the knob
    id = e.pointerId; f.setPointerCapture(id); f.classList.add('active');
    grabOff = e.clientY - (t.top + t.height / 2);
    moved = false;
    onStart();
  });
  f.addEventListener('pointermove', e => { if (e.pointerId === id) { moved = true; move(e); } });
  const end = e => { if (e.pointerId !== id) return; id = null; f.classList.remove('active'); onEnd(moved); };
  f.addEventListener('pointerup', end); f.addEventListener('pointercancel', end);
}
let masterTapAt = 0;
function bindMaster() {
  const el = card('M');
  bindFader($('.fader', el), p => setMaster(p),
    () => { drag.M = true; reconcileBases(); },
    moved => {
      drag.M = false;
      if (moved) { masterTapAt = 0; setMaster(master.m / M_MAX, true); saveMaster(); return; }
      const now = performance.now();   // double-tap the knob: back to 100 %
      if (now - masterTapAt < 400) { masterTapAt = 0; setMaster(1 / M_MAX, true); saveMaster(); }
      else masterTapAt = now;
    });
  holdable($('.mute', el), toggleMasterMute);
  $('.allbtn', el).onclick = openModal;
}
function bindZone(z) {
  const el = card(z);
  bindFader($('.fader', el), p => setZoneLevel(z, toDb(p, range(z))),
    () => { drag[z] = true; reconcileZone(z); },
    moved => { drag[z] = false; if (moved) { flush(z); saveMaster(); } });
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

/* A zone fader sets the zone's own level; the amp gets it scaled by the master. */
function setZoneLevel(z, db) {
  const [lo, hi] = range(z);
  master.base[z] = Math.round(clamp(db, lo, hi) * 10) / 10;
  setGain(z, actualFromBase(z));
}
/* Volume: update the screen at once, send to the amp at most ~10 times a second. */
function setGain(z, db) {
  const [lo, hi] = range(z);
  db = Math.round(clamp(db, lo, hi) * 10) / 10;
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
  if (k === 'SYSTEM.STATUS.STATE') return updatePower();   // polled every few seconds, so it mustn't rewrite the snapshot
  saveSnapshot();
  if (k === 'SETUP.SYSTEM.CUSTOM1') {   // another screen moved the master
    if (regs[k] !== lastCustom && !drag.M) { lastCustom = regs[k]; customOk = parseCustom(regs[k]); reconcileBases(); updateMaster(); }
    return;
  }
  let m = k.match(/^ZONE-([A-H])\.(\w+)/);
  if (m) {
    const z = m[1], r = m[2];
    if (r === 'PRIMARY_SRC' && v === 'input') updateInputView();
    if (['NAME', 'STEREO', 'MUTE_ENABLE', 'GPIO_VC', 'GAIN_MIN', 'GAIN_MAX', 'SRC'].includes(r)) return scheduleRender();
    if (r === 'GAIN' && (drag[z] || drag.M || Date.now() - (lastLocal[z] || 0) < 800)) { setTimeout(() => { if (!drag[z] && !drag.M) { reconcileZone(z); updateZone(z); } }, 850); return; }
    if (r === 'GAIN') reconcileZone(z);   // changed elsewhere (wall controller, amp's web page, another screen)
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

/* ---------- "input too loud" banner ----------
   A source that arrives too hot (typically a DJ's mixer) distorts however low the faders are.
   The cure is to turn it down at the source and the zones up, so the banner says exactly that.
   Only inputs that are playing in a zone count, and one stray peak isn't enough. */
const HOT_OPTS = [['0', 'Above 0 dB (red)'], ['-3', 'Above −3 dB'], ['-6', 'Above −6 dB'], ['off', 'Never']];
const HOT_HITS = 4, HOT_WINDOW = 6000, HOT_GOOD = 12000, HOT_SNOOZE = 300000;   // hits = quarter-seconds over the limit
const hotSnooze = {};
const hotSetting = () => HOT_OPTS.some(([v]) => v === String(U().hot)) ? String(U().hot) : '0';
const listNames = a => a.length < 2 ? a.join('') : a.slice(0, -1).join(', ') + ' and ' + a[a.length - 1];
function playingInputs() {   // {input id: [zones playing it]}; a mix could contain any input
  const used = {}, all = allInputs().filter(id => id < 400);
  for (const z of zones.filter(isActive)) {
    const s = +regs[`ZONE-${z}.PRIMARY_SRC`];
    if (s >= 500) shownInputs().filter(id => id < 400).forEach(id => { used[id] = used[id] || []; });
    else if (all.includes(s)) (used[s] = used[s] || []).push(z);
  }
  return used;
}
function hotTick() {
  const now = performance.now(), lim = hotSetting(), pk = peaks;
  peaks = {};
  if (ready && dynOn && lim !== 'off') for (const id of allInputs()) {
    if (id >= 400) continue;   // the noise generator
    const ch = regs[`IN-${id}.STEREO`] === '1' ? [id, id + 1] : [id];
    const over = ch.some(c => Math.max(pk[`IN-${c}.DYN.SIGNAL`] ?? -144, meters[`IN-${c}.DYN.SIGNAL`] ?? -144) > +lim
      || now - (clipAt[`IN-${c}.DYN.CLIP`] ?? -1e9) < 250);
    const h = hot[id] = hot[id] || {hits: [], on: false};
    if (over) h.hits.push(now);
    h.hits = h.hits.filter(t => now - t < HOT_WINDOW);
    if (h.hits.length >= HOT_HITS) h.on = true;
    else if (!h.hits.length) h.on = false;
  } else hot = {};
  if (Object.values(drag).some(Boolean) || inDrag) return;   // never move the page under a finger that's on a fader
  const used = playingInputs();
  const show = Object.keys(used).map(Number).filter(id => hot[id] && hot[id].on && !(now < hotSnooze[id]));
  if (show.length) hotGoodUntil = 0;
  else if (hotShown.some(id => used[id] && hot[id] && !hot[id].on)) hotGoodUntil = now + HOT_GOOD;   // it was turned down
  hotShown = show;
  drawHot(show, used, now < hotGoodUntil);
}
function drawHot(ids, used, good) {
  const on = view() !== 'settings' && (ids.length > 0 || good), el = $('#hot');
  document.body.classList.toggle('hot', on);
  el.classList.toggle('show', on);
  if (!on) return;   // keep the words while it slides away
  el.classList.toggle('good', !ids.length);
  $('#hotSteps').hidden = !ids.length;
  const put = (s, t) => { if ($(s).textContent !== t) $(s).textContent = t; };   // rewriting would make screen readers repeat it
  if (!ids.length) return put('#hotTitle', "That's better. If it's too quiet now, turn UP the faders here.");
  const names = ids.map(inName), dj = ids.length === 1 && /\b(dj|decks?|mixer)\b/i.test(names[0]);
  const zs = [...new Set(ids.flatMap(id => used[id]))].filter(visible);
  const known = ids.every(id => used[id].length);   // false if one is only heard through a mix
  put('#hotTitle', `${listNames(names)} ${ids.length > 1 ? 'are' : 'is'} coming in too loud`);
  put('#hotDown', dj ? 'Turn DOWN the DJ mixer' : `Turn DOWN ${listNames(names)} at the source`);
  put('#hotUp', 'Then turn UP ' + (zs.length && zs.length < 3 && known ? `the ${listNames(zs.map(zname))} fader${zs.length > 1 ? 's' : ''}` : 'the faders here'));
}
setInterval(hotTick, 250);
$('#hotX').onclick = () => {
  const until = performance.now() + HOT_SNOOZE;
  hotShown.forEach(id => { hotSnooze[id] = until; });
  hotShown = []; hotGoodUntil = 0;
  hotTick();
};
$('#hotLvl').innerHTML = HOT_OPTS.map(([v, t]) => `<option value="${v}">${t}</option>`).join('');

/* ---------- power ---------- */
function updatePower() {
  const st = ready ? regs['SYSTEM.STATUS.STATE'] : null;
  const bn = $('#banner');
  const lost = !ready && failCount > 1 && cached;
  bn.hidden = !(view() === 'main' && (lost || st === 'STANDBY' || st === 'STANDBY_FORCED'));
  $('#bannerText').textContent = lost ? UNREACHABLE
    : st === 'STANDBY_FORCED' ? 'Amplifier is in protection standby (overheating or a fault). Check the amp.'
    : 'Amplifier is in standby. It will wake when audio starts playing.';
  $('#wake').hidden = st !== 'STANDBY';   // not in protection standby, and not when the amp can't be reached at all
}
// Wake the amp from standby over the network (it stays reachable in the Audio and Network power modes).
$('#wake').onclick = () => {
  const b = $('#wake'); b.disabled = true; b.textContent = 'Waking…';
  cmd('POWER_ON')
    .then(() => cmd('GET SYSTEM.STATUS.STATE'))   // the new state also arrives by subscription; this makes sure
    .catch(fail)
    .finally(() => { b.disabled = false; b.textContent = 'Wake up'; updatePower(); });
};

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
  meterEls = null;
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
/* Save lights up only when the form differs from what was loaded (Demo applies at once, so
   it doesn't count). The page re-renders on every reconnect attempt: that must not wipe unsaved edits. */
const formState = () => JSON.stringify($$('#settingsView input:not(#demo):not(.netin), #settingsView select')
  .map(e => e.type === 'checkbox' ? e.checked : e.value));
let loadedForm = '';   // '' = not showing the settings page
/* Each field's value when the form was last filled in. Save writes only the fields that differ,
   on top of what's stored now, so changes saved on other screens meanwhile are kept. */
let orig = new WeakMap();
const fieldVal = el => el.type === 'checkbox' ? el.checked : el.value;
const changed = el => !!el && orig.has(el) && fieldVal(el) !== orig.get(el);
function recordOrig() { orig = new WeakMap(); $$('#settingsView input, #settingsView select').forEach(el => orig.set(el, fieldVal(el))); }
function markDirty() { $('#save').disabled = formState() === loadedForm; }
$('#settingsView').addEventListener('input', markDirty);
$('#settingsView').addEventListener('change', markDirty);

function renderSettings() {
  if (loadedForm && formState() !== loadedForm) { renderFound(); return; }   // keep the edits on screen
  const d = cfg.devices;
  $('#ip').value = cfg.ampIp || '';
  $('#ip').placeholder = d[0] ? 'Automatic: ' + d[0].ip : 'e.g. 192.168.1.50';
  $('#ttl').value = U().title || '';
  $('#hotLvl').value = hotSetting();
  $('#scan').hidden = !api; $('#apiNote').hidden = api;
  $('#demo').checked = demoMode;
  $('#ip').disabled = $('#scan').disabled = demoMode;
  $('#host').value = cfg.host || '';
  $('#hostSec').hidden = !api || demoMode;
  renderFound(); renderSettingsAmp(); renderWifi(); renderEth(); renderFw();
  loadedForm = formState(); recordOrig(); markDirty();
}
function renderWifi() {
  const w = cfg.wifi;
  $('#wifiSec').hidden = !api || demoMode || !w;
  if (!w) return;
  const sig = w.rssi > -60 ? 'strong' : w.rssi > -70 ? 'good' : w.rssi > -80 ? 'weak' : 'very weak';
  $('#wifiInfo').textContent = w.ssid ? `Connected to ${w.ssid} (${sig} signal) · ${w.ip} · http://${cfg.host}.local` : 'Not connected.';
  $('#apName').textContent = w.ap || 'ZoneControl';
}
/* Ethernet boards (PoE-P4): network status, and DHCP or a fixed IP. Kept out of the Save
   button: applying it restarts the controller, so it has its own hold-to-apply button. */
let ethMode = 'dhcp', ethShown = false;
function renderEth() {
  const e = cfg.eth;
  $('#ethSec').hidden = !api || demoMode || !e;
  if (!e) return;
  const link = !e.ok ? "The controller's Ethernet hardware didn't start."
    : !e.link ? 'No network cable detected.'
    : e.ip ? `Connected by cable (${e.speed} Mbit/s${e.full ? '' : ', half duplex'}) · ${e.ip} · http://${cfg.host}.local`
    : 'Cable connected, waiting for an address…';
  $('#ethInfo').textContent = link + (e.mode === 'static' ? ' · fixed IP' : e.ip ? ' · from DHCP' : '');
  if (ethShown && loadedForm) return;   // don't overwrite fields being edited
  ethShown = true;
  ethMode = e.mode === 'static' ? 'static' : 'dhcp';
  // Fixed-IP fields start from the saved values, or from what DHCP handed out
  $('#ethIp').value = e.sip || e.ip || '';
  $('#ethMask').value = e.mask || e.curMask || '';
  $('#ethGw').value = e.gw || e.curGw || '';
  $('#ethDns').value = e.dns || '';
  renderEthMode();
}
function renderEthMode() {
  $$('#ethMode button').forEach(b => b.classList.toggle('on', b.dataset.m === ethMode));
  $('#ethFields').hidden = ethMode !== 'static';
}
$$('#ethMode button').forEach(b => b.onclick = () => { ethMode = b.dataset.m; renderEthMode(); });
holdable($('#ethApply'), async () => {
  const v = id => $(id).value.trim();
  const f = {mode: ethMode, ip: v('#ethIp'), mask: v('#ethMask'), gw: v('#ethGw'), dns: v('#ethDns')};
  let r;   // the controller checks the addresses and says what's wrong
  try { r = await fetch('api/net', post(new URLSearchParams(f))); } catch (_) { return toast("Couldn't reach the controller.", true); }
  if (!r.ok) return toast((await r.text()) || "The controller didn't accept those settings.", true);
  // After the restart: a fixed IP is known; with DHCP the .local name is the way back.
  const url = ethMode === 'static' ? `http://${f.ip}/` : hostUrl(cfg.host);
  toast(`Restarting… this page will move to ${url}`);
  await sleep(4000);
  for (let i = 0; i < 20; i++) {
    if (await answers(url + 'api/config', 2500)) { location.href = url + '#settings'; return; }
    await sleep(1500);
  }
  toast(`The controller hasn't answered at ${url} yet. Try that address in a minute, or check the router's device list.`, true);
});
holdable($('#wifiForget'), async () => {
  try { await fetch('api/wifi/forget', post()); } catch (_) {}
  toast(`Restarting as Wi‑Fi hotspot ${(cfg.wifi && cfg.wifi.ap) || 'ZoneControl'}. Join it from a phone to choose the new network.`);
});
/* Firmware update: the file is checked here, sent to the controller (which checks it again and
   writes it to its spare partition), then the page waits for the restart and reloads. */
let fw = null, fwBusy = false;   // the chosen file: {data, ver}
function renderFw() {
  const o = cfg.ota;
  $('#fwSec').hidden = !api || demoMode || !o;
  if (!o || fwBusy) return;
  $('#fwInfo').textContent = `The controller is running v${cfg.fw}.` + (!o.max ? " It can't update over the network: choose a partition scheme with OTA in Arduino IDE and upload once by USB."
    : fw ? (fw.ver === cfg.fw ? ` The file is the same version.` : ` The file is v${fw.ver}.`) : '');
  $('#fwPick').hidden = !o.max;
  $('#fwGo').hidden = !fw; $('#fwKey').hidden = !fw || !o.key;
  if (fw) $('#fwGo').textContent = `Hold to install v${fw.ver}`;
  $('#fwBar').hidden = true;
}
function checkFw(buf) {   // returns {ver}, or throws a message for the user
  const b = new Uint8Array(buf), o = cfg.ota;
  if (b.length < 100000 || b[0] !== 0xE9 || new DataView(buf).getUint32(32, true) !== 0xABCD5432)
    throw new Error("That isn't a firmware file. Choose the one ending .ino.bin (not merged, bootloader or partitions).");
  const tag = new TextDecoder('latin1').decode(b).match(/PZC-FW\[([\w.-]+)\|(\w+)\]/);
  if (!tag) throw new Error("That file isn't Zone Control firmware (1.9 or later).");
  if (tag[2] !== o.board || (b[12] | b[13] << 8) !== o.chip) throw new Error('That firmware was built for a different board.');
  if (b.length > o.max) throw new Error("That firmware is too big for this board's partition scheme.");
  return {data: buf, ver: tag[1]};
}
$('#fwPick').onclick = () => $('#fwFile').click();
$('#fwFile').onchange = async e => {
  const f = e.target.files[0]; if (!f) return;
  try { fw = checkFw(await f.arrayBuffer()); } catch (err) { fw = null; toast(err.message, true); }
  e.target.value = '';   // so the same file can be picked again after rebuilding it
  renderFw();
};
const sendFw = (data, key, onProgress) => new Promise((resolve, reject) => {   // XHR, because fetch can't report upload progress
  const x = new XMLHttpRequest();
  x.open('POST', 'api/update');
  x.setRequestHeader('X-PZC', '1');
  if (key) x.setRequestHeader('X-PZC-Key', key);
  x.setRequestHeader('Content-Type', 'application/octet-stream');
  x.upload.onprogress = e => { if (e.lengthComputable) onProgress(e.loaded / e.total * 100); };
  x.onload = () => x.status === 200 ? resolve() : reject(new Error(x.responseText || "The controller didn't accept the update."));
  x.onerror = () => reject(new Error('The upload was interrupted. The controller is still on its old firmware; try again.'));
  x.send(data);
});
holdable($('#fwGo'), async () => {
  if (!fw || fwBusy) return;
  const want = fw.ver, boot = cfg.boot, say = t => { $('#fwInfo').textContent = t; };
  fwBusy = true;
  $('#fwPick').hidden = $('#fwGo').hidden = $('#fwKey').hidden = true;
  $('#fwBar').hidden = false; $('#fwBar').value = 0;
  say(`Sending v${want}… keep this page open.`);
  try {
    await sendFw(fw.data, $('#fwKey').value, p => { $('#fwBar').value = p; if (p >= 100) say('Checking the firmware…'); });
  } catch (e) { fwBusy = false; renderFw(); return toast(e.message, true); }
  say('Installed. The controller is restarting…');
  $('#fwBar').removeAttribute('value');   // indeterminate
  for (let i = 0; i < 60; i++) {
    await sleep(2000);
    let c; const ac = new AbortController(), t = setTimeout(() => ac.abort(), 3000);
    try { c = await (await fetch('api/config', {cache: 'no-store', signal: ac.signal})).json(); } catch (_) { continue; } finally { clearTimeout(t); }
    if (c.boot === boot) continue;   // hasn't restarted yet
    if (c.fw === want) { say(`Updated to v${want}. Reloading…`); await sleep(1200); location.reload(); return; }
    fwBusy = false; fw = null; cfg.fw = c.fw; cfg.boot = c.boot; renderFw();
    return toast(`v${want} didn't start properly, so the controller went back to v${c.fw}.`, true);
  }
  fwBusy = false; renderFw();
  toast("The controller hasn't come back yet. Wait a few minutes (it goes back to the old firmware if the new one can't get online), then reload this page.", true);
});
$('#demo').onchange = e => {
  setDemo(e.target.checked);
  toast(demoMode ? 'Demo mode on: simulated 8-zone amplifier' : 'Demo mode off');
  location.hash = '';
  connect();
};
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
  $('#info').textContent = 'Zone Control v' + APP_VERSION + (cfg.fw && cfg.fw !== APP_VERSION ? ' (controller firmware v' + cfg.fw + ')' : '') + ' · ' + (ready
    ? [regs['SYSTEM.DEVICE.MODEL_NAME'], 'firmware ' + (regs['SYSTEM.DEVICE.FIRMWARE'] || '?'), 'serial ' + (regs['SYSTEM.DEVICE.SERIAL'] || '?'),
       zones.length + ' zones', outs.length + ' outputs'].filter(Boolean).join(' · ')
      + (customOk ? '' : ' · Master fader levels are not shared between screens (the amp\'s CUSTOM1 field is already in use).')
    : 'Not connected to an amplifier.');
}
function renderFound() {
  const f = $('#found');
  if (!api) { f.innerHTML = ''; return; }
  const d = cfg.devices;
  f.innerHTML = cfg.scanning ? '<span class="muted">Searching…</span>'
    : d.length ? d.map(x => `<button class="dev" type="button" data-ip="${esc(x.ip)}">${esc(x.ip)} · ${esc(x.model || 'Amplifier')}<small>${esc(x.host || '')}</small></button>`).join('')
    : '<span class="muted">No amplifiers found yet.</span>';
  f.querySelectorAll('.dev').forEach(b => b.onclick = () => { $('#ip').value = b.dataset.ip; markDirty(); });
}
$('#scan').onclick = async () => {
  cfg.scanning = true; renderFound();
  await findAmps(15, true);
  cfg.scanning = false; renderFound();
};
/* Web address (mDNS name). The controller checks that no other device uses the name before it
   switches. "Does the new address answer?" is a no-cors fetch: it succeeds if anything replies. */
const hostOk = h => /^(?!-)[a-z0-9-]{1,63}(?<!-)$/.test(h);
const hostUrl = h => `http://${h}.local${location.port ? ':' + location.port : ''}/`;
async function answers(url, ms) {
  const ac = new AbortController(), t = setTimeout(() => ac.abort(), ms);
  try { await fetch(url, {mode: 'no-cors', cache: 'no-store', signal: ac.signal}); return true; }
  catch (_) { return false; } finally { clearTimeout(t); }
}
async function moveTo(h) {
  const url = hostUrl(h);
  toast(`Checking ${h}.local…`);
  for (let i = 0; ; i++) {   // the controller spends up to 2 s asking the network whether the name is free
    if (i === 10) return toast("The controller didn't confirm the new name. Reload this page to check it.", true);
    await sleep(1000);
    let c; try { c = await (await fetch('api/config', {cache: 'no-store'})).json(); } catch (_) { continue; }
    if (c.hostTaken === h) { toast(`${h}.local is already used by another device on the network. Choose another name.`, true); loadedForm = ''; return render(); }
    if (c.host === h) { cfg.host = h; break; }
  }
  toast(`Moving to ${url}…`);
  for (let i = 0; i < 8; i++) {   // the new name can take a few seconds to reach this device
    if (await answers(url + 'api/config', 2500)) { location.href = url + '#settings'; return; }
    await sleep(1000);
  }
  toast(`Saved. This device can't reach ${url} yet; it may not support .local names. The controller is still at http://${(cfg.wifi && cfg.wifi.ip) || (cfg.eth && cfg.eth.ip) || location.host}/.`, true);
}

$('#save').onclick = async () => {
  const newHost = $('#host').value.trim().toLowerCase().replace(/\.local\.?$/, '');
  const hostChanged = api && !demoMode && changed($('#host')) && newHost !== cfg.host;
  if (hostChanged && !hostOk(newHost)) return toast('Web address: use letters, digits and hyphens (up to 63), not starting or ending with a hyphen.', true);
  const usedIp = cfg.ampIp || '';
  // Start from what's stored now: another screen may have saved since this form was filled in.
  if (api && !demoMode) {
    try { await loadCfg(); } catch (_) { return toast("Couldn't reach the controller. Nothing was saved.", true); }
  }
  // The new settings are built on a copy, and only take effect once they're stored.
  const u = JSON.parse(JSON.stringify(U()));
  const zc = z => ((u.zones = u.zones || {})[z] = u.zones[z] || {});
  const ic = id => ((u.inputs = u.inputs || {})[id] = u.inputs[id] || {});
  const ip = changed($('#ip')) ? $('#ip').value.trim() : (cfg.ampIp || '');
  if (changed($('#ttl'))) u.title = $('#ttl').value.trim();
  if (changed($('#hotLvl'))) u.hot = $('#hotLvl').value;
  const ampCmds = [];
  $$('#zoneRows tr[data-z]').forEach(tr => {
    const z = tr.dataset.z;
    const show = $('.zs', tr); if (changed(show)) zc(z).hide = !show.checked;
    const capEl = $('.zc', tr);
    if (changed(capEl)) { const v = capEl.value.trim(), c = zc(z); if (v === '' || !isFinite(parseFloat(v))) delete c.cap; else c.cap = clamp(parseFloat(v), -80, 0); }
    const nEl = $('.zn', tr), n = nEl.value.replace(/"/g, '').trim().slice(0, 32);
    if (changed(nEl) && !nEl.disabled && n && n !== regs[`ZONE-${z}.NAME`]) ampCmds.push([`ZONE-${z}.NAME`, `"${n}"`, n]);
  });
  $$('#inRows tr[data-i]').forEach(tr => { const el = $('.is', tr); if (changed(el)) ic(tr.dataset.i).hide = !el.checked; });
  if (ready) {
    [['#pMode', 'SETUP.POWER.POWER_ON'], ['#pStandby', 'SETUP.POWER.STANDBY_TIME'], ['#pMute', 'SETUP.POWER.MUTE_TIME']].forEach(([sel, r]) => {
      const v = $(sel).value;
      if (changed($(sel)) && v !== '' && v !== regs[r]) ampCmds.push([r, v, v]);
    });
  }
  // Nothing has changed yet if this fails, and the form keeps the edits so Save can be tried again.
  try { await saveCfg(hostChanged && newHost, ip, u); } catch (e) { return toast(e.message, true); }
  cfg.ampIp = ip;
  if (demoMode) demoUi = u; else cfg.ui = u;
  // shown as saved straight away; the amp's answer, or a failure, corrects them
  ampCmds.forEach(([r, arg, v]) => { regs[r] = v; cmd(`SET ${r} ${arg}`).then(() => cmd('GET ' + r).catch(() => {}), e => fail(e, 'GET ' + r)); });
  toast('Settings saved');
  loadedForm = '';   // stay on Settings: re-render from what was saved, so Save greys out and Back needs no question
  if (cfg.ampIp !== usedIp || !wsOpen) connect(); else render();
  if (hostChanged) moveTo(newHost);
};
// Back with unsaved changes asks first (Save is lit only when something changed).
$('#setBack').onclick = e => {
  if ($('#save').disabled) return;
  e.preventDefault();
  $('#leave').returnValue = '';
  $('#leave').showModal();
};
$('#leave').onclose = () => { if ($('#leave').returnValue === 'yes') location.hash = ''; };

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
/* ---------- scroll wheel ---------- */
const WHEEL_GAIN = 1.5;   // content moves this much faster than the finger
const overflows = () => $('#main').scrollWidth > $('#main').clientWidth + 2;
function updateWheel() {
  const m = $('#main'), w = $('#wheel');
  w.hidden = !(view() === 'main' && overflows());
  w.style.setProperty('--kx', (-m.scrollLeft / WHEEL_GAIN).toFixed(1) + 'px');
}
(() => {
  const w = $('#wheel'), m = $('#main');
  let raf = 0;
  const cards = () => $$('#zones .zone');
  const firstCard = () => {   // index of the card nearest the left edge
    const left = m.getBoundingClientRect().left + 16; let best = 0, bd = 1e9;
    cards().forEach((c, i) => { const d = Math.abs(c.getBoundingClientRect().left - left); if (d < bd) { bd = d; best = i; } });
    return best;
  };
  const snap = () => {
    const cs = cards(); if (!cs.length) return;
    const c = cs[firstCard()], max = m.scrollWidth - m.clientWidth;
    const target = clamp(m.scrollLeft + c.getBoundingClientRect().left - m.getBoundingClientRect().left - 16, 0, max);
    m.scrollTo({left: target, behavior: 'smooth'});
  };

  // Drag-to-scroll with momentum for the fader area itself (content follows the finger).
  let lastX = 0, lastT = 0, vel = 0;
  const dragStart = x => { cancelAnimationFrame(raf); lastX = x; lastT = performance.now(); vel = 0; };
  const dragMove = x => {
    const now = performance.now(), dx = x - lastX, dt = Math.max(1, now - lastT);
    m.scrollLeft -= dx;
    vel = 0.75 * (dx / dt) + 0.25 * vel;
    lastX = x; lastT = now;
  };
  const dragEnd = () => {   // keep moving after release, slowing down, then settle on a card
    let v = performance.now() - lastT > 80 ? 0 : vel * 16;
    const step = () => {
      const before = m.scrollLeft;
      m.scrollLeft -= v; v *= 0.93;
      if (Math.abs(v) < 0.5 || m.scrollLeft === before) return snap();
      raf = requestAnimationFrame(step);
    };
    raf = requestAnimationFrame(step);
  };

  // The wheel turns in notches: each notch moves exactly one fader. A notch is one
  // fader's width of knurl (content moves WHEEL_GAIN times faster), so the knurl stays under the finger.
  const stops = () => {   // scroll position that puts each card at the left, up to the first that reaches the end
    const max = m.scrollWidth - m.clientWidth, base = m.scrollLeft - m.getBoundingClientRect().left - 16, out = [];
    for (const c of cards()) { const x = clamp(base + c.getBoundingClientRect().left, 0, max); out.push(x); if (x >= max - 1) break; }
    return out;
  };
  let wid = null, wx0 = 0, wi0 = 0, wi = 0, notch = 40, wstops = [];
  w.addEventListener('pointerdown', e => {
    if (wid !== null) return;
    wid = e.pointerId; w.setPointerCapture(wid); w.classList.add('active');
    cancelAnimationFrame(raf);
    wstops = stops(); if (!wstops.length) return;
    notch = Math.max(24, ((wstops[1] ?? wstops[0] + 100) - wstops[0]) / WHEEL_GAIN);
    wx0 = e.clientX; wi0 = wi = Math.min(firstCard(), wstops.length - 1);
  });
  w.addEventListener('pointermove', e => {
    if (e.pointerId !== wid || !wstops.length) return;
    const i = clamp(wi0 - Math.round((e.clientX - wx0) / notch), 0, wstops.length - 1);   // drag right = earlier faders, like the cards
    if (i === wi) return;
    wi = i;
    m.scrollTo({left: wstops[i], behavior: 'smooth'});
  });
  const wend = e => { if (e.pointerId !== wid) return; wid = null; w.classList.remove('active'); };
  w.addEventListener('pointerup', wend); w.addEventListener('pointercancel', wend);
  w.addEventListener('wheel', e => { e.preventDefault(); m.scrollLeft += (Math.abs(e.deltaX) > Math.abs(e.deltaY) ? e.deltaX : e.deltaY); }, {passive: false});

  // the fader area: drag sideways on a card or an empty fader rail (not knobs or buttons)
  let mid = null, sx = 0, sy = 0, dragging = false;
  m.addEventListener('pointerdown', e => {
    if (mid !== null || view() !== 'main' || !overflows()) return;
    if (e.target.closest('.fader.active')) return;   // a fader knob was grabbed
    if (e.target.closest('button, select, .srcbtn')) return;   // Mute, source and other buttons never scroll
    mid = e.pointerId; sx = e.clientX; sy = e.clientY; dragging = false;
  });
  m.addEventListener('pointermove', e => {
    if (e.pointerId !== mid) return;
    if (!dragging) {
      const dx = e.clientX - sx, dy = e.clientY - sy;
      if (Math.abs(dx) < 8 || Math.abs(dx) < Math.abs(dy)) return;
      dragging = true;
      try { m.setPointerCapture(mid); } catch (_) {}
      $$('.hold.pressing').forEach(b => b.dispatchEvent(new PointerEvent('pointercancel', {pointerId: mid})));
      if (document.activeElement && document.activeElement.blur) document.activeElement.blur();
      dragStart(sx);
    }
    dragMove(e.clientX);
  });
  const mend = e => {
    if (e.pointerId !== mid) return;
    mid = null;
    if (!dragging) return;
    dragging = false;
    dragEnd();
    // swallow the click that would otherwise follow a drag (e.g. on "Change all")
    const stop = ev => { ev.stopPropagation(); ev.preventDefault(); };
    window.addEventListener('click', stop, {capture: true, once: true});
    setTimeout(() => window.removeEventListener('click', stop, {capture: true}), 50);
  };
  m.addEventListener('pointerup', mend); m.addEventListener('pointercancel', mend);

  m.addEventListener('scroll', () => { w.style.setProperty('--kx', (-m.scrollLeft / WHEEL_GAIN).toFixed(1) + 'px'); }, {passive: true});
  window.addEventListener('resize', () => requestAnimationFrame(updateWheel));
})();

$('#ver').textContent = 'v' + APP_VERSION;
// Belt and braces for iOS: no text selection starting anywhere on the control surface.
['#main', '#inputs', '#wheel'].forEach(s => $(s).addEventListener('selectstart', e => e.preventDefault()));

window.addEventListener('hashchange', async () => {
  render();
  if (view() !== 'settings' || !api || demoMode) return;
  // Saving writes every shared setting, so start from what other screens have saved since this page loaded.
  const ip = cfg.ampIp;
  try { await loadCfg(); } catch (_) { return; }
  if (cfg.ampIp === ip) render(); else connect();
});
document.addEventListener('visibilitychange', () => {
  if (document.hidden) setDyn(false);          // stop meter traffic while the screen is off
  else if (!wsOpen) connect();
  else { cmd('GET SYSTEM.STATUS.STATE', null, 1500).catch(() => {}); setDyn(true); }   // a connection that died during sleep is spotted within 1.5 s and reconnects
});

(async () => {
  await firstLoadCfg();
  if (!demoMode && api && !cfg.ampIp && !cfg.devices.length) {   // nothing known yet: give the ESP32 a moment to search
    status('Searching for amplifiers…');
    await findAmps(6);
  }
  if (!demoMode && !cfg.ampIp && !cfg.devices.length) location.hash = '#settings';
  render();
  connect();
})();
</script>
</body>
</html>
)pzpage";

static const char WIFI_HTML[] PROGMEM = R"pzpage(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="theme-color" content="#111315">
<title>Zone Control Wi‑Fi setup</title>
<style>
:root{--bg:#111315;--card:#1b1e21;--card2:#23272b;--line:#2c3137;--text:#e9ecef;--muted:#8a939b;--accent:#6f5fe0;--ok:#3ccf7a;--danger:#ff6b6b}
*{touch-action:manipulation;box-sizing:border-box}
[hidden]{display:none!important}
html,body{margin:0;background:var(--bg);color:var(--text);font:16px/1.4 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;-webkit-tap-highlight-color:transparent}
button,input{font:inherit;color:inherit}
main{max-width:480px;margin:0 auto;padding:24px 16px 40px}
h1{font-size:24px;margin:0 0 6px}
h2{font-size:15px;margin:0;color:var(--muted);font-weight:600;text-transform:uppercase;letter-spacing:.06em}
.sub{color:var(--muted);margin:0 0 20px}
.head{display:flex;align-items:center;justify-content:space-between;margin:0 0 8px}
.link{background:none;border:0;color:#a99bff;font-weight:600;padding:8px 0;cursor:pointer}
.list{display:flex;flex-direction:column;gap:6px}
.item{display:flex;align-items:center;gap:12px;width:100%;min-height:52px;padding:10px 14px;border-radius:12px;border:1px solid var(--line);background:var(--card);text-align:left;cursor:pointer}
.item:active{background:var(--card2)}
.item .name{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;font-weight:600}
.other{margin-top:6px;color:var(--muted);font-weight:600}
.bars{display:flex;align-items:flex-end;gap:2px;height:16px;flex:none}
.bars i{display:block;width:4px;border-radius:1px;background:#3a4047}
.bars i:nth-child(1){height:25%}.bars i:nth-child(2){height:50%}.bars i:nth-child(3){height:75%}.bars i:nth-child(4){height:100%}
.bars i.on{background:var(--text)}
.lock{flex:none;width:14px;height:14px;color:var(--muted)}
.card{background:var(--card);border:1px solid var(--line);border-radius:14px;padding:16px;margin-bottom:16px}
label{display:block;font-weight:600;margin-bottom:14px}
input{display:block;width:100%;height:48px;margin-top:6px;padding:0 12px;border-radius:10px;border:1px solid var(--line);background:var(--card2);font-size:16px}
.pw{display:flex;gap:8px;align-items:flex-end}.pw input{flex:1}
.pw button{flex:none;height:48px;padding:0 12px;border-radius:10px;border:1px solid var(--line);background:var(--card2);cursor:pointer}
.row{display:flex;gap:10px;justify-content:flex-end;margin-top:4px}
.btn{height:48px;padding:0 20px;border-radius:10px;border:0;background:var(--accent);color:#fff;font-weight:600;cursor:pointer}
.btn.ghost{background:var(--card2);border:1px solid var(--line);color:var(--text)}
.btn:disabled{opacity:.5}
.muted{color:var(--muted)}
.result h3{margin:0 0 8px;font-size:18px}
.result p{margin:6px 0}
.result.ok{border-color:#235c3a}.result.ok h3{color:var(--ok)}
.result.bad{border-color:#6b2a2a}.result.bad h3{color:var(--danger)}
.addr{display:block;margin:8px 0;padding:10px 12px;border-radius:10px;background:var(--card2);font-family:ui-monospace,Menlo,monospace;font-size:17px;-webkit-user-select:all;user-select:all;word-break:break-all}
.spin{display:inline-block;width:16px;height:16px;margin-right:8px;vertical-align:-3px;border:2px solid #555;border-top-color:var(--text);border-radius:50%;animation:s 1s linear infinite}
@keyframes s{to{transform:rotate(360deg)}}
.foot{color:var(--muted);font-size:13px;margin-top:24px;text-align:center}
</style>
</head>
<body>
<main>
  <h1>Zone Control</h1>
  <p class="sub">Choose the Wi‑Fi network for this controller. It must be the same network as the amplifier. The password is stored only on the controller.</p>

  <div id="result" class="card result" hidden></div>

  <section id="pick">
    <div class="head"><h2>Networks</h2><button id="rescan" class="link" type="button">Search again</button></div>
    <div id="list" class="list"><p class="muted"><span class="spin"></span>Searching…</p></div>
    <button id="other" class="item other" type="button">Other network…</button>
  </section>

  <form id="form" class="card" hidden autocomplete="off">
    <label>Network name
      <input id="ssid" maxlength="32" autocapitalize="none" autocorrect="off" spellcheck="false">
    </label>
    <label id="pwRow">Password
      <span class="pw"><input id="pass" type="password" maxlength="64" autocapitalize="none" autocorrect="off" spellcheck="false"><button id="show" type="button">Show</button></span>
    </label>
    <div class="row"><button id="back" class="btn ghost" type="button">Back</button><button id="go" class="btn" type="submit">Connect</button></div>
  </form>

  <p class="foot" id="foot"></p>
</main>
<script>
'use strict';
const $ = s => document.querySelector(s);
const esc = s => String(s ?? '').replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const LOCK = '<svg class="lock" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" aria-label="Password protected"><rect x="5" y="11" width="14" height="10" rx="2"/><path d="M8 11V8a4 4 0 0 1 8 0v3"/></svg>';
let nets = [], info = {}, scanTimer = null, pollTimer = null;

const bars = r => r > -60 ? 4 : r > -67 ? 3 : r > -75 ? 2 : 1;
function show(which) {   // 'pick' | 'form' | 'none'
  $('#pick').hidden = which !== 'pick';
  $('#form').hidden = which !== 'form';
}
function result(kind, html) {
  const r = $('#result');
  r.className = 'card result' + (kind ? ' ' + kind : '');
  r.innerHTML = html; r.hidden = !html;
}

async function scan(refresh) {
  clearTimeout(scanTimer);
  if (refresh) $('#list').innerHTML = '<p class="muted"><span class="spin"></span>Searching…</p>';
  try {
    const r = await fetch('/wifi/scan' + (refresh ? '?refresh=1' : ''), {cache: 'no-store'});
    const j = await r.json();
    nets = j.networks || [];
    if (nets.length || !j.scanning) renderList();
    if (j.scanning) scanTimer = setTimeout(() => scan(false), 1500);
  } catch (e) {
    scanTimer = setTimeout(() => scan(false), 3000);
  }
}
function renderList() {
  $('#list').innerHTML = nets.length ? nets.map((n, i) => {
    const b = bars(n.rssi);
    return `<button class="item" type="button" data-i="${i}">
      <span class="name">${esc(n.ssid)}</span>${n.open ? '' : LOCK}
      <span class="bars" aria-label="Signal ${b} of 4">${[1,2,3,4].map(k => `<i class="${k <= b ? 'on' : ''}"></i>`).join('')}</span></button>`;
  }).join('') : '<p class="muted">No networks found. Only 2.4 GHz networks are visible to the controller.</p>';
}
$('#list').onclick = e => {
  const b = e.target.closest('.item'); if (!b) return;
  const n = nets[+b.dataset.i];
  openForm(n.ssid, n.open);
};
$('#other').onclick = () => openForm('', false);
$('#rescan').onclick = () => scan(true);
$('#back').onclick = () => { show('pick'); };
$('#show').onclick = () => {
  const p = $('#pass'); p.type = p.type === 'password' ? 'text' : 'password';
  $('#show').textContent = p.type === 'password' ? 'Show' : 'Hide';
};
function openForm(ssid, open) {
  result('', '');
  $('#ssid').value = ssid; $('#ssid').readOnly = !!ssid;
  $('#pass').value = ''; $('#pwRow').hidden = open;
  show('form');
  (ssid ? (open ? $('#go') : $('#pass')) : $('#ssid')).focus();
}

$('#form').onsubmit = async e => {
  e.preventDefault();
  const box = $('#ssid'), ssid = box.readOnly ? box.value : box.value.trim();   // a picked name may really start or end with a space
  const pass = $('#pwRow').hidden ? '' : $('#pass').value;
  if (!ssid) return box.focus();
  if (pass && (pass.length < 8 || pass.length > 64)) { result('bad', '<h3>Check the password</h3><p>Wi‑Fi passwords are 8 to 64 characters.</p>'); return; }
  $('#go').disabled = true;
  try {
    const r = await fetch('/wifi/save', {method: 'POST', headers: {'X-PZC': '1'}, body: new URLSearchParams({ssid, pass})});
    if (!r.ok) throw new Error(await r.text());
  } catch (err) {
    $('#go').disabled = false;
    result('bad', `<h3>Couldn't start</h3><p>${esc(err.message)}</p>`);
    return;
  }
  $('#go').disabled = false;
  show('none');
  result('', `<p><span class="spin"></span>Connecting to <b>${esc(ssid)}</b>…</p>`);
  poll(0, 0);
};

/* After a successful connection the controller's hotspot may move to the router's
   Wi-Fi channel, which can briefly disconnect this phone. Repeated failures to reach
   the controller therefore usually mean success. */
async function poll(n, misses) {
  clearTimeout(pollTimer);
  let s;
  try { s = await (await fetch('/wifi/status', {cache: 'no-store'})).json(); info = s; misses = 0; }
  catch (e) {
    if (++misses >= 4) {
      result('', `<h3>Lost contact with the controller</h3>
        <p>That usually means it has joined the network. Rejoin your usual Wi‑Fi and open:</p>
        <span class="addr">http://${esc(info.host || 'zonecontrol')}.local</span>
        <p class="muted">If it isn't there after a minute, rejoin <b>${esc(info.ap || 'the ZoneControl hotspot')}</b> and try again.</p>`);
      return;
    }
    pollTimer = setTimeout(() => poll(n + 1, misses), 1500);
    return;
  }
  if (s.state === 'connecting' && n < 40) { pollTimer = setTimeout(() => poll(n + 1, misses), 1000); return; }
  showState(s);
}
function showState(s) {
  $('#foot').textContent = s.ap ? `This controller: ${s.ap}` : '';
  if (s.state === 'connected') {
    show('none');
    result('ok', `<h3>Connected to ${esc(s.ssid)}</h3>
      <p>Now rejoin your usual Wi‑Fi network and open either of these in your browser:</p>
      <span class="addr">http://${esc(s.host)}.local</span>
      <span class="addr">http://${esc(s.message)}</span>
      <p class="muted">Tip: add the page to your home screen. This hotspot will close by itself shortly.</p>
      <p><button class="link" type="button" id="again">Choose a different network</button></p>`);
    $('#again').onclick = () => { result('', ''); show('pick'); scan(true); };
  } else if (s.state === 'failed') {
    result('bad', `<h3>Couldn't connect to ${esc(s.ssid)}</h3><p>${esc(s.message)}</p><p class="muted">Check the password and try again.</p>`);
    show('pick'); scan(true);
  } else if (s.state === 'connecting') {
    result('', `<p>Still trying to connect to <b>${esc(s.ssid)}</b>. Check the password and try again if nothing happens.</p>`);
    show('pick'); scan(false);
  } else {
    result('', '');
    show('pick'); scan(false);
  }
}

(async () => {
  try { info = await (await fetch('/wifi/status', {cache: 'no-store'})).json(); } catch (e) {}
  if (info.state === 'connecting') { show('none'); result('', `<p><span class="spin"></span>Connecting to <b>${esc(info.ssid)}</b>…</p>`); poll(0, 0); }
  else showState(info);
})();
</script>
</body>
</html>
)pzpage";
