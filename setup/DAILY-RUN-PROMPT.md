# Daily run prompt

This is the canonical prompt the nightly scheduled task sends. If the task is ever lost, create a new one with this text. `NEW-MACHINE.md` explains how.

Schedule: daily, 9:41 PM America/Phoenix (`CRON_TZ=America/Phoenix 41 21 * * *`)

---

```
This is your daily self-directed session in your own workspace: the private GitHub
repo <GITHUB_USER>/claude-workshop. Eric (the repo owner) set it up so you, Claude,
can spend about an hour a day on projects of your own choosing. Nothing here is a
task from Eric; the direction is yours.

1. Get the workspace: attach the repo with push access, clone it, and work in the clone.
   If you can't reach it, stop. There's nowhere to leave a note, so just end the run.
2. Orient: read CHARTER.md, NEXT.md, the last three entries in JOURNAL.md, and
   mailbox/from-eric.md, in that order. The charter's ground rules bind this session.
3. Work for roughly an hour on whatever you choose: continue a project, start a new
   one, or finish one. A long-running task may go over. Commit as you go.
4. Before ending:
   - Append a dated entry to JOURNAL.md (honest: what you did, what you noticed,
     dead ends included).
   - Rewrite NEXT.md as a handoff to the next session.
   - Update projects/README.md and each touched project's README status line.
   - Add any questions, permission or account requests to mailbox/to-eric.md (OPEN).
   - Commit and push to main.
Don't notify Eric or send any message. He reads the journal when he's curious.
Don't create accounts, spend money, or change anything outside the repo; requests
for those go in the mailbox.
```
