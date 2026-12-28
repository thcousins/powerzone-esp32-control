// Browser scenarios for the control page and the Wi-Fi setup page: each runs in its own headless
// Chrome, in parallel, against a fake controller and fake amplifiers. Takes about a minute.
//   node tools/test_browser.mjs [web dir] [scenario,scenario]
// Finds Chrome at its usual place on macOS, Windows or Linux; set CHROME to use another.
import http from 'node:http'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import {spawn} from 'node:child_process';
const WEB = process.argv[2] || new URL('../web', import.meta.url).pathname;
const CHROME = process.env.CHROME || {darwin: '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome',
  win32: 'C:\\Program Files\\Google\\Chrome\\Application\\chrome.exe'}[process.platform] || 'google-chrome';
const html = fs.readFileSync(WEB + '/index.html', 'utf8');
const AMP = '10.0.0.9', NEW = '10.0.0.10';
const HEAD = `<script>window.T={up:{},hang:false,errs:[],sets:0,mk:null,t0:performance.now()};
addEventListener('error',e=>T.errs.push(e.message));addEventListener('unhandledrejection',e=>T.errs.push('rej '+(e.reason&&e.reason.message)));
const _si=Storage.prototype.setItem;Storage.prototype.setItem=function(k,v){if(k==='pzsnap')T.sets++;return _si.call(this,k,v)};
window.WebSocket=function(u){const ip=u.slice(5).split('/')[0];T.last=ip;
 if(T.up[ip]){const s=new DemoSocket();s.hf=s.handle;s.handle=c=>(T.mk&&T.mk(ip,c,s))||s.hf(c);return s}
 const s={readyState:0,send(){},close(){if(s.readyState<3){s.readyState=3;setTimeout(()=>s.onclose&&s.onclose(),5)}}};
 T.tries=(T.tries||0)+1;if(!T.hang)setTimeout(()=>s.close(),30);return s};
T.sleep=ms=>new Promise(r=>setTimeout(r,ms));T.until=async(f,ms)=>{const t=performance.now();while(performance.now()-t<ms){try{if(f())return true}catch(e){}await T.sleep(100)}return false};
T.st=()=>document.querySelector('#statusText').textContent;T.ctl=o=>fetch('/ctl',{method:'POST',body:JSON.stringify(o)});
const pe=(el,t,x,y,id=1)=>el.dispatchEvent(new PointerEvent(t,{bubbles:true,cancelable:true,pointerId:id,clientX:x,clientY:y}));T.pe=pe;
</script>`;
const wifi = fs.readFileSync(WEB + '/wifi.html', 'utf8');
const S = {
 wifiSpace: [{wifi:true}, `await T.until(()=>document.querySelector('#list .item'),5000);document.querySelector('#list .item').click();document.querySelector('#pass').value='password1';document.querySelector('#go').click();
   await T.sleep(500);const s=await(await fetch('/saved')).json();return [s==='Venue '&&!document.querySelector('#pick').textContent.includes('undefined'),JSON.stringify(s)];`],
 rediscover: [{devices:[{ip:AMP}]}, `
   await T.until(()=>/No amplifier|Can.t reach/.test(T.st())&&T.scans!==0,14000);await T.sleep(9000);
   T.up['${NEW}']=true;await T.ctl({found:[{ip:'${NEW}'}]});
   const ok=await T.until(()=>/^Connected/.test(T.st()),42000);return [ok,T.st()+' via '+T.last];`],
 lateAmp: [{devices:[]}, `await T.until(()=>/No amplifier/.test(T.st()),12000);T.up['${NEW}']=true;await T.ctl({found:[{ip:'${NEW}'}]});
   return [await T.until(()=>/^Connected/.test(T.st()),25000),T.st()];`],
 ampError: [{ampIp:AMP}, `T.up['${AMP}']=true;let n=0;T.mk=(ip,c)=>c==='GET ZONE.COUNT'&&n++<1?['#'+c+'|E999: busy']:null;
   await T.until(()=>n>0,8000);return [await T.until(()=>/^Connected/.test(T.st()),12000),T.st()];`],
 switchAmp: [{ampIp:AMP}, `T.up['${AMP}']=T.up['${NEW}']=true;T.mk=(ip,c)=>c==='GET IN-*.NAME'&&ip==='${AMP}'?['+IN-104.NAME "Old amp only"','+IN-100.NAME "S"','*'+c]:null;
   await T.until(()=>/^Connected/.test(T.st()),8000);const a=allInputs().includes(104);cfg.ampIp='${NEW}';connect();await T.sleep(300);await T.until(()=>/^Connected/.test(T.st()),8000);
   return [a&&!allInputs().includes(104),'inputs after switch: '+allInputs()];`],
 cfgBlip: [{ampIp:AMP,failCfg:1}, `T.up['${AMP}']=true;return [await T.until(()=>api&&/^Connected/.test(T.st()),12000),'api='+api+' '+T.st()];`],
 snapWrites: [{ampIp:AMP}, `T.up['${AMP}']=true;await T.until(()=>/^Connected/.test(T.st()),8000);await T.sleep(3000);const n=T.sets;await T.sleep(21000);return [T.sets-n===0,(T.sets-n)+' idle writes in 21 s'];`],
 staleSave: [{ampIp:AMP,ui:'{}'}, `T.up['${AMP}']=true;await T.until(()=>/^Connected/.test(T.st()),8000);await T.ctl({ui:'{"zones":{"A":{"cap":-10}}}'});
   location.hash='#settings';await T.until(()=>document.querySelector('#zoneRows tr[data-z=A] .zc')?.value==='-10',5000);document.querySelector('#ttl').value='New';document.querySelector('#ttl').dispatchEvent(new Event('input',{bubbles:true}));document.querySelector('#save').click();await T.sleep(800);
   const u=(await(await fetch('/api/config')).json()).ui;return [/"cap":-10/.test(u)&&/New/.test(u),u];`],
 hang: [{ampIp:AMP}, `T.hang=true;return [await T.until(()=>T.tries>=2,20000),'tries '+T.tries];`],
 demoWifi: [{ampIp:AMP}, `setDemo(true);connect();await T.until(()=>/^Connected/.test(T.st()),8000);location.hash='#settings';await T.sleep(600);return [document.querySelector('#wifiSec').hidden,'wifi section hidden='+document.querySelector('#wifiSec').hidden];`],
 pressRender: [{ampIp:AMP}, `T.up['${AMP}']=true;await T.until(()=>/^Connected/.test(T.st()),8000);const b=document.querySelector('.zone[data-z=A] .mute');
   T.pe(b,'pointerdown',5,5);scheduleRender();await T.sleep(150);const live=document.querySelector('.zone[data-z=A] .mute');T.pe(live,'pointerup',5,5);await T.sleep(700);
   return [regs['ZONE-A.MUTE']==='0','mute after short tap='+regs['ZONE-A.MUTE']];`],
 lateSave: [{ampIp:AMP,ui:'{}'}, `T.up['${AMP}']=true;await T.until(()=>/^Connected/.test(T.st()),8000);
   location.hash='#settings';await T.until(()=>document.querySelector('#zoneRows tr[data-z=A] .zc'),5000);await T.sleep(500);
   await T.ctl({ui:'{"zones":{"A":{"cap":-10}}}'});   // another screen saves while this one has Settings open
   document.querySelector('#ttl').value='New';document.querySelector('#ttl').dispatchEvent(new Event('input',{bubbles:true}));document.querySelector('#save').click();
   await T.until(()=>/Settings saved/.test(document.querySelector('#toast').textContent),5000);
   const u=(await(await fetch('/api/config')).json()).ui;return [/"cap":-10/.test(u)&&/New/.test(u),u];`],
 saveFail: [{ampIp:AMP,ui:'{}',failSave:1}, `T.up['${AMP}']=true;await T.until(()=>/^Connected/.test(T.st()),8000);
   location.hash='#settings';await T.until(()=>document.querySelector('#ttl'),5000);await T.sleep(500);
   const t=document.querySelector('#ttl');t.value='New';t.dispatchEvent(new Event('input',{bubbles:true}));document.querySelector('#save').click();
   await T.until(()=>/couldn.t store/.test(document.querySelector('#toast').textContent),5000);
   const kept=cfg.ui.title!=='New'&&t.value==='New'&&!document.querySelector('#save').disabled;
   document.querySelector('#save').click();await T.until(()=>/Settings saved/.test(document.querySelector('#toast').textContent),5000);
   const u=(await(await fetch('/api/config')).json()).ui;return [kept&&/New/.test(u)&&cfg.ui.title==='New','unchanged after failure='+kept+', stored after retry: '+u];`],
 scanBackoff: [{devices:[]}, `const ok=await (async()=>{const t0=performance.now();while(performance.now()-t0<80000){const n=(await(await fetch('/scans')).json()).length;if(n>=3)return true;await T.sleep(500)}return false})();
   const s=await(await fetch('/scans')).json(),g=s.slice(1).map((t,i)=>Math.round((t-s[i])/1000));return [ok&&g[1]>=30&&g[1]>g[0],'seconds between searches: '+g.join(', ')];`],
 searchForce: [{ampIp:AMP}, `T.up['${AMP}']=true;await T.until(()=>/^Connected/.test(T.st()),8000);location.hash='#settings';await T.until(()=>document.querySelector('#scan'),5000);await T.sleep(300);
   document.querySelector('#scan').click();await T.sleep(1500);const b=await(await fetch('/scanBodies')).json();return [b.some(x=>/force=1/.test(x)),'search bodies: '+JSON.stringify(b)];`],
 ampSettings: [{ampIp:AMP}, `setDemo(true);connect();await T.until(()=>/^Connected/.test(T.st()),8000);location.hash='#settings';await T.until(()=>document.querySelector('#zoneRows tr[data-z=A] .zn:not([disabled])'),5000);await T.sleep(300);
   const n=document.querySelector('#zoneRows tr[data-z=A] .zn');n.value='Bar';n.dispatchEvent(new Event('input',{bubbles:true}));
   demoRegs['ZONE-B.NAME']='Renamed elsewhere';regs['ZONE-B.NAME']='Renamed elsewhere';   // another screen renamed zone B meanwhile
   const p=document.querySelector('#pStandby');const other=[...p.options].map(o=>o.value).find(v=>v&&v!==p.value);p.value=other;p.dispatchEvent(new Event('change',{bubbles:true}));
   document.querySelector('#save').click();await T.sleep(1500);
   return [demoRegs['ZONE-A.NAME']==='Bar'&&demoRegs['ZONE-B.NAME']==='Renamed elsewhere'&&demoRegs['SETUP.POWER.STANDBY_TIME']===other,'A='+demoRegs['ZONE-A.NAME']+' B='+demoRegs['ZONE-B.NAME']+' standby='+demoRegs['SETUP.POWER.STANDBY_TIME']+' (wanted '+other+')'];`],
 regress: [{ampIp:AMP}, `setDemo(true);connect();const r=[];await T.until(()=>/^Connected/.test(T.st()),8000);await T.sleep(500);
   const q=s=>document.querySelector(s);r.push(['cards',document.querySelectorAll('.zone').length===9]);
   const f=q('.zone[data-z=B] .fader');f.setPointerCapture=()=>{};const t=q('.zone[data-z=B] .thumb').getBoundingClientRect(),y=t.top+t.height/2;
   T.pe(f,'pointerdown',t.left+5,y);T.pe(f,'pointermove',t.left+5,y-40);T.pe(f,'pointerup',t.left+5,y-40);await T.sleep(400);r.push(['fader sent',parseFloat(demoRegs['ZONE-B.GAIN'])>-22]);
   const hold=async e=>{T.pe(e,'pointerdown',5,5);await T.sleep(650);T.pe(e,'pointerup',5,5);await T.sleep(100)};
   await hold(q('.zone[data-z=A] .mute'));r.push(['mute',demoRegs['ZONE-A.MUTE']==='1']);
   await hold(q('.zone.master .mute'));r.push(['mute all',demoRegs['ZONE-C.MUTE']==='1']);await hold(q('.zone.master .mute'));r.push(['unmute keeps A muted',demoRegs['ZONE-A.MUTE']==='1'&&demoRegs['ZONE-C.MUTE']==='0']);
   setMaster(0.5/1.2,true);saveMaster();await T.sleep(900);r.push(['master saved',/m:0\\.500/.test(demoRegs['SETUP.SYSTEM.CUSTOM1'])]);
   q('.allbtn').click();q('#mList button[data-v="200"]').click();await hold(q('#mOk'));await T.sleep(300);r.push(['change all',demoRegs['ZONE-D.PRIMARY_SRC']==='200']);
   r.push(['meters',Object.keys(meters).length>8]);
   for(const id of [103])regs['ZONE-A.PRIMARY_SRC']=String(id);peaks={};r.push(['hot',await T.until(()=>{peaks['IN-103.DYN.SIGNAL']=2;return document.querySelector('#hot').classList.contains('show')},4000)]);
   location.hash='#input-103';await T.sleep(400);q('#inPlus').click();await T.sleep(200);r.push(['input gain',demoRegs['IN-103.GAIN']==='0.50']);
   location.hash='#settings';await T.sleep(500);r.push(['settings rows',document.querySelectorAll('#zoneRows tr').length===8]);
   location.hash='';await T.sleep(300);const m=q('#main');q('#zones').style.minWidth='3000px';const c=q('.zone[data-z=A] h2');m.setPointerCapture=()=>{};
   T.pe(c,'pointerdown',500,100);for(let x=490;x>=300;x-=10){T.pe(c,'pointermove',x,100);await T.sleep(8)}T.pe(c,'pointerup',300,100);await T.sleep(100);r.push(['drag scroll',m.scrollLeft>100]);
   setDemo(false);connect();await T.sleep(200);r.push(['demo zones cleared',zones.length===0]);
   return [r.every(x=>x[1]),r.filter(x=>!x[1]).map(x=>x[0]).join(', ')||r.length+' checks'];`],
};
const only = process.argv[3]?.split(',') ?? Object.keys(S), t0 = Date.now();
let failures = 0;
const body = r => new Promise(k => { let b = ''; r.on('data', d => b += d); r.on('end', () => k(b)); });
await Promise.all(only.map(name => new Promise(async done => {
  const [init, code] = S[name], st = {ampIp:'',devices:[],found:[],ui:'{}',failCfg:0,failSave:0,scanAt:0,scans:[],scanBodies:[],...init}; let timer, chrome; const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'pzt-'));
  const finish = (ok, msg) => { clearTimeout(timer); chrome.kill(); srv.close(); srv.closeAllConnections(); if (!ok) failures++; console.log((ok ? 'PASS ' : 'FAIL ') + name.padEnd(12) + msg); chrome.on('exit', () => { try { fs.rmSync(dir, {recursive:true, force:true, maxRetries:5, retryDelay:200}); } catch (_) {} done();   /* Chrome's helpers may still be writing */ }); };
  const srv = http.createServer(async (q, s) => { const u = q.url.split('?')[0], j = o => { s.setHeader('content-type','application/json'); s.end(JSON.stringify(o)); };
    if (u === '/') { s.setHeader('content-type','text/html'); return s.end((st.wifi ? wifi : html).replace('<meta charset="utf-8">', m => m + HEAD) + `<script>(async()=>{let r;try{r=await(async()=>{${code}})()}catch(e){r=[false,'threw '+e.stack]}if(T.errs.length)r=[false,r[1]+' | errors: '+T.errs.join('; ')];fetch('/done',{method:'POST',body:JSON.stringify(r)})})()</script>`); }
    if (u === '/api/config' && q.method === 'GET') { if (st.failCfg-- > 0) { s.statusCode = 503; return s.end(); } if (st.scanAt && Date.now() - st.scanAt > 1500) { st.devices = st.found; st.scanAt = 0; }
      return j({ampIp:st.ampIp,scanning:!!st.scanAt,devices:st.devices,ui:st.ui,host:'zonecontrol',hostTaken:'',fw:'1.9',boot:1,ota:{max:2e6,chip:0,board:'wifi',key:false},wifi:{ssid:'x',rssi:-50,ip:'10.0.0.2',ap:'ZC'}}); }
    if (u === '/api/config') { const raw = await body(q); if (st.failSave-- > 0) { s.statusCode = 500; return s.end("The controller couldn't store the settings, so nothing was changed."); } const p = new URLSearchParams(raw); st.ampIp = p.get('ampIp'); st.ui = p.get('ui'); return j({ok:true}); }
    if (u === '/api/scan') { st.scanBodies.push(await body(q)); st.scans.push(Date.now()); st.scanAt = Date.now(); return j({ok:true}); }
    if (u === '/scans') return j(st.scans);
    if (u === '/scanBodies') return j(st.scanBodies);
    if (u === '/wifi/status') return j({state:'idle',ssid:'',message:'',host:'zonecontrol',ap:'ZC'});
    if (u === '/wifi/scan') return j({scanning:false,networks:[{ssid:'Venue ',rssi:-50,open:false}]});
    if (u === '/wifi/save') { st.saved = new URLSearchParams(await body(q)).get('ssid'); return j({ok:true}); }
    if (u === '/saved') return j(st.saved);
    if (u === '/ctl') { Object.assign(st, JSON.parse(await body(q))); return j({}); }
    if (u === '/done') { const [ok, msg] = JSON.parse(await body(q)); j({}); return finish(ok, msg); }
    s.statusCode = 404; s.end(); });
  srv.listen(0, '127.0.0.1', () => { chrome = spawn(CHROME, ['--headless=new', ...(process.getuid?.() === 0 ? ['--no-sandbox'] : []),'--no-first-run','--disable-gpu','--window-size=1200,800','--user-data-dir=' + dir, `http://127.0.0.1:${srv.address().port}/`], {stdio:'ignore'}); timer = setTimeout(() => finish(false, 'timed out'), 95000); });
})));
console.log(`took ${Math.round((Date.now() - t0) / 1000)} s`);
process.exitCode = failures ? 1 : 0;
