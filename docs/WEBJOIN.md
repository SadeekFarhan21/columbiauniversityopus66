# One line for the computer and the browser: `main` and `claude/voice` joined

31 December 2026. Base: `main` 1dfe1c5f8 and `claude/voice` 5b84309c7 (which holds `claude/next2` up to 578e3c044 and the half joined fifth update). Joined as one merge, not in parts: only 26 files clashed, and web, engine and page hang on each other by the same functions.

## What `main` lacked

Counted as files that differ between `main` and the joined tree: 738, some 67,600 lines more. The lists of what can be seen (`assets/world/gate*.txt`) are 7,500 of them.

| Theme | Where | Files | Clashed with `main` |
|---|---|---|---|
| The page: door, menu, map, chat, telephones, maker of heads, its tests | `web/` | 144 | no |
| The server of players: names, chat, voices, heads, things in hand | `server/` | 27 | no |
| Voice by nearness, lips to a voice | `web/voice*.js`, `src/headsay.cpp`, `src/sound_*` | 5 | no |
| Own heads from a photograph: engine, page, laboratory | `src/head*`, `src/own*`, `src/photo.cpp`, `src/face.cpp`, `shaders/own*`, `door*`, `strand*`, `skinlight.glsl`, `tools/ownhead`, `tools/person`, `assets/ownhead` | about 170 | `person.cpp`: arms under such a head |
| People: timetable, through doors, seated, at tables, things in hands, gestures | `src/people*`, `timetable`, `sit*`, `stand`, `desk`, `hold`, `gesture`, `interact`, `life` | 25 | no |
| Loading: cooked world, near pieces first, far squares, tight packing, seen from where | `src/cook.cpp`, `nearby`, `distant`, `sight`, `tight`, `press*`, `third_party/brotli`, `tools/web_*` | 40 | no |
| Light and sky: living sky, sun maps by parts, programs for each hour, `ONCE` for Microsoft's compiler | `light.frag`, `clouds.frag`, `daylight`, `sunmaps`, `render`, `lists` | 20 | `render.*`, `daylight.cpp`, `gbuffer.*`, `inside.frag`, `plaza.glsl` |
| Trees: whole crowns far off (73 of 120 kinds had only their western half), own light for leaves | `src/canopy.cpp`, `src/trees.cpp`, `leaflight.glsl` | 6 | `trees.cpp`, `b_planting.cpp` |
| Rooms: lamps for readers, chairs that are drawn out, doors tried without a window | `src/inside.cpp`, `inside_check.h` | 5 | `inside.cpp`, 4 packs and plans |
| Vectors by number, `v[c]` (the cure for the camera in the walker's head in the browser), one flag for the compiler | `src/core.h` and 20 places, `CMakeLists.txt` | 22 | `shut.cpp`, `CMakeLists.txt` |

What `main` had and the web line lacked (216 commits, 317 files): the campus after photographs of 2026, all rooms with food, plants, desks and new light, Low Plaza's new floor, the Law School's front, College Walk in winter, lawns by season, shade under cars, shadows of people far off.

## How the clashes were solved

| File | Solved |
|---|---|
| `assets/inside/*` | all 52 packs and all plans are `main`'s |
| `src/in_law.cpp` | `main`'s, so that it fits its pack. The web line had .85 in place of .82 and .72 for the panes to the plaza ("on trial" there, never baked) |
| `shaders/plaza.glsl` | the web line's form (one place that lays a brick), with `main`'s measures of the floor of 2026 |
| `shaders/inside.frag` | both: `eaten()`, plants, screens of `main`; `readAt()` and `ONCE` of the web line |
| `shaders/gbuffer.frag`, `gbuffer.vert`, `lawn.glsl` | `main`'s; the web line had older states of the same |
| `src/soles.*` | `main`'s shadows of far people beside the web line's `load()`, which asks for the programs before the door; the shadow uses the matrix of the layer that is being drawn |
| `src/person.cpp` | the web line's: arms without a face of their own carry a minus sign, `person.frag` reads it. `main`'s cure for white palms is contained in it |
| `src/inside.cpp` | `main`'s way of waiting for programs (`may`, `knows`), the web line's moved chairs |
| `src/render.*`, `main.cpp`, `daylight.cpp`, `lists.cpp`, `trees.cpp` | word by word, both. Three statements that both sides had brought in stood there twice; one was taken out each time |
| `src/shut.cpp`, `src/b_planting.cpp` | `main`'s; the same thing on both sides, newer here |
| `CMakeLists.txt` | the web line's (`-DARCH=morningside-1` for cooking); `native` as before without it |
