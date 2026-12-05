#!/usr/bin/env node
// Checks the master-fader maths in web/index.html: the shared state stored on the amp
// (SETUP.SYSTEM.CUSTOM1) and how each zone's level is scaled by the master.
// Run from the repository root:  node tools/test_master.mjs
import {readFileSync} from 'node:fs';
import vm from 'node:vm';
import assert from 'node:assert/strict';

const page = readFileSync(new URL('../web/index.html', import.meta.url), 'utf8');
const slice = (from, to) => {
  const a = page.indexOf(from), b = page.indexOf(to, a);
  assert.ok(a >= 0 && b > a, `markers not found: ${from} … ${to}`);
  return page.slice(a, b);
};
const constant = name => page.match(new RegExp(`const ${name} = ([^;]+);`))[1];

// The page's own helpers, between these two section headers, plus the few globals they use.
const src = `
  const clamp = (v, lo, hi) => Math.min(hi, Math.max(lo, v));
  const esc = s => String(s);
  const LETTERS = ${constant('LETTERS')}, M_MAX = ${constant('M_MAX')}, ZONE_MARKS = ${constant('ZONE_MARKS')};
  let regs = {}, zones = [], outs = [], inactive = {}, master = {m: 1, mm: false, base: {}, pm: {}};
  const caps = {};
  const Z = z => (caps[z] = caps[z] || {});
  ${slice('/* ---------- model helpers', '/* ---------- hold-to-activate')}
  globalThis.T = {parseCustom, customString, actualFromBase, baseFromActual, reconcileZone, range, toPos, toDb,
    caps, get master() { return master; }, set master(v) { master = v; },
    setZones(z) { zones = z; }, regs: () => regs};
`;
const ctx = {};
vm.runInNewContext(src, ctx);
const T = ctx.T;
const LIM = {lo: -80, hi: 0};
const setRange = z => { T.regs()[`ZONE-${z}.GAIN_MIN`] = String(LIM.lo); T.regs()[`ZONE-${z}.GAIN_MAX`] = String(LIM.hi); };
let n = 0;
const check = (cond, msg) => { assert.ok(cond, msg); n++; };

// 1. CUSTOM1 round trip
T.setZones([...'ABCDEFGH']);
T.master = {m: 0.75, mm: true, base: {A: -20, C: -12.5, H: -80}, pm: {A: false, C: true, H: false}};
const s = T.customString();
check(T.parseCustom(s) === true, 'own CUSTOM1 string accepted');
check(T.master.m === 0.75 && T.master.mm === true, 'master level and mute survive');
assert.deepEqual({...T.master.base}, {A: -20, C: -12.5, H: -80}); n++;
check(T.master.pm.C === true && T.master.pm.A === false, 'per-zone mute memory survives');
check(T.customString() === s, 'string is stable');

// 2. Someone else's CUSTOM1 is left alone; empty means defaults
const before = T.master;
check(T.parseCustom('installer note: room 4') === false && T.master === before, 'foreign CUSTOM1 ignored');
check(T.parseCustom('') === true && T.master.m === 1 && Object.keys(T.master.base).length === 0, 'empty CUSTOM1 = defaults');
check(T.parseCustom('pzc1 m:9') && T.master.m === 1.2, 'master clamped to 120 %');

// 3. Scaling: at 100 % a zone plays at its own level; results stay in range and rise with the master
setRange('A');
for (let b = LIM.lo; b <= LIM.hi; b += 0.5) {
  T.master = {m: 1, mm: false, base: {A: b}, pm: {}};
  check(Math.abs(T.actualFromBase('A') - b) < 1e-9, `master 100 %: zone plays at its own level (${b} dB)`);
  let prev = -Infinity;
  for (let m = 0; m <= 1.2001; m += 0.05) {
    T.master.m = +m.toFixed(2);
    const a = T.actualFromBase('A');
    check(a >= LIM.lo && a <= LIM.hi, `in range: base ${b}, master ${m}`);
    check(a >= prev, `rises with the master: base ${b}, master ${m}`);
    prev = a;
  }
}

// 4. No feedback loop: when the amp reports back exactly what we sent, the zone's own level stays put
for (let b = LIM.lo; b <= LIM.hi; b += 0.5) {
  for (const m of [0.05, 0.3, 0.75, 1, 1.1, 1.2]) {
    T.master = {m, mm: false, base: {A: b}, pm: {}};
    T.regs()['ZONE-A.GAIN'] = T.actualFromBase('A').toFixed(2);   // the amp answers with two decimals
    T.reconcileZone('A');
    check(T.master.base.A === b, `base kept: ${b} dB at master ${m}`);
  }
}

// 5. A change made elsewhere (wall controller) is taken on, and is then stable
for (const m of [0.3, 0.75, 1.2]) {
  T.master = {m, mm: false, base: {A: -30}, pm: {}};
  T.regs()['ZONE-A.GAIN'] = '-12.00';
  T.reconcileZone('A');
  const b1 = T.master.base.A;
  check(b1 !== -30, `outside change picked up at master ${m}`);
  T.reconcileZone('A');
  check(T.master.base.A === b1, `second reconcile changes nothing at master ${m}`);
}

// 6. A volume cap is never exceeded, even with the master above 100 %
T.caps.A = {cap: -10};
T.master = {m: 1.2, mm: false, base: {A: -10}, pm: {}};
check(T.actualFromBase('A') <= -10, 'cap respected at 120 %');
delete T.caps.A;

console.log(`master maths: ${n} checks passed`);
