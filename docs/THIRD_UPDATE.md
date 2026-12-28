# The third update: what is joined, and how

**It stands on a new world and can only go out with one or after it. Changed on 28 December, 21:40 UTC: the world of 118047543 (page f78e43755) does not go online; the one of `claude/interact-1-next` takes its place.** Branch `claude/third`; no block changes here. Gains marked "maker" are measured by the part's own session and not again here.

| Part | Commit | Gain or cost | Clash and how it was solved | Not checked | Could go alone |
|---|---|---|---|---|---|
| Windows draws each triangle once; fewer drawings near by | 7831a8b85 | Windows: whole picture 20 to 39 % fewer triangles, 5 to 13 % fewer drawings (software browser, Standard). All: near still world 5 to 26 % fewer drawings at Standard, 23 to 38 % on telephones. Page thread not worse, no more than that is known | none | Microsoft's compiler; time on any real card; up to 10 far pixels a picture differ at High (accepted) | yes, engine and shaders |
| Clouds that grow and dissolve in the shared day | 5d69ebe65 | Look. Clear, fair and overcast the same to the pixel while the clock stands (maker). Time not known here | none | Microsoft's compiler, time | yes, engine and shaders |
| Passers-by | 97cc8d486 | Ways .70 to .30 ms, all of the timetable .80 to .45 ms in 999 of 1000 pictures, natively (maker; an earlier version of this was in the base already) | The base had earlier versions of the first four commits. `src/people.h`, `src/people_clock.cpp`, `web/test/folk.mjs`: the part's; `web/menu.js`, `web/net.js`: the base's. `gEach` and `tick` stood there twice | in the browser | yes, engine |
| Who listens looks at who speaks, lips, brows, ways of standing and sitting, footsteps | 16ecb86e6, b101896e4, d31482744, 410e128af | Look and sound. Time not known here | `src/person.h`, `src/person.cpp`, `shaders/person.frag`: both sides kept. The voice session has looked the join over | in the browser together | only with the base: sitting needs its chairs |
| Lawns, evergreens | aa50a4924, docs/trees/third_update.patch | Look: red to green on the eastern South Lawn .76 to 1.02-1.04, film 1.00 to 1.07 (maker) | `shaders/lawn.glsl`: the patch's own; the base's was older | in the browser | yes, shaders |
| Weather chosen by hand is there as a whole | 98335e066 | Mends a fault | none | choosing Clear in the middle of a change | yes, engine |
| Side A's clothes and hands (47f3daaab); who sits at a table; a guard for lists of pictures | 42c7b76e2, 12e2b8440, 1fa856260 | Look | joined by the voice session: three lines met in the four files, both sides kept | in the browser, by day and night, somebody sitting 2 m away | no: goes with the voice line |
| Logged-out walkers reach their stops in time; necklines at Standard | claude/interact-1 6349b0b89 | Mends two faults. Pages with and without it show logged-out characters at different places: everybody has to get it at once | none | in the browser | with the page for all |
| The grid behind walkers; tests on a real OpenGL | d377a1009, 4dcc1f651, 0e09c03e8, fc1c9786c | No grid behind who walks past; edges of standing people move 1.3 % more (maker) | none; Microsoft's compiler and leaves before the sky are through (maker) | in the browser together | yes, engine and shaders |
| **For the next number:** pace | 89dc234fe, 5016fa0f8, c3c1f3a9d, 4ee6128cf | came after the contents were fixed (28 December, 19:27 UTC) | | | |
| **For the next number:** pads and laptops on tables | c182ffa56 | the same | | | |
| **For the next number:** check v 3, first corner; light on Windows; loading's engine half; pools | waiting | | | | |

"Could go alone" is judged from the files each part changes, not tried.

## Found

- `ONLINETEST=1` failed at "never too fast", 98.8 m/s: a logged-out walker shifted 4.9 m before setting off. It came with the base, not with a part; mended in ecb308747 (`src/stroll.cpp`: a way too long for its time).
- The kept answers to what houses hide (6bd5844ef) were in for an hour and are taken back: no gain in a browser, says their maker.

## For the last merge

- One merge of `claude/interact-1-next`'s page, once its session names it (photo heads 571184fbd, page mends, puddles, the door on wet days, the backpack 7724f7e71), and c182ffa56 with it. Then the line in `dress()` of `src/interact.cpp` that begins `if (desk && d.bag && d.bagDown)` has to go, or the backpack is lowered twice and stands under the floor. Pattern: `src/interact.cpp` at the tip of `claude/voice`.
- Loading: c2f3143c7 (tip of `claude/fast-load`), the LAST of all merges and one by itself, so that `git revert -m 1` takes it out: near pieces in rows, the door opens when the engine has what it needs (first visit on the live world at 50 Mbit 70.1 to 34.0 s, by its maker). Condition of the coordinator, who measures it on the finished page of the new world and takes pictures with the line cut at the door. If that is bad: c0587cb40 instead.
- Light on people in rooms, 49c3a3b13b (`light.frag`): in since 28 December, 22:50 UTC, side A has said yes. With it the list is closed for good.
- Puddles after rain without snow: missing in the browser since 223990a7d (`src/cook.cpp`, `Cook::wished`: the map of heights came only with snow). Mended in 8d43da75 (`claude/day-cycle`): if the world's page does not hold it by the last merge, cherry-pick it. From there also 66aa856d5, the pools, and not the head of that branch. On wet days 3.1 MB more at Standard, 10.3 at High (measured by its maker).
- If they go in without a clash: 20052730a and 1ab673ccc (hands).
- Light on Windows, d6bcec9a3 of `claude/fast-light` (coordinator, 28 December, 22:18 UTC, for the standstills on Windows: 7 s when rain begins). One merge by itself, so that it can be taken out again. With it the pools, 66aa856d5 (`shaders/soak.frag`): 7.1 s to compile against 6.2, asked for before the first rain. In the last pass a pool on Low Plaza at 19:30.
- The heads' last state is b7526e2f0 of `claude/own-heads`: 571184fbd and the line by which newcomers see who sits (`web/net.js`, test `web/test/late.mjs`). If the world's page holds only 571184fbd, merge it as well.
- After these the list is closed (coordinator, 28 December, 21:04 UTC).
- Last pass: GL at two places, a player indoors by day in Lerner (light on people, checked by its maker in Butler only), draws at three tiers and `--multi`, two visitors with a photo, ui, seated, late; rain beginning in the browser by day and by night; the light's 45 views to the byte and Microsoft's compiler once more (both the light's session).

## First pass, on 58dd6c1ef (28 December)

| What | Result |
|---|---|
| Native build, browser build at three tiers | good |
| ONLINETEST, USETEST, GESTURETEST, --holdtest | pass |
| GL error by day, Standard, real OpenGL in software | 0 at College Walk, Broadway, Revson, Avery, South Lawn on two dates |
| Faces at 1.5 and 3.4 m, six bodies, day and night (desktop program) | good; once a fingertip through trousers (body 5, hand in the pocket) |
| Seated on a bench, by day | good. By night they stood: the fault of `web/net.js`, mended |
| Microsoft's compiler, with the light's part on top, against ed2abea95 | refused 0, all can be drawn with; Standard 390 s against 410, High 635 against 626. Light, ground and cars without that part: not yet |
| Seated at a table in Butler 209, day and night | good: arms on the table, later the chin on the hand (`docs/life/seated_browser.jpg`). By day he was near white; with 49c3a3b13b skin and clothes have the light of the room |
| South Lawn under grey, Clear by hand, GL by night, time beside ed2abea95 | running |

## Clashes with `claude/interact-1-next` (tried by the light's session at 034e6f758)

- `src/interact.cpp`: Peer has both; `bagBeside` of theirs; `dress` with this branch's `sits`, and without the line on `d.bagDown` (see above).
- `src/main.cpp`: `setMoment` theirs plus `m.run = -1`.
- `src/person.cpp`: their two new loops stay, this branch's `beside(s)` stays.
- `docs/ONLINE.md`: this branch's.
- With light on Windows: `shaders/car.glsl`, main(), after `if (poly && !old)`: the light's line (`float eg = L[2], below = L[3] ...`), and in the line after it their `step(0., above)` for k == 8.
- With light on Windows: `src/inside.cpp`, `depths()`: their `first()` and `const int how = first();`, `if (!how || r.idPass) return;`, then the light's `const bool one = r.madeYet(bare(r, 0)), two = r.madeYet(bare(r, 1)); if (!one || !two) return;`, then theirs up to `auto& p = bare(r, 0);`, then the light's `glUseProgram(p.id);`. `bare()` itself without `glUseProgram`.
