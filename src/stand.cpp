#include "stand.h"
#include "core.h"
#include "person.h"
namespace stances {
static const char* NAME[WAYS] = {"wait", "wait_lean", "wait_pocket", "wait_pockets", "wait_hip", "wait_clasp", "listen_folded", "listen_straps"};
int clip(uint8_t way) { static int C[WAYS]; static bool named = false; if (!named) { named = true; personLoad(); for (int k = 0; k < WAYS; k++) C[k] = personClip(NAME[k]); } return C[way < WAYS ? way : 0]; }
static uint8_t choose(int id, long beat, uint8_t was, bool hands, const PersonDraw& d, uint32_t taken) {
    static const float OFTEN[WAYS] = {.8f, 1.6f, 1.3f, 1.1f, .7f, .7f, 1.1f, 1.f}; float best = -1; uint8_t to = PLAIN;      // of all that are free the one with the highest throw
    for (int k = 0; k < WAYS; k++) { if ((!hands && k > LEAN) || (k == STRAPS && !d.bag) || ((k == POCKET || k == POCKETS) && d.build > 3 && d.build < 7) /* their fingers come through the trousers */ || (k == CLASP && d.coat && d.build == 7) /* and these go under in the coat */) continue; float f = OFTEN[k] * (.25f + hashf(id * 53 + int(beat % 100000) * 7, 60 + k)); if (k == was) f *= .1f; if (d.coat && d.build && (k <= LEAN || k == HIP)) f *= .2f; /* a hand that hangs is lost in a long coat */ if (taken >> k & 1) f *= .01f; if (f > best) best = f, to = uint8_t(k); } return to;
}
void step(Stance& s, int id, double t, float dt, bool hands, const PersonDraw& d, const std::function<uint32_t()>& taken) {
    const double P = 22 + 34 * hashf(id, 58), a = t / P + hashf(id, 59); const long beat = long(std::floor(a)); const double left = (1 - (a - double(beat))) * P; const bool stays = hands || s.way <= LEAN;
    if (s.beat != beat && (s.on < .06f || s.beat < 0)) s.way = choose(id, beat, s.beat < 0 ? uint8_t(WAYS) : s.way, hands, d, taken()), s.beat = beat; else if (!stays && s.on < .06f) s.way = PLAIN;
    const float to = s.beat == beat && left > .95 && (hands || s.way <= LEAN) ? 1.f : 0.f; s.on += clampf(to - s.on, -dt / .85f, dt / 1.2f);
}
bool elsewhere(Stance& s, float dt, bool here, float view, float pitch) {
    if (here || std::fabs(std::remainder(view - s.view, 2 * PI)) > .02f || std::fabs(pitch - s.pitch) > .02f) s.still = 0, s.view = view, s.pitch = pitch; else s.still += dt; return s.still > 90;
}
}
