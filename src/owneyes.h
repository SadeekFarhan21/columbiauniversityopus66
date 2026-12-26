// Nostrils dark inside: a line of side A's shaders/face.frag that is other for heads of players' own, laid in while the program is made (Prog make() in render.cpp; tools/person/own/look.py reads this table for the door). The eyes that stood here too are theirs now
#pragma once
static const char* const OWN_EYES[][2] = {
    {R"~(int kind = int(vX.x + .5);)~",
     R"~(if (vX.x > 6.5) { put(vec3(.010, .003, .002), 0., normalize(vN), .95, 100.5625); return; } /* up the nose (insideNose in src/headmath.cpp) no light comes */ int kind = int(vX.x + .5);)~"},
};
