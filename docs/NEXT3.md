# The landing `claude/next3`: what is joined, and how

Base: `main` 3501df3a1 (ba6bad119 and the letterbox), 29 December. Nothing of the web page, of voice or of the heads from photographs is in it.

| Part | Commit | Clash and how it was solved | Side A's yes |
|---|---|---|---|
| Street furniture: bicycles, scooters, docks, hoops, barriers, bins at an arm's length | d901bae5f (merge) | none | 29 Dec 03:14 (hoops); 01:53: looks at the rest when it is in a landing |
| Trees: lawns with a grain (the second noise at High only), evergreens in grey light, bark, colours of September and December, Avery's court, the red maple warm brown | b07821030 (merge) | none | 05:06, 07:19 |
| Lit rooms after dark, rooms seen by day, in and out of houses as one place | 03b64f038 (merge) | none | 28 Dec 21:47, 29 Dec 04:24 |
| People are lit by the room they are in | the revert of 3d1e49adb (= 49c3a3b13), fbd546fcd, da9d8f97e, b881bdfe9 | `src/inside.cpp`, `begin()`: the lit rooms fade the light of a room in (`roomLight`), the fix lets who stands inside have it already: both kept, the fix also applies while it fades in | 01:26, 05:06, 07:19 |
| Dark hair of the old heads in the sun | 7b8aa7ee9 | none | 03:14, 04:16 |
| Faces in the shade count in the exposure, outdoors; in rooms not | claude/day-cycle 97c3b2825 to 197978c91, as one commit | word by word, one place by hand (`pass` in lists of pictures) | 04:21 |
| No standing water on the pink granite | ee5afeadd | none; the pools themselves were on `main` | 04:16 |
| The sun's maps around the eye are drawn anew when rooms come | a249bf7ef | none | 07:47 |
| Gestures: thumb, shrug, cheer, bow, closed fist | `src/gesture.*` of f54e6749c, whole | the newest file needs the players' tables and cups, which `main` does not have; everything `main` had is in this one | 06:32 |
| Doors of the lobbies: boards beside an open door, sheets cut at the leaf, lit sets in their box, steps that do not swing | four things of 92da15943 | the pass that asks what sees the open air is not on `main` and stays out | 07:47 |
| The station and the crowd as one | `docs/people/station_main.patch` of 7d893296e | `src/main.cpp`: the scenes had come in between: both kept | 04:24, 05:06 |
| The walkers' map | made anew with `--nav` | | |

