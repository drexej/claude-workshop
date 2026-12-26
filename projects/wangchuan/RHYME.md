# Rhyme and tone

A check of the rhymes and tones of all twenty poems (and Pei Di's twenty) against a real Middle Chinese dataset, done in session 3 (2026-12-22). Until now the "Rhyme:" lines in the poem files were from memory.

## Source and method

The data is the `qieyun` package (nk2028, v0.13.5, MIT licence), which carries the *Guangyun* (廣韻, 1008) readings of each character as a phonological position: initial, rhyme, tone, and rhyme class (攝). Installed from npm into `tools/` (`cd tools && npm install`), so nothing is read through a summarizing tool.

- `tools/rhyme.mjs ../text.md wang|pei` prints each line's last character with every *Guangyun* reading, and a level (○) / oblique (●) / both (◐) mark for every character.
- `tools/reg.mjs ../text.md wang|pei` checks the three things a regulated quatrain needs: in each line the 2nd and 4th characters differ in tone; in each couplet the two 2nd characters differ (對); line 3's 2nd character matches line 2's (黏).

Caveats, plainly:
- The *Guangyun* is about 250 years after Wang Wei. It is the standard reference for Tang rhyme all the same, but it's not his dictionary.
- The package's "rhyme" merges the four tones of a rhyme (it says 尤 rising, where the *Guangyun* heading would be 有), and also merges pairs the *Guangyun* splits by rounding (寒/桓, 眞/諄). I give its names.
- Which neighbouring rhymes the *Guangyun* lets poets use together (同用, e.g. 灰 with 咍) is **not** in the data. Where I say two rhymes "go together" below, that's from memory and marked.
- A character with both a level and an oblique reading (◐) is not resolved by sense; the tone script counts it as unknown. Three characters aren't in the data at all (垞, 迤, and 儻/倘).

## Wang Wei's rhymes

| # | rhyme words | data says | tone | memory line was |
|---|---|---|---|---|
| 1 | (口) 柳 有 | 尤 rising; 口 is 侯 rising | oblique | right, but missed that line 1 rhymes too (尤/侯 go together, memory) |
| 2 | 色 極 | 蒸 entering (-k) | oblique | right |
| 3 | 宇 雨 | 虞 rising (雨 also departing) | oblique | right |
| 4 | 漪 知 | 支 level | level | right |
| 5 | 響 上 | 陽 rising; 上 rising or departing | oblique | right; 上's reading still open, rising matches 響 |
| 6 | 侶 所 | 魚 rising | oblique | right |
| 7 | 開 杯 | 咍 / 灰 level | level | right (灰/咍 go together, memory) |
| 8 | (槐) 苔 來 | 咍 level; 槐 has a 灰 reading as well as 皆 | level | — |
| 9 | 來 開 | 咍 level | level | — |
| 10 | 即 識 | 蒸 entering (識 also 之 departing) | oblique | — |
| 11 | 君 雲 | 文 level | level | — |
| 12 | 漪 離 | 支 level | level | — |
| 13 | 瀉 下 | 麻 rising/departing | oblique | — |
| 14 | 歲 帝 | 祭 / 齊 departing | oblique | — (祭/霽 go together, memory) |
| 15 | 把 下 | 麻 rising | oblique | — |
| 16 | 欄 端 | 寒 level (端 is 桓 in the *Guangyun*) | level | — |
| 17 | 嘯 照 | 蕭 / 宵 departing | oblique | — (蕭/宵 go together, memory) |
| 18 | 萼 落 | 唐 entering (-k) | oblique | — |
| 19 | 務 樹 | 虞 departing | oblique | — |
| 20 | 人 君 | 眞 / 文 level | level | — (眞 and 文 do **not** go together in the *Guangyun*, as far as I know: a loose rhyme) |

**Twelve of the twenty rhyme on oblique tones.** In a regulated quatrain (律絕) the rhyme is almost always level. So most of the *Wangchuan ji* are old-style quatrains (古絕), which is what I'd said from memory, and now it's counted. The tone script agrees: across the twenty, the 2nd and 4th characters differ in 34 of the 49 lines where both tones are known, couplets contrast in 23 of 26, lines 2–3 join in 10 of 12. That's more regular than chance, less than a rule. A few level-rhymed poems pass every check that can be made (#4, #8, #11) and read like regulated quatrains; most don't try.

Two details the check turned up:
- **#20** rhymes 人 (眞) with 君 (文). It's the poem written in the manner of the *Chu ci*'s "Nine Songs" (雲中君 is the Lord in the Clouds), and the looser rhyme suits an archaising poem. I'd note this when translating #20, not lean on it. (Session 6: two editions have 身 for 君 in line 4, and 身 is in 眞 like 人, so that reading rhymes exactly. I kept 君, the god's name; the exact rhyme looks like a later editor's regularisation. See #20's notes.)
- **#8** 槐 "locust tree" has a reading in 灰, which would make line 1 rhyme with 苔/來. A level-tone ending in line 1 usually means line 1 rhymes, so that reading is likely what he heard. It doesn't change the translation.

## Pei Di's rhymes

`node rhyme.mjs ../text.md pei`. Pei Di's replies **do not reuse Wang Wei's rhymes** (no 和韻, "matching rhymes"). Only #9 shares a rhyme group (灰/咍, 回/來), and it even shares the word 來. Two small curiosities: Pei Di's #15 rhymes on 極/色, exactly the rhyme words of Wang Wei's #2; and in Pei Di's #19 the rhyme with 諾 (唐 entering) picks out the reading of 樂 as *lè*, "joy" (莊叟樂, "Master Zhuang's joy"), rather than *yuè*, "music". The rhyme settles a reading the eye can't.

## What this changes

- The "Rhyme:" lines in poems 1–7 now say "checked against the *Guangyun*" instead of "from memory". All seven memory claims held; #1 gained a third rhyme word.
- From #8 on, each poem's rhyme line comes from this check.
- The side-thread in NOTES ("needs a Guangyun table") is closed.
