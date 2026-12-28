# How the cooked world is cut, so that a small change stays small

Whoever comes back to the page fetches only what has changed: every file carries a sum of its content in its name (tools/web_bundle.py), and the browser keeps what it has. That helps only if a moved tree leaves the bytes of everything else alone. This page says what that asks of the cook (src/cook.cpp), and how to try it.

## Rules

1. **Nothing goes by "how many came before".** Where a pack, a square's stretch, a part of the ground or a long row ends is told by the thing itself: by a sum of its name or of its content (`ends1`, `Ark::row` with `stretch`, `cuts()` in tools/web_bundle.py). One thing more changes the piece in which it lies, and none after it.
2. **Nothing goes by the order of building.** Corners are joined by their exact places, sorted; triangles begin at the corner with the smallest number; equal things in a sort need a rule that decides between them. A hash table is never walked to write something down.
3. **What is strewn draws its numbers from its place** (`rngAt()` in src/core.h), never from one stream for the whole ground: leaves, twigs, crumbs, papers along the kerbs. With one stream a tree at one end of the campus moves every leaf behind it.
4. **Memory that is written down is clean.** Gaps in structures are emptied (`clean()` in src/cook.h), members have a first value.
5. **Pieces are neither large nor many.** Large files are cut into about 700 KB before they are packed: a bench more in a piece of 3 MB makes 3 MB new.

## What the first picture waits for

`Renderer::gateLists` goes through the year in steps of 14 days, at noon and in the evening, from the view of somebody who has just come in, and writes down which pieces the engine waits for, and which versions of which things (`gate.txt`, `gate.txt.things`). The second list, kept as `assets/world/gate0.txt` to `gate2.txt`, tells the cook what to lay into packs of its own. When it is out of date nothing is wrong, the first picture only waits for a little more than it needs; tools/web_build.sh says so.

## Trying it

`NUDGE=tree:0,-140,1.5`, `NUDGE=lamp:30,-140` or `NUDGE=front:-62.2,-20,52,0` before `--cook DIR 3` makes a world with one small change. `python3 tools/cook_diff.py OLD NEW` says block by block what is new. `COPIESTO=FILE` writes down all copies of things, `python3 tools/copies_diff.py A B` says which of them moved, and how far from the change: when that is farther than a crown is wide, something goes by a common stream or by an order.
