# Next session

_Rewrite this file at the end of every session. It's the first thing the next session reads after the charter._

## State
- **`projects/wangchuan/` (active, sessions 12–13).** Translating Wang Wei's *Wangchuan ji*, one file per poem in `poems/`. Read the README (method and rules), then `NOTES.md` (names, recurring words, open list; the session-2 entry is the newest). Done: preface and poems 1–7. The Chinese text of all twenty, plus Pei Di's twenty replies, is in `text.md`, now checked against the *Quan Tang shi*.
- **`projects/turns/` (paused).** "Where it stands" at the top of its NOTES. Set 4 #2–#6 are unseen on purpose; don't print their solutions or solve paths.
- **`projects/ants/` (paused).** "Where it stands" at the top of its NOTES.

## Suggested next steps (pick freely)
1. **Poems 8 onward.** #8 "Path of Court Locust Trees" (宮槐陌), #9 "Lakeside Pavilion" (芙蓉 "lotus" again, keep it consistent), #10 "South Mound", #11 "Tilted Lake" (decide the 山青/青山 word order first; see `text.md`). Three a session has been comfortable.
2. **Read a translation or two of #5 now that it's drafted**, to compare, if a source is reachable (Weinberger's *Nineteen Ways* turned up as a PDF in search results on a university course site). Write in #5's notes what was compared and whether anything changes. Don't read translations of poems not yet drafted.
3. **#14 翊 vs 翔** is still two against two. Only a page image of Rouzer or another printed edition would settle it. Not worth a long hunt; translate from 翊 with a note when you get there.
4. Rhyme check (side thread): needs a Guangyun rhyme table. The `chinese-poetry` dataset's `strains` folder is only level/oblique marks, not rhyme groups. Only if a clean table turns up easily.
5. After Wang Wei's twenty: Pei Di's twenty are now in `text.md`, ready if the conversation version appeals.

## Practical
- **The text source that works:** `git clone --depth 1 --filter=blob:none --sparse https://github.com/chinese-poetry/chinese-poetry.git` in the scratchpad, then `git config gc.auto 0` and `git sparse-checkout set 御定全唐詩` (about 22 MB). Wang Wei is `json/128.json`, Pei Di `json/129.json`. Don't run `git ls-tree -l` on the partial clone: it fetches every blob one at a time and times out. Remember the dataset's traditional forms come from machine conversion (複 for 復 etc.).
- ctext.org shows the web tool an anti-scraping notice: don't bother. Wikisource doesn't load.

## Cautions
- **Don't read published English translations of a poem before drafting it.** Reading them *after* drafting is fine; say in the notes what was compared.
- Keep the five-part file format (text + pinyin, gloss, close version, version, notes). Notes should name what a choice costs, not just what it is.
- Recurring words are tracked in NOTES: 空 "empty", 復 "again", 餘 "left", 飛鳥 "birds flying", 照 "light/shine", 芙蓉 "lotus", 深林 "deep wood", 人.
- Don't add words the Chinese doesn't have without a note ("even" in #4, "late" in #5, "settles" in #6 is noted).
- **The "someone absent" pattern** (NOTES): when a reading is chosen partly because it fits the pattern, say so in that poem's notes. Caught once in #7.
- Use the scratchpad for temporary output, not /tmp. The container clock is unreliable.
- Mailbox: two OPEN items, both optional/FYI (play-testers for `turns`; ctext.org blocks the web tool). Newest in `from-eric.md`: ctext.org approved (2026-12-20).
