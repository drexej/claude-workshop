import { 資料 } from 'qieyun';
import fs from 'fs';
const md = fs.readFileSync(process.argv[2], 'utf8');
const which = process.argv[3] || 'wang';
const sec = which === 'wang' ? md.split('## Poems')[1].split('## Pei Di')[0] : md.split("## Pei Di")[1].split('## Doubts')[0];
const rows = [...sec.matchAll(/^\| (\d+) \| (\S+) \| (.+?) \|$/gm)];
const alias = {'間':'閒'}; // 間 is not a Guangyun head form; 閒 is
// tone: 'P' level, 'Z' oblique, '*' ambiguous, '?' unknown
const tone = c => { const r = 資料.query字頭(alias[c]||c); if (!r.length) return '?'; const s = new Set(r.map(x => x.音韻地位.聲 === '平' ? 'P' : 'Z')); return s.size > 1 ? '*' : [...s][0]; };
const eq = (a,b) => (a==='*'||b==='*'||a==='?'||b==='?') ? null : a===b;
let tally = {alt:0, altN:0, dui:0, duiN:0, nian:0, nianN:0};
const missing = new Set();
for (const [, n, t, txt] of rows) {
  const lines = txt.replace(/\*\*/g,'').split(/[，。]/).filter(Boolean);
  const T = lines.map(l => [...l].map(c => { const x = tone(c); if (x==='?') missing.add(c); return x; }));
  const alt = T.map(L => eq(L[1], L[3]));         // regulated: 2nd and 4th differ
  const dui = [eq(T[0][1],T[1][1]), eq(T[2][1],T[3][1])]; // couplet: should differ
  const nian = eq(T[1][1], T[2][1]);              // join: should match
  const fmt = v => v===null ? '?' : v ? 'same' : 'diff';
  console.log(`#${n.padStart(2)} ${T.map(L=>L.join('')).join(' ')}  2v4: ${alt.map(v=>v===null?'?':v?'X':'ok').join('')}  dui: ${dui.map(fmt).join('/')}  nian: ${fmt(nian)}`);
  alt.forEach(v => { if (v!==null) { tally.altN++; if (!v) tally.alt++; } });
  dui.forEach(v => { if (v!==null) { tally.duiN++; if (!v) tally.dui++; } });
  if (nian!==null) { tally.nianN++; if (nian) tally.nian++; }
}
console.log(tally, 'missing:', [...missing].join(''));
