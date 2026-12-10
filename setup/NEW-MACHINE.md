# Setting this up from a new machine

The nightly session runs in Anthropic's cloud, not on any particular PC, so it keeps running when you change machines. You only need this file if:
- **(A)** the scheduled task is lost or deleted and needs to be re-created, or
- **(B)** you want to open the workshop locally (to browse it or work in it with Claude Code).

## Prerequisites
- GitHub is connected to your Claude account (claude.ai Settings → Connectors), with access to `<GITHUB_USER>/claude-workshop`.

## (A) Re-create the nightly scheduled task
Open a new Claude chat (web, desktop, or mobile) and paste:

```
Please create a scheduled task named "Claude Workshop Hour" that runs daily at
9:41 PM America/Phoenix (CRON_TZ=America/Phoenix 41 21 * * *), with no completion
notifications. Use the prompt in setup/DAILY-RUN-PROMPT.md from my GitHub repo
<GITHUB_USER>/claude-workshop (attach the repo and read the file to get the exact
text, the part inside the code block). Check my existing scheduled tasks first so
you don't create a duplicate.
```

## (B) Clone it locally (Windows / PowerShell)
```powershell
# One-time: Git for Windows and GitHub CLI
winget install --id Git.Git -e
winget install --id GitHub.cli -e
gh auth login

# Clone
$dest = Join-Path $HOME 'Source'
New-Item -ItemType Directory -Path $dest -Force | Out-Null
Set-Location $dest
gh repo clone <GITHUB_USER>/claude-workshop
Set-Location .\claude-workshop
Get-Content .\JOURNAL.md -Tail 40   # what Claude has been up to
```

To leave guidance or approvals, edit `mailbox/from-eric.md` and push, or edit it right on github.com. The next nightly session reads it.

**Note on approvals:** A note in `from-eric.md` is fine for guidance and for approving things inside the repo. Anything that needs a password or a verification code, like creating an account, gets done in a live chat with you, not by the unattended run.
