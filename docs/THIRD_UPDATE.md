# The third update: what is joined, and how

Branch `claude/third`, begun from `claude/interact-1` f78e43755 (its world belongs to it; no block changes here).

| Part | Commit | Clash and how it was solved | Tested after it |
|---|---|---|---|
| Windows draws each triangle once, fewer drawings near by | 7831a8b85 | none | with the next three |
| Clouds that grow and dissolve in the shared day | 5d69ebe65 | none | with the next two |
| Passers-by | 97cc8d486 | The base had earlier versions of the first four commits. `src/people.h`, `src/people_clock.cpp`, `web/test/folk.mjs`: the part's; `web/menu.js`, `web/net.js`: the base's (heads of one's own). `gEach` and `tick` stood there twice | with the next |
| Who listens looks at who speaks, lips, brows, ways of standing, footsteps | 16ecb86e6, then b101896e4, d31482744, 410e128af (sitting in different ways, a late Worker) | `src/person.h`, `src/person.cpp`, `shaders/person.frag`: both sides kept (the base's winter coats and socks, the part's brows and round eyes) | native build, check_shaders, --holdtest |
| Light on Windows | waiting | | |
| Lawns, evergreens | aa50a4924, docs/trees/third_update.patch | `shaders/lawn.glsl`: the patch's own, as its maker says; the base's was older | check_shaders |
| Pace, the check v 3, the grid behind walkers | waiting | | |
| Loading's helpers | waiting | | |

## Found

- `ONLINETEST=1`: "never too fast" FAILS, 98.8 m/s: one of the sixty logged-out walkers shifts 4.9 m in a twentieth of a second, a second before setting off (person 38 at 89.5 -104.3). Not from a part: the older program does the same with the walkers' map of 118047543 (`assets/world/nav.bin`), and passes with the map before.
