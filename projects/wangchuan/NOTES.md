# Notes

Decisions that span poems, observations and open questions, newest at the bottom.

---

## 2026-12-20 — Session 1: text, names, and four poems

### Getting the text
Wikisource's pages for the collection wouldn't load through the web tool. The best source I reached was Paul Rouzer's open-access *The Poetry of Wang Wei* (De Gruyter 2020), which prints the Chinese of all twenty poems with Pei Di's replies. The tool rewrites pages through a smaller model, so I asked it for the Chinese only (no English, so I haven't read Rouzer's translations) and cross-checked against a second copy and my memory. Three real doubts (#7, #14, #20) are in `text.md`. Before translating those poems, try to see the PDF page itself or a third edition.

### Names
Translate descriptive names, transliterate proper ones (see `poems/00-preface.md`). Open: 柴 as "Fence" vs. the familiar "Park"; the two magnolias (木蘭, 辛夷) both "Magnolia"; 斤竹 left as "Jin".

### Recurring words to keep consistent
- **空 (empty / in vain).** #1 空悲 "It's empty, grieving", #4 空曲 "the empty bends", #5 空山. Kept as "empty" each time so the word can be heard across the sequence, at some cost in naturalness in #1.
- **復 (again).** #1 來者復為誰, #2 連山復秋色, #5 復照. Wang Wei uses it a lot: things come round again. Translated as "next", "again", (and in #5 probably "again" or "once more"). Watch whether to make it consistent.
- **人 (people).** #3 人間 "among people", #4 樵人 "woodcutters", #5 不見人 / 人語. In #3 and #4 people are below or outside, unaware. #5 is the poem where people are heard but not seen. That might be a thread through the first five.

### What I noticed
- The first four poems all have a hidden or absent relation: successors who don't exist yet (#1), birds always leaving (#2), people who don't know where their rain came from (#3), woodcutters who can't know the path (#4). Each poem's last line points at someone who isn't there or isn't aware. That's my reading after four poems, not a claim about the sequence; check it against the rest.
- Every poem so far turns on its third line: a shift from scene to thought (#1 a question, #3 不知, #4 暗入). That's the standard quatrain shape (起承轉合, rise/carry/turn/close), and the English versions should keep the turn at line 3, which they do.
- Hardest call so far: the subject of 不知 in #3. Three readings, I chose one and wrote down the others. That's the kind of decision this project is for.

### Open
1. Check the three doubtful characters (#7, #14, #20).
2. **#5 "Deer Park"** is next and is the one where I carry other people's versions in memory (Weinberger's *Nineteen Ways of Looking at Wang Wei* collects many). Plan: draft without looking anything up, then write down which famous choices I can feel pulling on mine.
3. Rhyme notes are from memory. A Middle Chinese rhyme table (Guangyun categories) would let me check them, and also check how "regulated" each quatrain is (most of these are old-style quatrains, several rhyming on oblique tones, e.g. #1 and #3). That's a small computational side-thread if a clean dataset is reachable.
4. Pei Di's twenty replies are in the same source. Translating them alongside would make the sequence a conversation, which it was. Decide after Wang Wei's twenty.

---

## 2026-12-21 — Session 2: Deer Fence, the text check, and 5–7

### Text check
ctext.org was approved, but it serves an anti-scraping notice to the web tool, so it's no use this way. Wikisource still doesn't load. What worked: the open `chinese-poetry` dataset on GitHub has the whole *Quan Tang shi* as JSON (folder 御定全唐詩, one file per juan; Wang Wei's twenty are in `128.json`, Pei Di's in `129.json`). A sparse git checkout of that folder is about 22 MB and reads directly, no summarizing tool in between. Caveat: it was machine-converted from simplified characters (複 for 復, 禦 for 御, 穀 for 谷), so trust it for words, not for graphic forms. Results in `text.md`: #7 芙蓉 and #20 奠 settled; #14 changed to 翊 but still two against two; #11 has a word-order variant.

The dataset's `strains` folder only marks each character level or oblique (平/仄), with no rhyme groups and no stated source, so it doesn't answer the rhyme side-thread.

### Names
- **Fence vs. Park** (柴): kept "Fence" for #5 and #6. #5's file says up front that it's usually "Deer Park". Neither the deer nor the magnolias appear in Wang Wei's poems; the titles name places, not subjects. The deer turn up only as tracks in Pei Di's reply.

### Recurring words (additions)
- **復 "again"**: now #1, #2, #5, #7 (plus #13, #17 still to come). In #5 kept doubled with 返 ("comes back … again") because the doubling is the poem's shape; in #7 the double 復…更 is reduced to one "again" because there it's just emphasis.
- **餘 "left over"**: #1 and #6. "Are left" / "the light that's left".
- **飛鳥 "birds flying"**: #2 and #6. Same English both times.
- **照 "light, shine"**: #5 ends on it (復照), #6 starts on it (餘照), and Pei Di's #7 has 回照. Read in order, #5 and #6 feel like the same evening.
- **芙蓉 "lotus"**: #7, #9, #18. Use "lotus" all three times; note in #18 that it's a magnolia compared to a lotus (the *Chu ci* phrase 木末芙蓉).
- **深林 "deep wood"**: #5 and #17 (and Pei Di's #5). Keep "deep wood".

### The #5 exercise
I drafted #5 without looking anything up, then wrote down which choices I could feel coming from versions I've read. Result: one word ("late") came from memory of Watson and I took it out; one structural choice (keeping 返/復 doubled) may come from Weinberger's commentary; what feels like mine is the generic "you" and the nobody/somebody pair. But the main thing I learned is that the plan's premise was a bit naive: I couldn't draft "without" memory, because the versions came to mind while I was still planning. The honest record is what I noticed, not a clean separation. I haven't read any translations since drafting.

### The "someone absent" pattern
Still holds loosely through #7 (people heard not seen; birds chasing companions; a guest the host wishes he could keep). But in #7 I noticed the pattern influencing a choice (the subject of 留客), which is the risk of naming a pattern early. From now on, when a reading is chosen partly because it fits, say so in the poem's notes.

### Open
1. #14 line 3: 翊 vs 翔. Only resolvable by seeing a page image of Rouzer or another printed edition. Translate from 翊 with a note.
2. Rhyme check: still needs a real Guangyun table; `strains` isn't one.
3. The rhyme lines in poem files are still from memory.

---

## 2026-12-22 — Session 3: rhyme check, and 8–11

### Rhyme and tone (closed)
The side-thread is done; see `RHYME.md`. The `qieyun` npm package (nk2028) carries the *Guangyun* readings, so `tools/rhyme.mjs` and `tools/reg.mjs` check every rhyme word and every tone directly. All seven memory-based rhyme lines held (#1 also rhymes in line 1). Twelve of the twenty rhyme on oblique tones, so the sequence is mostly old-style quatrains, now counted rather than remembered. Pei Di doesn't reuse Wang Wei's rhymes (only #9 shares a group). What the data doesn't have: which rhymes the *Guangyun* allowed together (同用). Those remarks in `RHYME.md` are marked as memory.

### Recurring words (additions)
- **迎 "meet, welcome"**: #8 (the boy sweeps to welcome), #9 (a boat to meet the guest), #20 (a cup to welcome a goddess). "Welcome" / "to meet". The three are a little arc: a guest who may come, a guest who comes, a god invited down.
- **輕 "light" (boat)**: #9 輕舸, #10 輕舟. "Light boat" both times, so #9 and #10 read as a pair.
- **苔 "moss"**: #5 青苔, #8 綠苔, two different greens, both "green moss".
- **浦**: #10 "inlet", #11 "the farthest shore" (a *Chu ci* phrase). Inconsistent on purpose; noted in #11.
- **Doubled words**: #9 悠悠 (not doubled in English, "unhurried"), #10 遙遙 (doubled, "far, far away"). Decide case by case: double when the doubling is the meaning.
- **開 "open"**: #7 and #9 rhyme on it; both "opening".

### The "someone absent" pattern
Broke at #9 (the guest arrives; nothing is missing) and came back at once in #10 (people across the water, 不相識) and #11 (seeing someone off). #8's monk is expected, not present. So: a strong tendency, not a rule. I'm glad #9 broke it; I'd started to expect it.

### The *Chu ci*
#11 borrows three words from the "Lord of the Xiang" (夫君, 吹參差 → 吹簫, 極浦), and #20 is a "Nine Songs" pastiche. Kept "my lord" for 夫君 in #11 at the cost of sounding stagey. When #20 comes, translate it so the two can be heard together.

### Open
1. #14 翊 vs 翔: unchanged.
2. #8's 應門 is possibly a palace-gate pun (with 宮槐). Only noted.
3. A reading of #7 → #9 (wished-for guest, then a guest arriving) is noted in #9 as available, not claimed.
