import { 資料 } from 'qieyun';
import fs from 'fs';
const md = fs.readFileSync(process.argv[2], 'utf8');
const which = process.argv[3] || 'wang';
const sec = which === 'wang' ? md.split('## Poems')[1].split('## Pei Di')[0] : md.split("## Pei Di")[1].split('## Doubts')[0];
const rows = [...sec.matchAll(/^\| (\d+) \| (\S+) \| (.+?) \|$/gm)];
const rd = c => { const r = 資料.query字頭(c); return r.length ? [...new Set(r.map(x => `${x.音韻地位.韻}${x.音韻地位.聲}/${x.音韻地位.攝}`))].join(',') : '??'; };
const alias = {'間':'閒'};
const tone = c => { const r = 資料.query字頭(alias[c]||c); if (!r.length) return '?'; const s = new Set(r.map(x => x.音韻地位.聲 === '平' ? '○' : '●')); return s.size > 1 ? '◐' : [...s][0]; };
for (const [, n, t, txt] of rows) {
  const clean = txt.replace(/\*\*/g, '');
  const lines = clean.split(/[，。]/).filter(Boolean);
  const ends = lines.map(l => l.at(-1));
  console.log(`#${n} ${t}  ` + ends.map((c,i) => `L${i+1} ${c}[${rd(c)}]`).join('  '));
  console.log('     ' + lines.map(l => [...l].map(tone).join('')).join(' '));
}
