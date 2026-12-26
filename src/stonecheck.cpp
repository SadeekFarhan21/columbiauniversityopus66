// Stone pieces that end wrongly or run through each other: `morningside --stone OUT.txt` (work in progress)
#include "world.h"
#include "core.h"
#include <cstdio>
#include <cstring>
#include <map>
const char* madeWhere(size_t index);      // zfight.cpp
int stoneTest(World& w, const std::string& file) {
    if (const char* d = getenv("STONEDUMP")) {
        FILE* f = fopen(d, "wb"); if (!f) return 1; std::map<std::string, uint32_t> id; const auto& m = w.st; std::vector<uint32_t> to(m.v.size(), ~0u), I, S; std::vector<Vtx> V;
        for (size_t i = 0; i + 2 < m.i.size(); i += 3) { const Vtx *q[3] = {&m.v[m.i[i]], &m.v[m.i[i + 1]], &m.v[m.i[i + 2]]}; const int k = q[0]->mat; const vec3 c = (q[0]->p + q[1]->p + q[2]->p) * (1 / 3.f);
            if (c.x < -345 || c.x > 345 || c.y < -420 || c.y > 330 || c.z < 5 || c.z > 80 || k == M_LEAF || k == M_LAWN || k == M_IVY || k == M_GLASS || k == M_CITYWALL || k == M_CITYROOF) continue;
            if (c.z > w.groundZ(c.x, c.y) + 9) continue;
            const std::string s = madeWhere(i); auto it = id.find(s); if (it == id.end()) it = id.emplace(s, uint32_t(id.size())).first;
            for (int e = 0; e < 3; e++) { uint32_t& t = to[m.i[i + size_t(e)]]; if (t == ~0u) { t = uint32_t(V.size()); V.push_back(*q[e]); } I.push_back(t); } S.push_back(it->second); }
        const uint32_t n[2] = {uint32_t(V.size()), uint32_t(I.size())}; fwrite(n, 4, 2, f); fwrite(V.data(), sizeof(Vtx), V.size(), f); fwrite(I.data(), 4, I.size(), f); fwrite(S.data(), 4, S.size(), f);
        fclose(f); f = fopen((std::string(d) + ".names").c_str(), "w"); for (auto& e : id) fprintf(f, "%d %s\n", int(e.second), e.first.c_str()); fclose(f); fprintf(stderr, "stone: %zu triangles written\n", S.size());
    }
    (void)file; return 0;
}
