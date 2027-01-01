// --walk net: the walker goes along every way that the map of the paths knows (nav.h), once each, from College Walk outwards, by his legs alone: no camera, no people, no doors, and so many times faster than life. Where he stays behind, falls, drops or jolts is printed at once, and he stops by himself.
// NET=x0,y0,x1,y1: where (campus and its rim otherwise); NETMOST: after so many ways; NETTIME: after so many seconds (300)
#include "nav.h"
#include "player.h"
#include <algorithm>
int netWalk(const World& w, Player& me) {
    Nav::world = &w; Nav n; if (!n.load(assetPath("assets/world/nav.bin"))) { printf("no map\n"); return 1; } float R[4] = {-200, -330, 200, 250}; if (const char* e = getenv("NET")) sscanf(e, "%f,%f,%f,%f", R, R + 1, R + 2, R + 3); const auto in = [&](vec3 p) { return p.x > R[0] && p.x < R[2] && p.y > R[1] && p.y < R[3]; };
    const int most = getenv("NETMOST") ? atoi(getenv("NETMOST")) : 1 << 30; const double limit = getenv("NETTIME") ? atof(getenv("NETTIME")) : 300, t0 = nowSeconds(); struct Way { int a, b; float d; }; std::vector<Way> W; int bent = 0;
    for (size_t i = 0; i < n.nodes.size(); i++) { const auto& A = n.nodes[i]; if (!in(A.p)) continue; for (int l = A.first; l < A.first + A.count; l++) { const int j = n.links[size_t(l)].to; if (j < int(i)) continue; const vec3 b = n.nodes[size_t(j)].p; if (length(vec2{b.x - A.p.x, b.y - A.p.y}) < .3f) continue; if (!n.clear(A.p, b, 0, true)) { bent++; continue; } W.push_back({int(i), j, length(vec2{A.p.x, A.p.y + 100})}); } }
    std::stable_sort(W.begin(), W.end(), [](const Way& a, const Way& b) { return a.d < b.d; }); printf("net: %zu ways of %zu places, %d more are not straight\n", W.size(), n.nodes.size(), bent); fflush(stdout);
    struct Spot { const char* what; vec3 at; }; std::vector<Spot> S; double metres = 0; size_t k = 0; const float D = 1 / 30.f;
    const auto note = [&](const char* what, float much, vec3 from, vec3 to) {      // one line for a place, with the ground along the way and how far it is to what stands ahead at shin and hip
        const vec3 at = me.s.feet; for (auto& s : S) if (s.what == what && length(s.at - at) < 2.5f) return; S.push_back({what, at}); printf("%-14s %5.2f  at %.2f %.2f %.2f  from %.2f %.2f %.2f to %.2f %.2f %.2f  ground", what, much, at.x, at.y, at.z, from.x, from.y, from.z, to.x, to.y, to.z);
        for (int q = 0; q <= 8; q++) { const vec3 p = from + (to - from) * (q / 8.f); const float f = me.floorAt(p, 1.2f, 3); f < -1e5f ? (void)printf(" -") : (void)printf(" %.2f", f); } const vec3 d = normalize(vec3{to.x - at.x, to.y - at.y, 0}); for (float z : {.3f, 1.f}) { Bvh::Hit h; if (me.col.trace(at + vec3{0, 0, z}, d, 4, h)) printf("  %s %.2f", z < .5f ? "shin" : "hip", h.t); } printf("\n"); fflush(stdout);
    };
    for (; k < W.size() && int(k) < most && nowSeconds() - t0 < limit; k++) {
        if (k && k % 500 == 0) { printf("so far %zu of %zu ways, %.1f km, %.0f s\n", k, W.size(), metres / 1000, nowSeconds() - t0); fflush(stdout); }
        const vec3 A = n.nodes[size_t(W[k].a)].p, B = n.nodes[size_t(W[k].b)].p; const float L = length(vec2{B.x - A.x, B.y - A.y}), yaw = std::atan2(B.y - A.y, B.x - A.x); metres += L; me.teleport(A.x, A.y, yaw * 180 / PI, A.z); if (std::fabs(me.s.feet.z - A.z) > .5f) { note("no floor", std::fabs(me.s.feet.z - A.z), A, B); continue; }
        float air = 0, eye = me.eyeAt.z, z = me.s.feet.z; bool there = false; const int N = int((L / 2.2f + 2.5f) / D);
        for (int f = 0; f < N && !there; f++) { Intent go; go.ahead = 1; go.fast = true; go.yaw = std::atan2(B.y - me.s.feet.y, B.x - me.s.feet.x); me.update(go, D); there = length(vec2{B.x - me.s.feet.x, B.y - me.s.feet.y}) < .6f; air = me.s.onGround() ? 0 : air + D; if (air > .4f) note("falls", air, A, B); const float jolt = std::fabs(me.eyeAt.z - eye); eye = me.eyeAt.z; if (f > 3 && jolt > .14f) note("jolt", jolt, A, B); if (z - me.s.feet.z > .5f) note("drop", z - me.s.feet.z, A, B); z = me.s.feet.z; }
        if (!there) note("stays behind", length(vec2{B.x - me.s.feet.x, B.y - me.s.feet.y}), A, B); else if (std::fabs(me.s.feet.z - B.z) > .5f) note("other storey", std::fabs(me.s.feet.z - B.z), A, B);
    }
    printf("net: %s, %zu of %zu ways, %.1f km in %.0f s, %zu places\n", k < W.size() ? "so far" : "all", k, W.size(), metres / 1000, nowSeconds() - t0, S.size()); return 0;
}
