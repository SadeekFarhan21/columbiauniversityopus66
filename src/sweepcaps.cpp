// The end faces of open mouldings (MeshBuilder::sweep). Each is noted as it is made; when the world is finished they are gone through once:
//   - an end that lies in one plane with a wall (3 mm) and is covered by it is taken out, one that is covered in part goes 6 mm into its moulding: two faces in one plane flicker;
//   - with CAPCHECK=file, every end is held against the sides of its moulding: along the edge they share, two faces that look out of the same body run in opposite directions.
#include "world.h"
#include "core.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <functional>
#include <mutex>
#include <unordered_map>
void madeFewer(const std::vector<uint32_t>& gone);      // zfight.cpp
const char* madeWhere(size_t index);
namespace {
struct Cap { std::vector<vec3> t; vec3 out; float up; int pts; bool two; };      // its triangles, the way it should look, whether the profile runs upwards, points of the path, second end
std::vector<Cap> gCaps; std::mutex gLock; size_t gOld = 0;
struct K3 { int32_t x, y, z; bool operator==(const K3& o) const { return x == o.x && y == o.y && z == o.z; } };
K3 key(vec3 p) { return {int32_t(std::lround(p.x * 5000)), int32_t(std::lround(p.y * 5000)), int32_t(std::lround(p.z * 5000))}; }
uint64_t mix64(uint64_t h) { h ^= h >> 31; h *= 0x9E3779B97F4A7C15ull; return h ^ h >> 29; }
uint64_t hk(K3 k) { return mix64(mix64(mix64(uint32_t(k.x)) + uint32_t(k.y)) + uint32_t(k.z)); }
uint64_t ek(vec3 a, vec3 b) { return mix64(hk(key(a)) * 3 + hk(key(b))); }
uint64_t tk(vec3 a, vec3 b, vec3 c) { return hk(key(a)) + hk(key(b)) + hk(key(c)); }      // whichever corner comes first
struct Tally { size_t found = 0, tris = 0, good = 0, bad = 0, alone = 0, inside = 0, down = 0, two = 0, gone = 0, goneT = 0, back = 0; };
using Want = std::unordered_map<uint64_t, uint32_t>;
void through(Mesh& b, const std::vector<Cap>& caps, const Want& want, bool still, const char* name, FILE* f, Tally& T) {
    const size_t nt = b.i.size() / 3; auto P = [&](size_t t, int k) { return b.v[b.i[t * 3 + size_t(k)]].p; };
    std::vector<uint32_t> up; std::vector<std::pair<uint32_t, uint32_t>> found; for (size_t t = 0; t < nt; t++) { const vec3 a = P(t, 0), n = cross(P(t, 1) - a, P(t, 2) - a); const float L = length(n); if (L < 1e-9f || std::fabs(n.z) > .1f * L) continue; up.push_back(uint32_t(t)); auto it = want.find(tk(a, P(t, 1), P(t, 2))); if (it != want.end()) found.push_back({it->second, uint32_t(t)}); }
    if (found.empty()) return; std::vector<std::vector<uint32_t>> at(caps.size()); for (auto& q : found) at[q.first].push_back(q.second);
    auto N = [&](size_t t) { return normalize(cross(P(t, 1) - P(t, 0), P(t, 2) - P(t, 0))); };
    std::vector<int32_t> own(nt, -1); for (size_t c = 0; c < caps.size(); c++) { if (at[c].empty()) continue; T.found++; T.tris += at[c].size(); for (uint32_t t : at[c]) own[t] = int32_t(c); }
    if (f) {      // which way they look
        std::unordered_map<uint64_t, std::pair<int32_t, vec3>> edge; for (size_t c = 0; c < caps.size(); c++) for (uint32_t t : at[c]) for (int k = 0; k < 3; k++) edge[ek(P(t, k), P(t, (k + 1) % 3))] = {int32_t(c), N(t)};
        std::vector<int> same(caps.size()), opp(caps.size()); for (size_t t = 0; t < nt; t++) { vec3 n; bool have = false; for (int k = 0; k < 3; k++) for (int r = 0; r < 2; r++) { const vec3 a = P(t, r ? (k + 1) % 3 : k), e = P(t, r ? k : (k + 1) % 3); auto it = edge.find(ek(a, e)); if (it == edge.end() || own[t] == it->second.first) continue; if (!have) { n = N(t); have = true; } if (std::fabs(dot(n, it->second.second)) > .3f) continue; (r ? opp : same)[size_t(it->second.first)]++; } }
        for (size_t c = 0; c < caps.size(); c++) if (!at[c].empty()) { const vec3 n = N(at[c][0]), p = P(at[c][0], 0); const bool in = dot(n, caps[c].out) < 0; if (caps[c].up < 0) T.down++; if (caps[c].pts == 2) T.two++; const char* kind = nullptr;
            if (same[c] > opp[c])  /* as many of one as of the other: two mouldings that meet in one corner share the edge */ { T.bad++; kind = "against-its-sides"; } else if (opp[c]) T.good++; else { T.alone++; kind = "no-shared-edge"; } if (in) { T.inside++; kind = kind && *kind == 'a' ? kind : "inside-out-moulding"; }
            if (kind) fprintf(f, "%s %.2f %.2f %.2f points %d profile %s same %d opposite %d %s\n", kind, p.x, p.y, p.z, caps[c].pts, caps[c].up < 0 ? "down" : "up", same[c], opp[c], still ? madeWhere(size_t(at[c][0]) * 3) : name); }
    }
    // Which are covered: points on each end against every upright face within 3 mm that looks the same way
    struct Pt { vec3 p, n; uint32_t c; float w; bool hit = false; }; std::vector<Pt> pt; std::unordered_map<uint64_t, std::vector<uint32_t>> cell; const float CS = .4f; auto ck = [&](vec3 p) { return hk({int32_t(std::floor(p.x / CS)), int32_t(std::floor(p.y / CS)), int32_t(std::floor(p.z / CS))}); };
    for (size_t c = 0; c < caps.size(); c++) for (uint32_t t : at[c]) { const vec3 a = P(t, 0), u = P(t, 1) - a, v = P(t, 2) - a, n = N(t); const float A = length(cross(u, v)) / 2; for (int i = 0; i < 4; i++) for (int j = 0; i + j < 4; j++) { cell[ck(a + u * ((i + .3f) / 4.2f) + v * ((j + .3f) / 4.2f))].push_back(uint32_t(pt.size())); pt.push_back({a + u * ((i + .3f) / 4.2f) + v * ((j + .3f) / 4.2f), n, uint32_t(c), A / 10}); } }
    if (pt.empty()) return;
    for (uint32_t t : up) { const vec3 a = P(t, 0), q = P(t, 1), r = P(t, 2), n = N(t); vec3 lo{std::min({a.x, q.x, r.x}) - .004f, std::min({a.y, q.y, r.y}) - .004f, std::min({a.z, q.z, r.z}) - .004f}, hi{std::max({a.x, q.x, r.x}) + .004f, std::max({a.y, q.y, r.y}) + .004f, std::max({a.z, q.z, r.z}) + .004f};
        auto look = [&](std::vector<uint32_t>& L) { for (uint32_t k : L) { Pt& s = pt[k]; if (s.hit || dot(s.n, n) < .99f || std::fabs(dot(s.p - a, n)) > .003f || own[t] == int32_t(s.c) || (own[t] >= 0 && own[t] > int32_t(s.c))) continue; if (dot(cross(q - a, s.p - a), n) < -1e-6f || dot(cross(r - q, s.p - q), n) < -1e-6f || dot(cross(a - r, s.p - r), n) < -1e-6f) continue; s.hit = true; } };
        const int64_t x0 = int64_t(std::floor(lo.x / CS)), x1 = int64_t(std::floor(hi.x / CS)), y0 = int64_t(std::floor(lo.y / CS)), y1 = int64_t(std::floor(hi.y / CS)), z0 = int64_t(std::floor(lo.z / CS)), z1 = int64_t(std::floor(hi.z / CS));
        if (size_t(x1 - x0 + 1) * size_t(y1 - y0 + 1) * size_t(z1 - z0 + 1) > cell.size()) { for (auto& e : cell) look(e.second); continue; }
        for (int64_t z = z0; z <= z1; z++) for (int64_t y = y0; y <= y1; y++) for (int64_t x = x0; x <= x1; x++) { if (std::fabs(dot(vec3{(x + .5f) * CS, (y + .5f) * CS, (z + .5f) * CS} - a, n)) > CS * .9f) continue; auto it = cell.find(hk({int32_t(x), int32_t(y), int32_t(z)})); if (it != cell.end()) look(it->second); } }
    std::vector<float> all(caps.size()), hid(caps.size()); for (auto& s : pt) { all[s.c] += s.w; if (s.hit) hid[s.c] += s.w; }
    std::vector<uint32_t> gone; std::vector<uint8_t> moved(b.v.size()); for (size_t c = 0; c < caps.size(); c++) { if (hid[c] <= .02f * all[c]) continue; if (hid[c] > .97f * all[c]) { T.gone++; gone.insert(gone.end(), at[c].begin(), at[c].end()); } else { T.back++; const vec3 n = N(at[c][0]); for (uint32_t t : at[c]) for (int k = 0; k < 3; k++) { const uint32_t v = b.i[t * 3 + size_t(k)]; if (!moved[v]) { moved[v] = 1; b.v[v].p = b.v[v].p - n * .006f; } } } }
    if (gone.empty()) return; std::sort(gone.begin(), gone.end()); T.goneT += gone.size(); size_t to = 0, g = 0; for (size_t t = 0; t < nt; t++) { if (g < gone.size() && gone[g] == t) { g++; continue; } if (to != t) memcpy(&b.i[to * 3], &b.i[t * 3], 12); to++; } b.i.resize(to * 3); if (still) madeFewer(gone);
}
}
void capMade(const MeshBuilder& b, size_t i0, vec3 out, float up, int pts, bool two, size_t old) { Cap c{{}, b.xn(out), up, pts, two}; for (size_t k = i0; k < b.i.size(); k++) c.t.push_back(b.v[b.i[k]].p); std::lock_guard<std::mutex> l(gLock); gOld += old; if (!c.t.empty()) gCaps.push_back(std::move(c)); }
void sweepCaps(World& w) {
    const double t0 = nowSeconds(); const char* out = getenv("CAPCHECK"); FILE* f = out ? fopen(out, "w") : nullptr; size_t tris = 0; Want want; for (size_t c = 0; c < gCaps.size(); c++) { const auto& t = gCaps[c].t; tris += t.size() / 3; for (size_t q = 0; q + 2 < t.size(); q += 3) want[tk(t[q], t[q + 1], t[q + 2])] = uint32_t(c); }
    Tally S, M; through(w.st, gCaps, want, true, "", f, S); const double t1 = nowSeconds(); for (auto& p : w.protos) for (auto& l : p.lod) through(l, gCaps, want, false, p.name.c_str(), f, M);
    fprintf(stderr, "ends of mouldings: %zu made (%zu triangles), %zu in the still world, %zu in models; in one plane with a wall: %zu left out (%zu triangles), %zu set back, %.2f s (models %.2f)\n", gCaps.size(), tris, S.found, M.found, S.gone + M.gone, S.goneT + M.goneT, S.back + M.back, nowSeconds() - t0, nowSeconds() - t1);
    if (f) { for (auto* T : {&S, &M}) fprintf(f, "# %s: %zu ends found, %zu triangles; look the same way as their sides %zu, against them %zu, no edge in common %zu; the whole moulding inside out %zu; profiles that run down %zu, paths of two points %zu; left out %zu (%zu triangles), set back %zu\n", T == &S ? "still world" : "models", T->found, T->tris, T->good, T->bad, T->alone, T->inside, T->down, T->two, T->gone, T->goneT, T->back); fprintf(f, "# made %zu ends, %zu triangles; the ends as they were built until 26 December: %zu triangles\n", gCaps.size(), tris, gOld); fclose(f); }
    std::vector<Cap>().swap(gCaps);
}
