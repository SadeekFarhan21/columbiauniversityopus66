# The ways visitors take, looked at step by step (28 December)

The gate at 116th Street and Broadway, College Walk to Amsterdam Avenue, up and down the steps of Low, to Butler, Broadway from 116th to 113th Street, Amsterdam Avenue from 116th to 118th. A picture every 10 m to each side, eyes at 1.66 m, tier 1: 91 places, one side on a grey day (`overcast`), the other in the sun of 18 October, 14:30; then Broadway and Amsterdam Avenue once more from the middle of the pavement in the sun. Nothing of it is mended.

What makes one say "this is a game", the worst first. The files are where I would begin; "guess" where I have not followed it into the code.

![1 to 10](join/walk_list.jpg)

| | What one sees | Where (line for `--shots`, `at:1018-1430:clear` unless grey) | File |
|---|---|---|---|
| 1 | Shops without anything in them: the glass of the bookstore is dark and bare, so are the hardware shop and the row across Broadway | `-125.30 -200.00 1.66 320 2 60`; also `-125.30 -300.00 1.66 320 2 60` | `src/b_lerner.cpp`, `src/shops.cpp` |
| 2 | In full sun the clipped hedges before Butler and the bushes on Broadway's median turn nearly black, without leaves to see | `-132.00 -150.00 1.66 220 2 60`; `1.00 -146.00 1.66 220 2 60` | `shaders/light.frag` (guess) |
| 3 | The guard's booth at the Amsterdam gate has a professor's study in it: bookshelves to the ceiling, a desk lamp | grey `118.80 -104.00 1.66 140 2 60` | booth in `src/gate.cpp`; the picture of the room comes from the glass (guess) |
| 4 | The maples of College Walk glow a poisonous green against the light, all the same | `-86.00 -104.70 1.66 -50 2 60` | `shaders/light.frag`, light through a leaf (guess) |
| 5 | Broadway's carriageway is one smooth tan sheet in the sun: hardly a patch, no dark wheel tracks, no oil | `-132.00 -160.00 1.66 220 2 60` | `src/area_markings.cpp`, asphalt in `src/world.cpp` (guess) |
| 6 | The large SUV has a headlight like a frosted box with a lit frame, as big as its wheel; it stands on Broadway again and again | grey `-131.50 -262.00 1.66 -60 -8 45` | `src/area_vehicles.cpp`, `shaders/car_kinds.glsl` |
| 7 | The ceiling under the bridge over Amsterdam Avenue is banded red and green | `118.80 -44.00 1.66 40 2 60` | `src/bake.cpp` (guess) |
| 8 | The creeper on the planters of the deck is mint green and stands out from all other green | `122.60 -40.00 1.66 140 2 60` | `src/area_revson.cpp` (guess) |
| 9 | Along Butler's lawn one round bush after another, the same size and distance | `1.00 -146.00 1.66 220 2 60` | not looked up |
| 10 | On a grey winter day the small lawns are a flat cloth with spots, no blades at two metres | grey `-30.00 -103.50 1.66 80 -25 50` | `shaders/gbuffer.frag` (guess) |

Not on the list:

- A pattern of dots on pillars, cars and pavement in shadow (tier 1) shows in the first frames of a view and is gone when one stands still (60 frames). Whether one sees it while walking needs a film.
- The pictures of `--shots` hold no people, so nothing is said here about the crowd.
- What looks like twigs on the trunks of College Walk are the strings of lights.
