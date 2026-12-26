// The passers-by of the online game: everybody finds the same ones, at the same time in the same place (timetable.h), and nothing is sent for it. The timetable says who sets out where and when; here those who are near enough to be seen are
// put on their way, kept to their time by walking a little faster or slower, and taken away again, both only where the camera does not see it. All that they do on the way (making room, waiting at a kerb, talking, sitting down) is
// people.cpp, as natively. What may differ from one player to another: a step to the side, a wait at a kerb, what somebody does whose door is being looked at.
#include "people.h"
#include "person.h"
#include "quality.h"
#include "render.h"
#include "timetable.h"
#include "world.h"
#include <algorithm>
static constexpr float OUT = 30;      // metres beyond the reach that somebody may go before they are taken away
struct People::Clock {
    struct Round { Timetable::Trip trip; Timetable::Way a, b; vec2 yaw; uint8_t ways = 0 /* how many are found */; bool none = false /* there is no way */, gone = false /* they have been here, and through their last door */; int who = -1; float d = 0; };
    std::function<Moment(double)> sky; Timetable table; std::map<uint32_t, Round> rounds; struct Ask { int who; uint32_t id; int goal, seat; }; std::vector<Ask> asks; WaySearch search; uint32_t job = 0 /* whose way is looked for */; bool forAsk = false; Ask asked{};
    bool all = false /* everybody who should be there now is: from then on only where nobody looks */; int slot = 0, scanned = 0, turn = 0, next = 0; float fit = 1 /* fewer, where more are about than the tier draws */; vec3 at{0, 0, -999}; vec3 p, dir; float wide = -1; bool looks = false; Moment last; bool any = false; long work = 0, ways = 0; double was = 0; double ms = 0, most = 0; bool wasOff = true;
};
static float part(uint32_t id) { return hashf(int(id), 900); }
void People::byClock(std::function<Moment(double)> sky) { if (!clk) clk = new Clock; clk->sky = std::move(sky); }
void People::look(const Camera& c) { if (!clk) return; clk->p = c.p; clk->dir = c.dir(); clk->wide = std::cos(std::min(1.5f, c.fov * PI / 180 * .95f) + .15f); clk->looks = true; }
float People::reach() const { return gQ.reach; }
// Would nobody notice if somebody appeared or was gone there? Behind the camera and far enough that no shadow falls into the picture, behind a wall, or so far away that they are a few points high.
bool People::clockHidden(vec3 p) const {
    const vec3 d = p + vec3{0, 0, .9f} - eye; const float L = length(d); if (L > gQ.reach * .94f) return true; if (L < 9) return false; if (clk->looks && dot(d, clk->dir) < clk->wide * L && L > 24) return true;
    if (!col) return false; const vec3 side = vec3{-d.y, d.x, 0} * (.45f / L); for (const vec3 q : {vec3{0, 0, .85f} + side, vec3{0, 0, .85f} - side, vec3{0, 0, -.2f}}) { const vec3 e = d + q; const float l = length(e); if (!col->occluded(eye, e * (1 / l), l - .5f)) return false; } return true;
}
void People::clockLeave(int who) { for (auto& o : all) if (o.on && o.lead == who) { o.on = false; o.lead = -1; nOn--; } leave(all[size_t(who)]); }
// ---- who is about --------------------------------------------------------------------------------------------------------
void People::clockScan(int n) {      // some places of the timetable: is somebody of them near, now or soon?
    Clock& c = *clk; const auto sky = [&](double t) { return shared_ && c.sky ? c.sky(t) : now; }; const float R = gQ.reach, share = gQ.crowd * c.fit; for (; n > 0; n--) {
        const auto* t = c.table.at(c.slot, utc_, sky); if (++c.slot >= c.table.slots()) c.slot = 0; c.scanned++; if (!t || utc_ < t->begin - 30 || utc_ > t->end + 90 || part(t->id) >= share || c.rounds.count(t->id)) continue; if (c.table.near(*t, eye) > R + 20 || length(c.table.about(*t, utc_ + 15) - eye) > R + 100) continue;
        Clock::Round r; r.trip = *t; c.rounds.emplace(t->id, std::move(r)); }
}
void People::clockSearch(int work) {      // the ways, the most urgent first
    Clock& c = *clk; c.work += work; while (work > 0) {
        if (!c.search.busy() && c.job) {      // found
            if (c.forAsk) { Folk* f = c.asked.who < int(all.size()) ? &all[size_t(c.asked.who)] : nullptr; if (f && f->on && f->id == c.asked.id) { f->asked = false; if (c.search.found && f->act != Folk::SIT) { f->way = c.search.way.p; f->at = 1; f->goal = c.asked.goal; f->act = Folk::WALK; f->stuck = f->wait = f->think = 0; f->bestAt = -1; f->astray = true; } else f->left = 1; } }
            else if (auto it = c.rounds.find(c.job); it != c.rounds.end()) { auto& r = it->second; if (!c.search.found) r.none = true; else { (r.ways ? r.b : r.a) = std::move(c.search.way); r.ways++; if (r.ways == 1 && r.trip.kind == Timetable::STANDS) r.trip.rest = r.trip.begin + r.a.seconds(), r.trip.on = r.trip.rest + r.trip.stay; if (r.trip.kind == Timetable::SITS && r.ways == 1) r.trip.begin = r.trip.rest - r.a.seconds(); if (r.trip.kind == Timetable::NONE) r.trip.end = r.trip.begin + r.a.seconds(), r.ways = 2; else if (r.ways == 2) r.trip.end = r.trip.on + r.b.seconds(); } }
            c.job = 0; c.ways++; }
        if (!c.search.busy()) {
            c.forAsk = false; if (!c.asks.empty()) { c.asked = c.asks.front(); c.asks.erase(c.asks.begin()); const Folk* f = c.asked.who < int(all.size()) ? &all[size_t(c.asked.who)] : nullptr; if (!f || !f->on || f->id != c.asked.id) continue; const vec3 to = c.asked.seat >= 0 ? seats[size_t(c.asked.seat)].front : goals[size_t(c.asked.goal)].p; c.search.begin(nav, f->p, nav.nearest(f->p, 20), c.asked.seat >= 0 ? seats[size_t(c.asked.seat)].node : goals[size_t(c.asked.goal)].node, to, f->id * 7 + f->leg, f->pace); c.job = f->id; c.forAsk = true; work -= 20; continue; }
            Clock::Round* best = nullptr; float d = 1e9f; for (auto& q : c.rounds) { auto& r = q.second; if (r.ways > 1 || r.none) continue; const float u = length(c.table.about(r.trip, utc_ + 5) - eye) + (utc_ < r.trip.begin - 5 ? 60.f : 0.f); if (u < d) d = u, best = &r; } if (!best) return;
            const auto& t = best->trip; const vec3 a = goals[size_t(t.from)].p, b = goals[size_t(t.to)].p, m = t.kind == Timetable::SITS ? seats[size_t(t.mid)].front : t.kind ? goals[size_t(t.mid)].p : b; const int na = goals[size_t(t.from)].node, nb = goals[size_t(t.to)].node, nm = t.kind == Timetable::SITS ? seats[size_t(t.mid)].node : t.kind ? goals[size_t(t.mid)].node : nb;
            if (best->ways) c.search.begin(nav, m, nm, nb, b, t.id + 1, t.pace); else c.search.begin(nav, a, na, nm, m, t.id, t.pace); c.job = t.id; work -= 20; if (!c.search.busy()) { best->none = true; c.job = 0; } continue; }
        work = c.search.run(work); }
}
bool People::clockAsk(Folk& f, int to, int seat) { if (f.asked) return true; if (to < 0 && seat < 0) return false; clk->asks.push_back({int(&f - &all[0]), f.id, to, seat}); f.asked = true; return true; }
// puts somebody where the timetable has them now; openly: although the camera may be looking
bool People::clockPlace(uint32_t id, bool openly) {
    Clock& c = *clk; auto it = c.rounds.find(id); if (it == c.rounds.end()) return false; auto& r = it->second; const auto& t = r.trip; if (r.who >= 0 || r.gone || r.none || r.ways < 2 || utc_ < t.begin || utc_ > t.end - 2) return false; const bool two = t.kind != Timetable::NONE, there = two && utc_ >= t.rest && utc_ < t.on; const int leg = !two || utc_ < t.rest ? 0 : there ? 1 : 2; const auto& w = leg ? r.b : r.a; float gone = 0; const vec3 at = there ? t.kind == Timetable::SITS ? seats[size_t(t.mid)].p : r.b.p[0] : w.at(float(utc_ - (leg ? t.on : t.begin)), &gone);
    if (length(at - eye) > gQ.reach || atEye(at, openly ? 3 : 2)) return false; if (!openly && !clockHidden(at)) return false; for (auto& o : others) if (length(o.p - at) < 1.2f) return false;
    if (there && t.kind == Timetable::SITS && (seats[size_t(t.mid)].by >= 0 || sitters() == 0)) return false;
    const int s = slot(); Folk& f = all[size_t(s)]; f = Folk(); f.id = id; f.trip = id; f.leg = uint8_t(leg); f.on = true; nOn++; f.pace = t.pace; f.keep = .1f + .9f * hashf(int(id), 901); f.phase = hashf(int(id), 3); f.think = .4f * hashf(int(id), 902); f.p = f.was = at; r.who = s; made = int(id);
    // what they push along or lead has to go up no stairs on either way
    if (t.kind != Timetable::SITS) { f.way = r.a.p; f.goal = t.to; beside(f); if ((f.beside == 1 || f.beside == 2) && two && !level(r.b.p)) f.beside = 0, f.hold = Folk::NOTHING, f.arm = 0; f.pace = t.pace; }
    if (there && t.kind == Timetable::SITS) { sit(f, t.mid); f.left = float(t.on - utc_); f.act = Folk::SIT; const Seat& q = seats[size_t(t.mid)]; f.beside = q.kind == 2 && hashf(int(id), 96) < .5f ? 3 : 0; joins(f); f.left = float(t.on - utc_); return true; }
    if (there) { f.way.clear(); f.goal = -1; const vec3 d = r.a.p.back() - r.a.p[r.a.p.size() - 2]; f.yaw = std::atan2(d.y, d.x); f.aim = f.p + vec3{std::cos(f.yaw), std::sin(f.yaw), 0}; f.act = t.party > 1 ? Folk::TALK : hashf(int(id), 903) < .5f ? Folk::PHONE : Folk::STAND; f.left = float(t.on - utc_); }
    else { f.way = w.p; f.at = int(std::min(w.p.size() - 1, size_t(std::upper_bound(w.s.begin(), w.s.end(), gone + .05f) - w.s.begin()))); f.goal = leg || !two ? t.to : t.kind == Timetable::STANDS ? t.mid : -1; if (!leg && t.kind == Timetable::SITS && seats[size_t(t.mid)].by < 0) seats[size_t(t.mid)].by = s, f.seat = t.mid, nSit++; const vec3 d = f.way[size_t(f.at)] - f.p; f.yaw = std::atan2(d.y, d.x); f.v = f.pace; if (const Nav::Cell* q = nav.under(f.p, 1.5f)) f.p.z = f.was.z = nav.height({f.p.x, f.p.y, q->h()}); }
    if (t.party > 1) { party(f, f.beside ? 2 : t.party); for (auto& o : all) if (o.on && o.lead == s) o.trip = id; } return true;
}
// What now? The way they were on is done, or somebody has stood about long enough, or cannot get on.
void People::clockNext(Folk& f) {
    Clock& c = *clk; const int me = int(&f - &all[0]); if (f.asked) { f.left = .4f; if (f.act == Folk::WALK || f.act == Folk::WAIT) f.act = Folk::STAND; return; } auto it = c.rounds.find(f.trip); Clock::Round* r = it == c.rounds.end() ? nullptr : &it->second; const auto stand = [&] { f.act = Folk::STAND; f.left = .4f; }; const auto farther = [&] {      // not through a door that is being looked at: they go on somewhere else
        stand(); f.leg = uint8_t(std::min(250, std::max(3, f.leg + 1))); Rng q(uint64_t(f.id) * 31 + f.leg); int to = -1; for (int k = 0; k < 6 && to < 0; k++) { to = far(q, f.p); if (to >= 0 && goals[size_t(to)].kind > 1) to = -1; } if (to < 0 || !clockAsk(f, to, -1)) f.left = 1; };
    if (!r || r->who != me || f.leg > 2 || (f.goal < 0 && f.act == Folk::WALK && (f.leg == 2 || r->trip.kind == Timetable::NONE)) /* the door they were going to is looked at */) { if (r && r->who != me && f.leg < 3) f.leg = 2; farther(); return; } const auto& t = r->trip; const bool two = t.kind != Timetable::NONE; const auto on = [&](const Timetable::Way& w) { f.way = w.p; f.at = 1; f.goal = t.to; f.leg = 2; f.act = Folk::WALK; f.stuck = f.wait = f.think = f.since = 0; f.bestAt = -1; f.astray = false; };
    if (f.leg == 1) { if (f.act != Folk::STAND || utc_ >= t.on - 1 || t.kind == Timetable::SITS) on(r->b); else f.left = float(t.on - utc_); return; }
    const vec3 end = f.leg || !two ? goals[size_t(t.to)].p : t.kind == Timetable::SITS ? seats[size_t(t.mid)].front : goals[size_t(t.mid)].p; const float L = length(vec2{end.x - f.p.x, end.y - f.p.y});
    if (L > 5) { stand(); if (!clockAsk(f, f.leg || !two ? t.to : t.kind == Timetable::STANDS ? t.mid : -1, !f.leg && t.kind == Timetable::SITS ? t.mid : -1)) farther(); return; }      // stuck on the way: another one from here
    if (f.leg || !two) { farther(); return; }
    f.leg = 1; if (t.kind == Timetable::SITS) { Seat& q = seats[size_t(t.mid)]; bool free = q.by == me && sitters() > 0 && L < 1 && utc_ < t.on - 20 && length(vec2{q.p.x - feet.x, q.p.y - feet.y}) > .7f; for (auto& o : others) free = free && length(vec2{q.p.x - o.p.x, q.p.y - o.p.y}) > .7f; if (free) { f.act = Folk::SIT; f.side = f.bag = 0; f.v = 0; f.down = 0; f.up = false; f.from = f.p; f.goal = -1; f.way.clear(); joins(f); f.left = float(t.on - utc_); return; } if (q.by == me) { q.by = -1; nSit--; } f.seat = -1; on(r->b); return; }
    if (utc_ > t.on - 4 || length(vec2{f.p.x - feet.x, f.p.y - feet.y}) < 3 || taken(f, f.p, 1.3f)) { on(r->b); return; }
    bool friends = false; for (auto& o : all) friends = friends || (o.on && o.lead == me); f.act = friends ? Folk::TALK : hashf(int(f.id), 903) < .5f ? Folk::PHONE : Folk::STAND; f.goal = -1; f.left = float(t.on - utc_); f.aim = f.p + vec3{std::cos(f.yaw), std::sin(f.yaw), 0};
}
void People::clockFresh() { Clock& c = *clk; again(); c.rounds.clear(); c.asks.clear(); c.job = 0; c.all = false; c.slot = c.scanned = 0; c.fit = 1; if (c.table.ready()) c.table.forget(); placed = now; c.any = true; }
// ---- once a picture -------------------------------------------------------------------------------------------------------
void People::clockStep(float dt) {
    Clock& c = *clk; c.turn++; if (!c.table.ready()) {
        std::vector<Timetable::Goal> g; for (auto& q : goals) g.push_back({q.p, q.w, q.node, q.kind}); std::vector<Timetable::Seat> s; for (auto& q : seats) s.push_back({q.p, q.kind, q.w, q.node}); for (size_t k = 0; k < s.size(); k++) if (s[k].first < 0) { s[k].first = int(k); std::vector<size_t> row{k}; for (size_t i = 0; i < row.size() && row.size() < 3; i++) for (size_t j = 0; j < s.size() && row.size() < 3; j++) if (s[j].first < 0 && nextTo(seats[row[i]], seats[j])) s[j].first = int(k), s[j].place = int(row.size()), row.push_back(j); } c.table.set(nav, std::move(g), std::move(s)); }
    // another day by hand, or the player is somewhere else at once: all anew
    const bool jump = c.any && (int(now.day) != int(placed.day) || [&] { const float j = std::fabs(now.hour - placed.hour); return j > .35f && j < 23.6f; }()); if (jump && (held > .4f || dt <= 0 || shared_)) clockFresh(); if (std::fabs(utc_ - c.was) > 6 && c.any && nOn) clockFresh(); c.was = utc_;      // the second: the page was hidden, or the computer slept
    if (!c.any || shared_) placed = now; c.any = true; if (c.at.z > -900 && length(eye - c.at) > 40) c.all = false, c.scanned = 0; c.at = eye; full = c.all;
    const double t0 = nowSeconds(); const bool filling = !c.all; clockScan(filling ? 160 : c.table.slots() / 60 + 1);
    // unit of work: a third of a microsecond natively, about twice that in a browser, more on a telephone. By count, because a browser's clock may be too blunt; and by the clock, so that a slow computer does less
    for (int k = 0, n = filling ? 10 : 5; k < n; k++) { clockSearch(180); if (nowSeconds() - t0 > (filling ? .0014 : .0008)) break; }
    int waits = 0, put = 0, about = 0; const float R = gQ.reach; for (auto it = c.rounds.begin(); it != c.rounds.end();) {
        auto& r = it->second; if (r.who >= 0 && (!all[size_t(r.who)].on || all[size_t(r.who)].id != it->first)) r.who = -1, r.gone = true;      /* through a door */ const bool over = utc_ > r.trip.end + 60; const vec3 at = c.table.about(r.trip, utc_); if (r.who < 0 && c.job != it->first && (over || length(at - eye) > R + 170)) { it = c.rounds.erase(it); continue; }
        const bool now_ = utc_ > r.trip.begin && utc_ < r.trip.end - 2 && !r.gone && !r.none; about += r.who >= 0; if (now_ && r.who < 0 && part(it->first) < gQ.crowd * c.fit) { if (r.ways < 2) waits += length(at - eye) < R; else if (put < (filling ? 12 : 3)) put += clockPlace(it->first, filling); }
        ++it; }
    if (!c.all && c.scanned >= c.table.slots() && !waits && put == 0) c.all = true;
    // kept to their time; and taken away where they are too far, or too many
    int n = 0; const float share = gQ.crowd * c.fit; int looks = 0; for (size_t k = 0; k < all.size(); k++) { Folk& f = all[k]; if (!f.on || !f.trip) continue; const float d = length(f.p - eye); n += d < R; if (f.lead >= 0) continue; auto it = c.rounds.find(f.trip); auto* r = it != c.rounds.end() && it->second.who == int(k) ? &it->second : nullptr;
        f.haste = 1; if (r && !f.astray && f.leg < 3 && f.leg != 1 && (f.act == Folk::WALK || f.act == Folk::WAIT) && f.at < int(f.way.size())) { const auto& w = f.leg ? r->b : r->a; float want_ = 0; w.at(float(utc_ - (f.leg ? r->trip.on : r->trip.begin)), &want_); if (f.at < int(w.s.size())) { const float late = want_ - (w.s[size_t(f.at)] - length(vec2{w.p[size_t(f.at)].x - f.p.x, w.p[size_t(f.at)].y - f.p.y})); f.haste = clampf(1 + late / 14, .8f, 1.22f); if (std::fabs(late) > 25 && dt > 0 && looks < 6 && (looks++, clockHidden(f.p)) && clockHidden(w.at(float(utc_ - (f.leg ? r->trip.on : r->trip.begin))))) { r->who = -1; clockLeave(int(k)); continue; } /* held up at a kerb: where nobody sees either place they are on time again */ } }
        if (d > R + 80 || ((d > R + OUT || part(f.trip) >= share) && looks < 6 && (looks++, clockHidden(f.p)))) { bool all_ = d > R + 80; if (!all_) { all_ = true; for (auto& o : all) if (o.on && o.lead == int(k) && !clockHidden(o.p)) all_ = false; } if (all_) { if (r) r->who = -1; clockLeave(int(k)); } } }
    // more about than this device draws: a smaller part of them, the same part for every device of its kind; slowly, and back again
    c.fit = clampf(c.fit + (n > gQ.folk ? -.10f : n < gQ.folk * .8f ? .06f : 0) * std::min(dt, .1f), .15f, 1); const double ms = (nowSeconds() - t0) * 1e3; c.ms += ms; c.most = std::max(c.most, ms); c.next = n; (void)about;
}
bool People::fill(const Moment& m, vec3 e, float ms) { if (!clk || want == OFF) return true; const double t0 = nowSeconds(); do step(m, e, {0, 0, -99}, {0, 0}, 0); while (built && !goals.empty() && !clk->all && nowSeconds() - t0 < ms * .001); return goals.empty() || clk->all; }
std::string People::said() const {
    if (!clk) return ""; const Clock& c = *clk; int n = 0, ok = 0; std::vector<float> off; for (size_t k = 0; k < all.size(); k++) { const Folk& f = all[k]; if (!f.on) continue; n++; if (f.lead >= 0) continue; auto it = c.rounds.find(f.trip); if (it == c.rounds.end() || it->second.who != int(k) || f.leg > 2) continue; ok++; const auto& r = it->second; const vec3 at = f.leg == 0 ? r.a.at(float(utc_ - r.trip.begin)) : f.leg == 1 ? f.p : r.b.at(float(utc_ - r.trip.on)); off.push_back(length(vec2{at.x - f.p.x, at.y - f.p.y})); }
    std::sort(off.begin(), off.end()); char b[300]; snprintf(b, sizeof b, "%d about, %zu walks known, part %.2f, %s; off the timetable: middle %.1f m, 9 of 10 under %.1f; %ld ways, %.3f ms a picture on the average, %.2f at most", n, c.rounds.size(), gQ.crowd * c.fit, c.all ? "all there" : "coming", off.empty() ? 0.f : off[off.size() / 2], off.empty() ? 0.f : off[off.size() * 9 / 10], c.ways, c.ms / std::max(1, c.turn), c.most); return b;
}
// ---- other people who are no passers-by ------------------------------------------------------------------------------------
bool People::byOther(const Folk& f, float dt) { for (auto& o : others) if (std::fabs(o.p.x - f.p.x) < 5 && std::fabs(o.p.y - f.p.y) < 5 && asideOf(const_cast<Folk&>(f), dt, o.p, o.v)) return true; return false; }
void People::push(vec2& p, float r, float z) const {
    if (!clk || want == OFF || !built) return; const int k0 = int((p.y + 800) / 4) * 512 + int((p.x + 700) / 4); for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) { auto it = cell.find(k0 + j * 512 + i); if (it == cell.end()) continue; for (int k : it->second) { if (k >= int(all.size())) continue; const Folk& f = all[size_t(k)]; if (!f.on || std::fabs(f.p.z - z) > 1.2f) continue; const float R = r + (f.act == Folk::SIT ? .12f : .20f); const vec2 e{p.x - f.p.x, p.y - f.p.y}; const float l = length(e); if (l < R && l > .01f) p = p + e * ((R - l) / l); } }
}
// CLOCK=UNIX --crowd: two programs that begin at other times, in other places, with a player who stands in the way of one of them: do they show the same people where both can see them?
void clockTest(World& w, People& P) {
    static People Q; Q.build(w, *P.col); Q.set(People::FEW); Q.byClock(nullptr); Moment m = {}; m.day = 288; m.hour = 12.95f; m.weather = W_FAIR; if (const char* e = getenv("AT")) sscanf(e, "%f,%f,%d", &m.day, &m.hour, &m.weather); const double from = P.start_; const float dt = 1 / 30.f; const vec3 a{-30, -98, w.groundZ(-30, -98) + 1.7f}, b{35, -80, w.groundZ(35, -80) + 1.7f};
    P.stage(m, a); printf("first: %s\n", P.said().c_str()); Q.startAt(from + 240); bool two = false; std::vector<float> off; long both = 0, one = 0; float leap = 0; std::map<uint32_t, vec3> was; long pops = 0, popsSeen = 0;
    for (int k = 0; k < 30 * 420; k++) {
        P.step(m, a, a - vec3{0, 0, 1.7f}, {0, 0}, dt); if (!two && P.utc_ >= Q.start_) { two = true; Q.stage(m, b); printf("second: %s\n", Q.said().c_str()); } else if (two) Q.step(m, b, b - vec3{0, 0, 1.7f}, {0, 0}, dt);
        std::map<uint32_t, vec3> now_; for (auto& f : P.all) if (f.on) now_[f.id] = f.p; if (!was.empty()) { for (auto& q : now_) if (auto it = was.find(q.first); it != was.end()) leap = std::max(leap, length(vec2{q.second.x - it->second.x, q.second.y - it->second.y})); else pops++, popsSeen += length(q.second - a) < P.reach() * .94f && !P.clockHidden(q.second); for (auto& q : was) if (!now_.count(q.first)) pops++, popsSeen += length(q.second - a) < 35 && P.seen(q.second, 35); } was.swap(now_);
        if (two && k % 150 == 0) for (auto& f : P.all) if (f.on && length(f.p - a) < 90 && length(f.p - b) < 90) { const Folk* o = nullptr; for (auto& g : Q.all) if (g.on && g.id == f.id) o = &g; if (!o) { one++; continue; } both++; off.push_back(length(vec2{f.p.x - o->p.x, f.p.y - o->p.y})); } }
    std::sort(off.begin(), off.end()); printf("first: %s\nsecond: %s\n", P.said().c_str(), Q.said().c_str()); printf("the same people: %ld looks at somebody whom both see, %ld whom only the first sees; apart by %.2f m in the middle, 9 of 10 under %.2f, 99 of 100 under %.2f\nlongest step in a picture %.2f m; %ld came or went, %ld of them in plain sight\n", both, one, off.empty() ? 0.f : off[off.size() / 2], off.empty() ? 0.f : off[off.size() * 9 / 10], off.empty() ? 0.f : off[off.size() * 99 / 100], leap, pops, popsSeen);
}
