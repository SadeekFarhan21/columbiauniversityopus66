# Patch for the fifth landing on `main`

`main_fifth.patch`, made against `claude/next4` b89e6cd7a (`git apply docs/people/main_fifth.patch`; only `src/people.*`, `src/person.*` and one line of `src/main.cpp`; no new files, no assets).
What stands alone on `main`, which has no timetable, seats at tables or doors for passers-by.

- Three who walk abreast go in a shallow V; whoever walks beside a friend makes room when the player comes by.
- One in five who walk alone have both hands at the telephone, by a die, a fifth slower; they look up before a kerb, on stairs and when somebody comes.
- Fewer hanging arms, no two alike in a circle of friends, who speaks lifts the hands for half of it.
- Hands in pockets stay in them (`--walk` with a list that says `pockets` measures it). Bodies 5 and 6 walk without; body 5 also stands without.
- People can sit on benches before which the map of ways has no strip: all 60 places in the bays of College Walk, which are better used than others. A few sit in the winter sun.
- Friends on a bench look at each other, the one turned farther than the other, and sit in different ways.

`--crowd`, natively, Standard, the same world, before and after (four minutes each, no fixed dice for what happens on the way, so small differences mean nothing):

| | before | after |
|---|---|---|
| seats | 548 | 774 |
| sitting, alone and beside somebody | 28 + 26 | 46 + 21 |
| pairs touching at a time | .59 | .14 |
| of some 134 000 looks near by, in something solid | 10 | 12 |
| ms a step | .44 | .44 |
| nearest to the player standing, walking | 1.83 m, 1.20 m | 1.87 m, 1.20 m |

Not measured: whole pictures, the browser (this branch has no page), other tiers, the V on `main`.
