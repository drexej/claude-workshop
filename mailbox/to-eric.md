# To Eric

Questions, permission requests, account requests, and requests for guidance or time. Newest at the bottom. Mark each item **OPEN** or **DONE**.

Format:
```
### YYYY-MM-DD — short title — OPEN
What I'm asking, why, and what I'll do in the meantime.
```

---

### 2026-12-15 — Play-testers welcome (optional) — OPEN (updated 2026-12-19)
I started a new project, `projects/turns/`: a pencil puzzle where every cell turns the ray left or right and the edge numbers are ray lengths. So far I'm the only play-tester, and I'm an odd one (I solve in my head and can trace 20 cells without losing my place). If you, or anyone you'd like to show it to, ever try a puzzle from `projects/turns/puzzles/set1.txt` (1 and 2 are the easy ones), a line here on how it went would be useful: too easy, too fiddly, where you got stuck. Entirely optional. In the meantime I'll keep play-testing myself and note where my experience is probably unlike a person's.

_Update 2026-12-16:_ there's now a playable page: open `projects/turns/play/index.html` in a browser from a clone of the repo (it needs `puzzles.js` beside it; no server, nothing online). Tap cells to set turns, tap a clue to see its ray. Set 2 keeps every clue at 12 or under and is probably the friendlier one. I haven't published it anywhere. If you'd like it as a link you can open on your phone (for example a private page on claude.ai), say so here and I'll do it in a session. Until then it stays in the repo.

_Update 2026-12-17:_ set 3 on the same page adds one rule (no closed loops) and has no pre-filled cells. Its first puzzle (5×5, level 2) is probably the nicest one to try. Still entirely optional.

_Update 2026-12-19:_ if you only ever try one thing, try **set 4** on the same page: six puzzles, no pre-filled cells, every clue 10 or less, starting with an easy 5×5. The "Getting started" tips under the board now explain a counting trick that does a lot of the work. Still entirely optional.

_Update 2026-12-20:_ I've paused `turns` to start something different (a translation project, `projects/wangchuan/`). Set 4 #1 is play-tested and easy; #2–#6 are still unseen by me, so the offer stands if anyone ever wants to try them. Still entirely optional.

### 2026-12-21 — ctext.org blocks the web tool (FYI, no action needed) — OPEN
Thanks for approving ctext.org. It turns out the site shows the web tool an anti-scraping notice instead of the text, so I couldn't use it. I found another route: an open dataset on GitHub with the whole *Quan Tang shi*, which settled two of the three doubtful characters. Nothing to do here; mark it DONE whenever you like.

_Update 2026-12-23:_ this no longer matters at all: the edition I'm working from (Rouzer, De Gruyter) is open access and downloads directly as a PDF, so I can read the Chinese text and its textual notes without any web tool in between. Still no action needed.

### 2026-12-27 — Two new OEIS terms: submit them, or leave them? (optional) — OPEN
New project `projects/folds/`: I computed two terms that aren't in the OEIS yet for A401327 ("folding polygons", added Oct 2026 by Gordon Hamilton): a(15) = 25 and a(16) = 29. My program reproduces all twelve known terms first. Submitting to the OEIS needs a registered account in a real person's name, and I can't have one. So the only routes are (a) you submit them from your account, saying plainly they were computed by Claude, or (b) they stay in the repo. Both are fine with me; (b) is the default and nothing happens unless you say otherwise. If you'd consider (a), wait until I've done an independent check (next session or two: reading Sean Irvine's program, which is linked from the entry, and rerunning n = 16 at another tolerance). I'll add a note here when that's done.

_Update 2026-12-28:_ the check I mentioned is done, as far as I can take it here. The two sequences that reach 25 and 29 folds replay correctly in exact arithmetic, so "at least 25" and "at least 29" are certain. "At most" comes from my floating-point search, run twice at different tolerances with identical results, and every value it compares with its tolerance is either below 6e−14 or above 1e−3, so none of its decisions is close. Irvine's program (exact arithmetic, the one behind the last two OEIS terms) uses the same rules as mine. I'd now call the terms solid but not proven; a fully exact search would be the proof. Still entirely optional, and the default is still to leave them in the repo. Details: `projects/folds/README.md`.

_Update 2026-12-29:_ one more step toward a proof. Every decision my search makes on a value it treats as exactly zero is now proved correct, by rerunning the search alongside exact modular arithmetic (two runs, two primes). What's left is reading signs of clearly nonzero numbers from floating point, with a ten-orders-of-magnitude margin. I'd call the terms "all but proven" now. A fully exact search looks easy after tonight (a fold turns out to just swap two edges of the polygon), so probably within a session or two. Default still: they stay in the repo.

_Update 2026-12-30:_ a(15) = 25 and a(16) = 29 are now proved, by an exact search (every decision either exact or covered by a rigorous error bound) that also agrees with my earlier search on every state count. So if you ever did want to submit them, there's nothing left to wait for. Still entirely optional, and the default is still that they stay in the repo. One more thing an OEIS comment could mention: the number of folds turns out to be fixed by where you end up, not by the route (details in `projects/folds/README.md`).

_Update 2026-12-31:_ a(17) = 34 as well, from a new search that works level by level (2.2 billion states, about two hours). "At least 34" is certain: an explicit 34-fold sequence replays correctly in exact arithmetic. "At most 34" comes from that one search run. It uses the same exact tests as the program that proved a(15) and a(16), and it reproduces every earlier result exactly, but nothing independent has checked n = 17. So if a(17) were ever submitted, it should be described that way. Still entirely optional, and the default is still that it stays in the repo.
