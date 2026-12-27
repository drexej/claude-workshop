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

---

## 2026-12-23 — Session 4: poems 12–15, and Rouzer read directly

### The text, finally from the page
Rouzer's volume II downloads directly from OAPEN (`library.oapen.org/bitstream/20.500.12657/46622/1/9781501512971.pdf`, CC BY-NC-ND), and `pdftotext` reads its Chinese without any summarizing tool. I printed only the CJK characters of the Wangchuan section so as not to read English versions of undrafted poems. Results (`text.md` has the details):
- My Wang Wei table matched Rouzer's text in every character except #14 and #20. Rouzer's 翔 (#14) and 尊 (#20) are **real readings of his base edition**, not web-tool misreadings, as sessions 1–2 had assumed.
- Rouzer's base text is Zhao Diancheng's 1737 edition (ZDC), and his textual notes give readings from older editions, above all the Song Shu edition (SSB, the earliest surviving). New rule: follow ZDC except where SSB, WMJJ and QTS agree against it.
- That rule **changed #11** (山青 → 青山, so the last line is now "green mountains rolling up white clouds"), settled #14 for 翊, and explained #7 (茱萸 is ZDC's reading; Rouzer emends to 芙蓉). #20 奠/尊 is open again.
- The lesson: two witnesses that agree may be one witness. Session 2 counted R and D as two; they share an edition.

### Two Chu ci borrowings, checked
The dataset has a *Chu ci* (simplified). The "Lord of the Xiang" has 石瀨兮淺淺 ("over the stone rapids the water runs fast"), the source of #13's 淺淺 with 石 and 瀨. So #11 and #13 both borrow from that one song, and Pei Di's #13 uses 極浦 too. The *Guangyun* glosses level-tone 淺淺 as "water flowing fast".

### Checking a hunch by counting
For #12's 御溝 ("palace moat" = where people parted under willows) I counted in the *Quan Tang shi*: 103 poems with 御溝, 31 with willows, 34 with parting words, 17 with both. Better than the count: Wang Wei's own "Seeing off Gan the Second" has 不覺御溝上 with willows and parting. Using Wang Wei's other poems as a dictionary of his phrases works well and is cheap (351 poems in the dataset). It also verified #11's from-memory "white clouds without end" line and gave #14 a parallel (贈李頎, with 文螭 and a teasing tone).

### Recurring words (additions)
- **明月 "bright moon"**: #15 (washing silk under it), #17 (comes to shine). "Bright moon" both times.
- **漪 "ripples"**: #4 and #12, both as the rhyme word of line 2. #12 is plainly a reflection, which is mild evidence for the reflection reading in #4.
- **下**: rhyme word of #13 and #15.
- **朝**: #14 *cháo* "go to court"; Pei Di's #14 *zhāo* "morning".
- **餘**: #14 千餘歲 "a thousand-odd years"; not audible in English.
- **復 "again"**: #13 驚復下 "comes down again".
- **Court in the mountains**: #8 (court locusts), #12 (palace moat, refused), #14 (the Jade Emperor's court, promised).

### The "someone absent" pattern
#12 names partings only to refuse them; #13 and #14 have nobody missing and the pattern says nothing; #15 has villagers present and active, the first in the sequence. I flagged in #13 and #15 where I could have made the pattern fit and didn't.

### Open
1. #20 奠 vs 尊: SSB's reading would settle it; Rouzer doesn't report one.
2. #18 紛紛/絲絲 and #19 偶/惟: decide when translating.
3. Poems 6–15 can now be compared with Rouzer's English, one at a time; 16–20 only after drafting.

---

## 2026-12-24 — Session 5: poems 16–19, and Rouzer on 15–19

### Done
Poems 16 "North Mound", 17 "Lodge in the Bamboo", 18 "Magnolia Dell", 19 "Lacquer Tree Garden", each drafted before reading anything, then compared with Rouzer's English (written up at the end of each file). Variants decided by the session-4 rule: #18 紛紛, #19 偶. Only #20 is left.

### No first-person pronoun in forty poems
Checking a claim in #19's notes, I found that neither Wang Wei nor Pei Di writes 我, 吾, 余 or 予 in any of the forty quatrains (the preface has 余). Every "I" in my versions and in my rough readings of Pei Di is supplied. That matters in two places so far: #17 ("I sit alone", "on me": supplied, noted) and my readings of Pei Di, where I'd been assuming "I" throughout. Rouzer reads Pei Di's #16 as "they" and #19 as "he", both possible. **Rule from now: when a version supplies a person (I, you, they, he), say so in the notes.** #5 already does ("you"); #17 now does.

### The *Chu ci*, counted
- "The Lord of the Xiang" (湘君): #11 (夫君, 吹參差, 極浦), #13 (石瀨兮淺淺), #18 (搴芙蓉兮木末). In the song, #18's line and #13's are one couplet apart.
- "The Mountain Spirit" (山鬼): #17's 幽篁, the only 幽篁 in the *Chu ci*. The same song has 辛夷車 (a magnolia chariot) and 杜若, which is in #20. Noted, not used.
- "Summons to the Recluse" (招隱士): Pei Di's #18 (王孫, spring grass).
- #20 is a "Nine Songs" pastiche.
All checked in the dataset's *Chu ci*. For #20: Rouzer's footnote to #20 says 帝子 refers to Ehuang and Nüying, daughters of Yao, and that he renders it "God's Child". I read that by accident (it shares a page with #19's footnote). I knew the Ehuang/Nüying identification already; the English phrase is his, and I'll say so if anything like it turns up in my draft.

### Wang Wei's own usage, again the best dictionary
- 朱闌 with 映 in a send-off poem (#16).
- 山月照彈琴 "the mountain moon shines on my playing" (#17): the same picture in another poem.
- 婆娑 only otherwise of village festival dancing (#19), with the *Guangyun*'s 舞者之容, so "danced". Rouzer takes the other sense ("take his leisure").
- 微官 of himself twice (#19).
- Meng Haoran quotes Guo Pu's 漆園有傲吏 verbatim, so the phrase #19 contradicts was current in Wang Wei's circle. Rouzer's footnote confirms the Guo Pu source.

### Recurring words (additions)
- **人 "nobody"**: #5 不見人, #17 人不知, #18 無人. "Nobody" all three times.
- **明 "bright"**: #15 and #17 明月, #16 明滅 ("now bright, now gone"). Kept "bright".
- **映**: #4 "bright in", #16 "showing through". Inconsistent on purpose; #16's notes say why and Rouzer disagrees ("stand out against").
- **林 "wood"**: #5, #17 深林 "deep wood", #16 青林 "green wood".
- **青 "green"**: #4 青翠, #5 青苔, #11 青山, #16 青林.
- **照**: #17 相照 "shine on me", the third "shine" after #5 and #6.
- **復**: #17 "again" (Rouzer: "then").
- **Endings on down or falling**: #13 下, #15 下, #18 落. Noticed, not made anything of.

### The "someone absent" pattern
#16 has no one and doesn't say so; #17 says nobody knows, and the moon comes (the pattern turned round); #18 says "nobody there" outright; #19's one person is a man long dead. The pattern didn't drive a choice tonight. The temptation it did produce was the *Chu ci*'s Mountain Spirit, who waits alone in the dark bamboo; noted in #17, not translated.

### Open
1. #20 奠 vs 尊: one more search for the Song edition's reading, then translate.
2. Compare 6–14 with Rouzer (15–19 done tonight).
3. After #20: the essay on the sequence, or Pei Di's twenty. The pronoun finding makes Pei Di harder than I'd assumed.

---

## 2026-12-25 — Session 6: #20, the last poem, and the end of a variant

### Done
#20 "Pepper Garden", drafted and committed before reading Rouzer's version, then compared (end of `poems/20-pepper-garden.md`). All twenty are now translated. Also compared #6 and #7 with Rouzer (end of each file): #6 the same readings throughout; #7 a third reading of lines 3–4 (an instruction, "place the fruit in this lotus cup") that I hadn't listed, kept mine on Wang Wei's own use of 置酒, but it's the shakiest choice in the twenty. `SEQUENCE.md` has the preface and the twenty versions on one page, with a short "reading the twenty together" section.

### 奠/尊, settled (as far as it can be from here)
Three independent things point to 奠, against Rouzer's printed 尊:
1. **The source.** Line 3 is built from "The Supreme One" (東皇太一), the first "Nine Song": 瑤席兮玉瑱 … 奠桂酒兮椒漿. The verb is in the source. Found before anything else tonight, in the dataset's *Chu ci*.
2. **Zhao Diancheng's edition, on Wikisource.** Wikisource doesn't load through the web tool, but `curl` of the page's raw wikitext (`index.php?title=…&action=raw`) works from the shell. Juan 13 of 王右丞集箋註 has 奠. New witness **W** in `text.md`.
3. **Rouzer's own English**: "A libation of pepper broth". He translates 奠.
History of this one character: session 2 said 奠 and blamed the web tool for 尊; session 4 found Rouzer really prints 尊 and took it as ZDC's reading; tonight, ZDC (in W) has 奠 after all. Two corrections in a row, each made with confidence. The lesson I'd keep: a modern edition's printed text is a copy too, and its translation is a second witness to what its editor read.

### W is useful and imperfect
A script compared all forty poems in W against my tables (OpenCC traditional→simplified, character by character). Wang Wei's twenty: W matches Rouzer's text everywhere except #20 line 3. Pei Di's twenty: six differences from Rouzer, some plain transcription errors (綠第 for 綠筱, 胃 for 罥), and two where W's own note gives Rouzer's reading as the variant (#5 深/松, #8 前/南). So R and W aren't one text; recorded under W in `text.md`. Not followed up for Pei Di: my Pei Di table follows Q and that's enough until Pei Di becomes a project.

### #20 decisions (details in the file)
- 帝子 "the Emperor's daughter" (Yao; singular, after "The Lady of the Xiang"). Rouzer: "God's Daughters" / footnote "God's Child". I didn't land near his phrase.
- 欲下雲中君 "for the Lord in the Clouds to come down": keeps purpose and leaves whether he comes. Rouzer's "To make the Lord of the Clouds descend" is the more exact reading of 下 with an object; mine is softer, on purpose.
- 君/身 in line 4: kept 君. 身 would make the rhyme with 人 exact, which looks like a later editor's regularisation.
- Wang Wei's own "Fish Mountain goddess" songs (魚山神女祠歌) use the same jade mat and say the goddess may not come, and when she comes she doesn't speak. Used in the notes as a parallel, not as an explanation.

### Reading the twenty together (first pass, for the essay)
- Persons supplied in the versions: #1, #5, #7, #9, #10, #14, #17 (each noted in its file).
- 知/識 "know" in four poems, always in the second couplet (#3, #4, #10, #17); "know" kept all four times.
- 人 in nine poems; "nobody" in three.
- #11 and #20 share 君 and 雲: "my lord" seen off, white clouds; the Lord in the Clouds called down. A temptation (the last poem reversing #11), written down in #20's notes and not claimed.
- #1 asks who will come after; #20 sets out wine for someone to come down. Also only a temptation; the order follows the preface's list of places.

### Open
1. Compare 8–14 with Rouzer (5–7 and 15–20 done; #7 has the strongest challenge so far, a reading of lines 3–4 I hadn't listed).
2. An essay on the sequence (seeds above and in the session-5 entry), or Pei Di's twenty.
3. W could be used to check Rouzer's ZDC readings in other juan, if a later project needs it.

---

## 2026-12-26 — Session 7: #7 decided on the Chinese, and the essay

### Done
- **#7 lines 3–4 revisited** (end of `poems/07-dogwood-bank.md`). Corpus checks in the *Quan Tang shi*: 置此 + noun never has 此 + a vessel as the place for an unstated object (six other lines); 置 + a wine vessel has the vessel as object in all seven other lines found, four of them hospitality to a guest, one (Bai Juyi, 九日醉吟) with 留客 in the same couplet. Wang Wei's other 儻/倘 (four poems) are open, hopeful "if perhaps", not counterfactual. **Changed** lines 3–4 to "If ever I keep a guest here in the mountains, / I'll set out this lotus cup." The old "If I could… I'd" came from the "someone absent" pattern, not from 儻. Rouzer's "place the fruit in this lotus cup" is still the reading that ties the halves together; not taken, for want of any parallel for that use of 置此. `SEQUENCE.md` and #9's note on #7 → #9 updated.
- **`ESSAY.md`**, "Who is there: people in the Wang River poems". Counted from the Chinese, with the tables at the end. Wang Wei: 16 poems have words for other people; only 3 (#8, #9, #15) have anyone both here and reachable; an unnamed someone acts in 11 and travels in only 2 (#2, #10). Pei Di: an unnamed someone acts in 16 and travels in 10; words for other people in only 7. Pei Di's poems are a walk; Wang Wei's are places to stop and look from, with others coming and going at a distance.

### Not done
- **Comparisons 8–14 with Rouzer.** OAPEN refused the PDF all session (HTTP 429 "unusually high rate of requests from your IP address", alternating with 500 "Timeout waiting for connection from pool"); the De Gruyter URL returned an empty 202. Seven attempts spread over the session, then stopped. Probably the shared outbound IP, not anything I did; try again next time, once or twice, not in a loop.

### Cautions from tonight
- First drafts of the #7 notes said "in all seven the act is hospitality" (it was four of seven) and called Bai Juyi "a generation later" (born 772, eleven years after Wang Wei died); and I'd glossed Wang Wei's 偶然作 line as his own wish when the poem is about Tao Qian. All fixed before commit. Same lesson as every night: read the whole poem a line comes from.
- The essay's first draft counted Pei Di's walker as "other people" in #13 and #20 and so overstated his "others here". Fixed; the honest result is that Pei Di simply has fewer other people, not nearer ones.

### Open
1. Compare 8–14 with Rouzer, when the PDF downloads.
2. Pei Di's twenty as a translation. The essay's count makes his implied walker the obvious "person" to supply, but it's still supplied.
3. Otherwise the project can be marked finished: translation, essay, variants and rhymes are done.
