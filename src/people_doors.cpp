// Passers-by who come out of a house and go into one while somebody looks. The timetable has them begin and end at doors, and nobody may come into being or dissolve in sight: so nobody ever used a door that was looked at, and the end of a class was to be
// seen on the ways and never at its door. Where a house has rooms that are here, they begin behind the wall beside its door, walk to the leaf, which opens for them as for anybody (inside::follow), and go on along their way from the doorstep; the other way round when they go in.
// All of it is this player's own: who is where a few seconds later on their way is the timetable's again. Doors without rooms: as before.
#include "people.h"
#include "inside.h"
#include "nav.h"
#include <map>
struct Gateway { int k = -1, g = 0; float in = 0, out = 0 /* along the gate's +Y, which leads in: clear of the leaf on either side */, aside = 0 /* they keep to the right */; };
static std::vector<Gateway> gGates; static size_t gFor = 0;
template <class G_> static const Gateway* gateway(const G_& goals, int goal) {
    const auto& P = inside::plans(); if (goal < 0 || size_t(goal) >= goals.size() || P.empty()) return nullptr; if (gFor != goals.size() || gGates.empty()) { gFor = goals.size(); gGates.assign(goals.size(), Gateway{-2}); }
    Gateway& w = gGates[size_t(goal)]; if (w.k == -2) { w.k = -1; const vec3 p = goals[size_t(goal)].p; float best = 4.5f; if (goals[size_t(goal)].kind == 0) for (size_t k = 0; k < P.size(); k++) if (P[k].all.has(p, 8)) for (size_t g = 0; g < P[k].gate.size(); g++) { const auto& G = P[k].gate[g]; if (G.kind != 'd' || G.a != inside::OUT || !G.leaves) continue; const vec3 l = G.from(p); if (l.y > G.d0 + .3f || std::fabs(l.z) > 1.3f) continue; const float d = std::hypot(std::max(0.f, std::fabs(l.x) - G.w / 2), l.y - G.d0); if (d < best) best = d, w.k = int(k), w.g = int(g); }
        if (w.k >= 0) { const auto& G = P[size_t(w.k)].gate[size_t(w.g)]; const float leaf = G.lw / float(G.leaves) + .35f; w.out = std::min(G.d0, G.in) - (G.swing < 0 ? leaf : .6f); w.in = std::max(G.d1, G.in) + (G.swing < 0 ? .7f : leaf); w.aside = G.lw > 1.5f ? .22f * G.lw : 0; } }
    return w.k >= 0 ? &w : nullptr;
}
static const inside::Gate& gateOf(const Gateway& w) { return inside::plans()[size_t(w.k)].gate[size_t(w.g)]; }
static bool free(const Bvh& b, vec3 p, vec3 q) { for (float up : {.55f, 1.35f}) { const vec3 d{q.x - p.x, q.y - p.y, q.z - p.z}; const float L = length(d); if (L > .05f && b.occluded(p + vec3{0, 0, up}, d * (1 / L), L + .22f)) return false; } return true; }
static float floorAt(const Bvh* a, const Bvh* b, vec3 p) { float z = -1e9f; for (const Bvh* m : {a, b}) if (Bvh::Hit h; m && m->trace({p.x, p.y, p.z + .7f}, {0, 0, -1}, 1.7f, h) && h.n.z > .5f) z = std::max(z, p.z + .7f - h.t); return z < -1e8f ? p.z : z; }
// Can the eye see somebody who stands there, past the house and the walls of its rooms? A shut leaf counts for nothing: it may be of glass
bool People::doorSeen(vec3 p, const Bvh* walls) const {
    for (float side : {-.35f, 0.f, .35f}) for (float up : {.25f, 1.f, 1.7f}) { const vec3 d0 = p - eye; const float l0 = std::max(.1f, std::hypot(d0.x, d0.y)); const vec3 q{p.x - d0.y / l0 * side, p.y + d0.x / l0 * side, p.z + up}, d = q - eye; const float L = length(d); if (L < .6f || !((col && col->occluded(eye, d * (1 / L), L - .05f)) || (walls && walls->occluded(eye, d * (1 / L), L - .05f)))) return true; }
    return false;
}
// The way through a door from the place inside where nobody sees them to the doorstep. false: no rooms here, or no such place
bool People::doorWay(int goal, bool out, std::vector<vec3>& way) const {
    static std::map<int, double> again; if (const auto it = again.find(goal * 2 + out); it != again.end() && utc_ < it->second && utc_ > it->second - 2) return false; again[goal * 2 + out] = utc_ + .7;      // some hundred rays: not in every picture where it is in vain
    const Gateway* w = gateway(goals, goal); const Bvh* walls = w ? inside::wallsOf(w->k) : nullptr; if (!walls || !col) return false; const auto& P = inside::plans()[size_t(w->k)]; const auto& G = gateOf(*w); const float s = out ? -w->aside : w->aside; const vec3 step = goals[size_t(goal)].p; if (G.from(step).y > w->out + .4f && G.from(step).y > G.d0 - .2f) return false;
    vec3 in = G.to(s, w->in, 0), o = G.to(s, w->out, 0); in.z = floorAt(walls, nullptr, in); o.z = floorAt(col, walls, o); if (inside::roomAt(P, in + vec3{0, 0, 1}) == inside::OUT || !free(*walls, in, o) || !free(*col, o, step)) return false;
    vec3 best; bool any = false; for (float y : {.1f, .7f, 1.5f, 2.6f, 4.f}) { for (float x : {.7f, 1.1f, 1.7f, 2.6f, 3.8f}) for (float side : {-1.f, 1.f}) { if (any) continue; vec3 h = G.to(side * (G.w / 2 + x), w->in + y, 0); h.z = in.z; if (inside::roomAt(P, h + vec3{0, 0, 1}) == inside::OUT) continue; h.z = floorAt(walls, nullptr, h); if (std::fabs(h.z - in.z) > .12f || !free(*walls, in, h) || doorSeen(h, walls)) continue; best = h; any = true; } }
    if (!any) return false; again.erase(goal * 2 + out); way = {best, in, o, step}; if (!out) { way = {step, G.to(std::max(s, .3f), w->out - .25f, 0), in, best}; way[1].z = o.z; if (!free(*col, step, way[1])) way.erase(way.begin() + 1); } return true;
}
bool People::doorHas(int goal) const { const Gateway* w = gateway(goals, goal); return w && inside::wallsOf(w->k); }
void People::doorTake(Folk& f, int goal, std::vector<vec3> way, bool out, int row) { f.thr = out ? 1 : 2; f.thrWay = std::move(way); f.thrGoal = goal; f.thrS = out ? -.9f * row : 0; f.thrStill = 0; f.act = Folk::WALK; f.v = out ? .6f : f.v; f.stuck = f.wait = 0; if (!out) f.thrWay[0] = f.p; else { f.p = f.was = f.thrWay[0]; const vec3 d = f.thrWay[1] - f.p; f.yaw = f.yaw0 = std::atan2(d.y, d.x); } }
static vec3 along(const std::vector<vec3>& w, float s, vec3* dir = nullptr) { for (size_t k = 1; k < w.size(); k++) { const vec3 d = w[k] - w[k - 1]; const float l = std::hypot(d.x, d.y); if (s > l && k + 1 < w.size()) { s -= l; continue; } if (dir) *dir = l > .01f ? d * (1 / l) : vec3{1, 0, 0}; return w[k - 1] + d * (l > .01f ? std::min(1.f, std::max(0.f, s) / l) : 0); } return w.back(); }
void People::doorStep(Folk& f, float dt) {
    const Gateway* w = gateway(goals, f.thrGoal); const Bvh* walls = w ? inside::wallsOf(w->k) : nullptr; const bool out = f.thr == 1; if (!walls) { f.thr = 0; if (out) f.p = f.thrWay.back(), f.at = std::min(1, int(f.way.size())); else f.gone = f.lead < 0; return; }      // the rooms are given back when one is far away
    const auto& G = gateOf(*w); float all_ = 0; for (size_t k = 1; k < f.thrWay.size(); k++) all_ += std::hypot(f.thrWay[k].x - f.thrWay[k - 1].x, f.thrWay[k].y - f.thrWay[k - 1].y); const int me = int(&f - &all[0]); vec3 dir; const vec3 a = along(f.thrWay, f.thrS + .6f, &dir); float want = std::min(f.pace, 1.3f); bool stop = false;
    if (f.thrS >= all_ - .02f) { f.v = 0; if (out) { f.thr = 0; f.at = std::min(1, int(f.way.size())); f.think = 0; f.bestAt = -1; if (f.lead < 0) f.p = f.thrWay.back(); return; }
        f.act = Folk::STAND; if (f.lead >= 0) return; for (auto& o : all) if (o.on && o.lead == me && o.stuck < 10 && (o.thr != 2 || o.act != Folk::STAND)) return; if (!doorSeen(f.p, walls)) f.gone = true; return; }      // inside: gone when all friends are there and nobody sees them
    const vec3 l = G.from(f.p); const float to = (out ? 1.f : -1.f) * (l.y - G.in) /* metres before the leaf */, room = (out ? G.swing > 0 : G.swing < 0) ? G.lw / float(G.leaves) + .30f : .62f; if (to > 0 && to < room + .15f && f.thrS >= 0 && inside::opened(G.at) < .72f) stop = true;
    const auto near = [&](vec3 p, float r) { return std::fabs(p.z - f.p.z) < 1.5f && std::hypot(p.x - a.x, p.y - a.y) < r; }; stop = stop || near(feet, .8f); for (auto& o : others) stop = stop || near(o.p, .8f);
    if (f.thrStill < 12) for (auto& o : all) if (&o != &f && o.on && std::fabs(o.p.x - f.p.x) < 2 && std::fabs(o.p.y - f.p.y) < 2) {
        if (o.thr == 2 && o.act == Folk::STAND) continue; /* has arrived, behind the wall */ if (o.thr == f.thr && o.thrGoal == f.thrGoal && !(o.thr == 1 && o.thrS < 0) ? near(o.p, .55f) && (o.p.x - f.p.x) * dir.x + (o.p.y - f.p.y) * dir.y > .05f : !o.thr && near(o.p, .50f)) stop = true; if (!out && o.thr == 1 && o.thrGoal == f.thrGoal && to > 0 && to < room + .4f && o.thrS < all_ && G.from(o.p).y > w->out) stop = true; }      // whoever comes out goes first
    if (out && f.thrS < 0) { for (auto& o : all) if (&o != &f && o.on && o.thr == 1 && o.thrGoal == f.thrGoal && o.thrS >= 0 && o.thrS < .8f) stop = true; }
    f.v += clampf((stop ? 0 : want) - f.v, -4 * dt, 1.6f * dt); f.thrStill = f.v < .1f ? f.thrStill + dt : 0; const float was = f.thrS; f.thrS = std::min(all_, f.thrS + f.v * dt); if (was < 0 && f.thrS >= 0 && doorSeen(f.thrWay[0], walls)) { f.thrS = was; f.v = 0; if (f.thrStill > 0) f.thrStill += dt; }      // somebody looks round the corner by now
    const vec3 p = along(f.thrWay, f.thrS); f.p.x = p.x; f.p.y = p.y; if (f.thrS >= 0) f.p.z += (floorAt(walls, col, p) - f.p.z) * (1 - std::exp(-dt * 14)); const float y = std::atan2(dir.y, dir.x), e = std::remainder(y - f.yaw, 2 * PI); f.yaw += clampf(e, -4.5f * dt, 4.5f * dt); f.act = Folk::WALK;
}
// For whom the doors open (inside::follow): it goes by where somebody wants to, also while they wait before the leaf
void People::atDoors(const std::function<void(vec3, vec3)>& each) const { for (auto& f : all) if (f.on && f.thr && f.thrS >= 0 && f.act == Folk::WALK) { vec3 d; along(f.thrWay, f.thrS + .1f, &d); each(f.p, vec3{d.x, d.y, 0} * 1.25f); } }
