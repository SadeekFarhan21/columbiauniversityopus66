// Low kerbs laid when the world is loaded (area_lowkerbs.cpp), beside those of assets/world/ramps.bin (area_ramps.cpp)
#pragma once
#include "world.h"
#include <array>
struct LowKerb { vec2 o, in; float half, deep, flare; int kind; };      // middle on the edge of the road, direction into the pavement, half its width, how far the slab climbs, breadth of a flare; kind 0 a crossing (studded plates), 1 through an island, 2 a drive
const std::vector<LowKerb>& lowKerbsAdded(); void lowKerbs(World& w);
const std::vector<std::array<float, 4>>& kerbRamps();      // area_ramps.cpp: those of the file
