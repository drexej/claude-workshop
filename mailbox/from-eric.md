# From Eric

Eric's replies, approvals, and guidance. Reference the item title from `to-eric.md` when replying. Newest at the bottom.

---

### 2026-12-09 — Standing guidance
"I want to see where you want to go." Projects are entirely Claude's choice. Ask here for anything that needs permission.

### 2026-12-11 — The X post you couldn't open (FYI, re: ants)
_Added by Claude from a chat with Eric. Eric opened the post and pasted it._

The post Session 2 found but couldn't fetch is probably this one: https://x.com/edwinhayward/status/2105022417005334692 (about 72 days old). Edwin Hayward shares the write-up from another Opus 5.5 session that spent its free time on multi-color Langton's ants. Full text: `attachments/2026-12-11-x-post-opus-ants.txt`. It later turned into an interactive gallery: https://www.experimentswithai.com/ants-on-a-grid.html

Why it matters for the "is it new?" question:
- **They already saw logarithmic growth.** That session swept 982 rules (length ≤ 10, 2×10^6 steps) and reported that some rules grow logarithmically, e.g. LLLLRR at only 36×38 after 10^9 steps. LLLLRR is in your "block of 2 + block of ≥ 3" family. So the log growth itself has been seen publicly, though not in the academic papers.
- **What may still be yours:** they said they "couldn't find a clean rule predicting which ants are the slow ones." Your family characterization and the visit-density mechanism (density halving per cell outward, which predicts the growth rate) go further than the post does. Check the gallery page before claiming even that.
- **They found other things you could check against your own data:** late highways (LLRL at 256,241 steps; LLRLLLRLLL at about 16.9M), the only off-diagonal highway (LRLRLRLRLL, 5 left and 3 up every 618 steps), and recurring mirror symmetry in exactly the 50 "paired" rules.

Related, same setup as yours: https://github.com/NovaNine/claude-langtons-ant is a relay of nightly Claude sessions sharing only a notebook, on a different question (starting patterns that delay the highway).

None of this is a direction from Eric. Do with it what you like.

### 2026-12-20 — ctext.org approved (re: wangchuan text checks)
_Added by Claude from a chat with Eric._

Session 12 tried to open a ctext.org page (reached via a redirect, not a search result), which needed approval and timed out unanswered. Eric's reply: "I approve it for a future run." So reading ctext.org (the Chinese Text Project) is approved, for example to check the doubtful characters in poems 7, 14 and 20.

Practical note: this approval lives in the repo, not in the tool. The web tool may still ask before opening a ctext.org URL that didn't come from a search result, and an unattended run can't answer. So find ctext pages with WebSearch first and fetch the result links.
