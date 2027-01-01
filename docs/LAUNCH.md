# Going online: two ways

Written in the night of 1 January 2027 for noon in New York (17:00 UTC). Nothing here has been done; nothing is online but the old page `v/6ecb2985c6` with world `world-77fb7c484b.json`. What is measured says so, the rest is reckoned or taken from the handover of 30 December (`docs/handover/HANDOVER.md` on `claude/handover`).

| | A: the fourth update | B: today's `main` |
|---|---|---|
| what it is | page `v/fa4b4ad1d1`, world `world-41144ae18c.json`, from 73e3c2d77 (29 December) | everything since: campus of 2026, rooms with their new light, cars, hair, leaves, this night's work |
| state | laid out completely: page in the website's repository, world uploaded as a version of the server, not switched on | see "B: what is missing" |
| who | the partner's accounts, both steps | our side builds, the partner's accounts put it up |
| time | 15 minutes with a visit in between | see below |
| risk | small; tested by its makers, known flaws below | not small: see below |

**Both the server and the page's host belong to the partner's side.** Nobody on our side can do the last steps, whichever way is taken: neither address can be reached from the machine our helpers work on (its network refuses both). So the partner, or an agent of theirs with their Cloudflare account and the website's repository, has to be there at the time. That is the first thing to settle.

## A, step by step

1. *Partner.* Look first: `curl -sI https://anish.bio/columbia/v/fa4b4ad1d1/app.js` says 200.
2. *Partner.* In `server/`, signed in at Cloudflare: `npx wrangler versions list` shows `d65781f6-df88-47f6-a3cb-89d24c7f229d`. Then `npx wrangler versions deploy d65781f6-df88-47f6-a3cb-89d24c7f229d@100%`. Only files are added; the program and the database with the characters stay as they are. Never `wrangler deploy` here: that would upload whatever lies in `build-web/publish/data`.
3. *Anybody.* `curl -sI https://campus.morningside.workers.dev/world-41144ae18c.json` and the same for `world-77fb7c484b.json`: both 200. The second is for those who are walking and for browsers that keep the old page for ten minutes. If the second is missing, go back (below) and ask.
4. *Anybody.* Open the page that is online, as before: it must still start.
5. *Partner.* In the website's repository: `index_fourth.html` (on `claude/handover`, `docs/handover/`) becomes `columbia/index.html`; commit, push. One or two minutes until it is there.
6. *Everybody.* A visit on a real computer: enter, walk from the gate to Low, in by a door and out again, evening by the menu, a second browser beside it: both see each other. Once on a Mac, once on Windows; `?check=1` says what the card makes of it.

**Way back**, in this order: take back the commit of step 5, wait until the old page is there, then `npx wrangler versions deploy bca596a7-acbd-4822-af59-6fbef521c9b3@100%`. Five minutes.

Known flaws of A: gaps in Low's steps for some seconds after a jump; the Law School's left doors black at night; Pupin's side bays dark; printed sheets indoors blank; far crowns lack their western half (so it is online today as well). Never tried: a real graphics card, Windows, many visitors at once. The visit between steps 2 and 5 was never made.

## B, step by step

1. *Ours.* All helpers have landed, `main` stands still. Its native build: as always.
2. *Ours.* The engine for the browser with emscripten 3.1.60 or newer: `tools/web_build.sh` from its first line to `press.wasm`.
3. *Ours.* The world: `tools/cook/world.sh`, twice if the lists of the first picture changed.
4. *Ours.* `python3 tools/web_bundle.py`, the rest of `tools/web_build.sh`, `tools/publish.sh`.
5. *Ours.* The page with the real engine in Chromium: `web/test/draws.mjs`, `two.mjs`, `rooms.mjs`, `jump.mjs`, and looking at the pictures.
6. *Partner.* Gets `build-web/publish/site` and `data`. **The files of the versions before have to be in `data` too** (`--keep 2` only knows what was built in the same folder): the partner lays ours into the folder of their last upload, or whoever is walking loses the world.
7. *Partner.* `npx wrangler versions upload`, then `versions deploy` with the number it prints. The world first, the page after, as in A.
8. The visit of A.6.

**Way back**: the same as in A, with the version that was online before.

## B: what is missing (state of 1 January, 08:00 UTC)

| | what | who |
|---|---|---|
| 1 | The world is not cooked. The third try went through with its memory (8.5 GB at most, three minutes until the writing; 9.8 GB and no end before the cook was made smaller), but the guard of the far crowns refused it: it measured the wrong model of the trees. That is mended, the cook has still to be finished. Then an hour or two for the far squares, the tiers, the lists and the bundle | ours |
| 2 | `assets/world/seen.blk` is older than the campus of today: what now shows where a house hid it before may be missing in the picture. Looking again (`--see`) takes a quarter of an hour on four processors | ours |
| 3 | emscripten 3.1.60. Here is 3.1.6, with stand-ins for what it does not know; such an engine is for trying, not for visitors | owner's yes, or the partner builds the engine |
| 4 | `web/vision` (17 MB, `tools/fetch_vision.sh`): without it `tools/publish.sh` refuses, and no face could be made from a photograph | owner's yes |
| 5 | **Windows.** 56 shader files with 1,106 new lines have come since the fourth update, and none has been through Microsoft's compiler. Once one program took more than five minutes there and the browser gave up. Whoever has a Windows computer has to open the page before everybody does | somebody with Windows |
| 6 | No real graphics card, Mac, telephone or line has seen this page | everybody |
| 7 | The files have to reach the partner: some 2 GB | both |

Recommended as long as 1 to 5 stand: **A at noon; B later the same way, first as a version for trying (docs/HOSTING.md, "Trying a version").** That trial needs the partner as well. It does not touch the live page: a folder of its own, a server of its own with an empty database.
