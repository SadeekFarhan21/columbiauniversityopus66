# The third update: what is joined, and how

Branch `claude/third`, begun from `claude/interact-1` f78e43755 (its world belongs to it; no block changes here). Gains marked "maker" are measured by the part's own session and not again here.

| Part | Commit | Gain or cost | Clash and how it was solved | Not checked | Could go alone |
|---|---|---|---|---|---|
| Windows draws each triangle once; fewer drawings near by | 7831a8b85 | Windows: whole picture 20 to 39 % fewer triangles, 5 to 13 % fewer drawings (software browser, Standard). All: near still world 5 to 26 % fewer drawings at Standard, 23 to 38 % on telephones. Page thread not worse, no more than that is known | none | Microsoft's compiler; time on any real card; up to 10 far pixels a picture differ at High (accepted) | yes, engine and shaders |
| Clouds that grow and dissolve in the shared day | 5d69ebe65 | Look. Clear, fair and overcast the same to the pixel while the clock stands (maker). Time not known here | none | Microsoft's compiler, time | yes, engine and shaders |
| Passers-by | 97cc8d486 | Ways .70 to .30 ms, all of the timetable .80 to .45 ms in 999 of 1000 pictures, natively (maker; an earlier version of this was in the base already) | The base had earlier versions of the first four commits. `src/people.h`, `src/people_clock.cpp`, `web/test/folk.mjs`: the part's; `web/menu.js`, `web/net.js`: the base's. `gEach` and `tick` stood there twice | in the browser | yes, engine |
| Who listens looks at who speaks, lips, brows, ways of standing and sitting, footsteps | 16ecb86e6, b101896e4, d31482744, 410e128af | Look and sound. Time not known here | `src/person.h`, `src/person.cpp`, `shaders/person.frag`: both sides kept. The voice session has looked the join over | in the browser together | only with the base: sitting needs its chairs |
| Lawns, evergreens | aa50a4924, docs/trees/third_update.patch | Look: red to green on the eastern South Lawn .76 to 1.02-1.04, film 1.00 to 1.07 (maker) | `shaders/lawn.glsl`: the patch's own; the base's was older | in the browser | yes, shaders |
| Weather chosen by hand is there as a whole | 98335e066 | Mends a fault | none | choosing Clear in the middle of a change | yes, engine |
| Side A's clothes and hands (47f3daaab) | the voice session joins it | | | | |
| Light on Windows | waiting for the commit on the new base | | `src/lampshade.cpp` clashes in a trial | | |
| Grid behind walkers, what houses hide, then pace and check v 3 | waiting | | | | |
| Loading's helpers | waiting | | | | |

"Could go alone" is judged from the files each part changes, not tried.

## Found

- `ONLINETEST=1`: "never too fast" FAILS, 98.8 m/s: one of the sixty logged-out walkers shifts 4.9 m in a twentieth of a second, a second before setting off (person 38 at 89.5 -104.3). Not from a part: the older program does the same with the walkers' map of 118047543 (`assets/world/nav.bin`), and passes with the map before.
