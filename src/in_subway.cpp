// 116th Street-Columbia University, the station of the 1 train under Broadway (Heins & LaFarge, 1904; platforms lengthened southwards in 1910 and 1948, restored in 2003).
// Two platforms along the walls, three tracks between them, a low mezzanine across all of it under 116th Street with four stairs to the pavement, and an exit of the uptown platform towards 115th Street.
// Places: OpenStreetMap (platforms, tracks), the five stairs of src/world.cpp. Heights and measures: photographs of the Historic American Engineering Record (NY-122, 26 to 28), of Wikimedia Commons and of subwaynut.com, read by eye and with known sizes
// (tiles of 3 by 6 inches, columns every 15 feet, steel of the tracks every 5 feet, risers of 7 inches); the landmarks report LP-1096 names the parts.
#include "inside_kit.h"
#include "lettering.h"
using namespace inside;
namespace {
// ---- heights: platform, mezzanine, rail and bed of the tracks; undersides of the beams over the old platforms, the lengthened ones and the mezzanine
constexpr float P = 33.70f, RISER = .182f, M = P + 17 * RISER, RAIL = P - 1.10f, BED = RAIL - .36f, CO = P + 3.52f, CE = P + 2.92f, CM = M + 2.42f, CT = P + 3.95f, SLAB = .68f;
// ---- across: distances from the middle track. The station is the same on both sides
constexpr float XC = -142.0f, TRK = 3.60f, COLT = 1.80f, EDGE = 5.05f, COL = 5.97f, HALF = .23f, WALL = 11.80f, WALLX = 8.95f;
// ---- along
constexpr float N0 = -48.0f, OLD = -154.7f, S0 = -211.0f, BAY = 4.572f, FT5 = BAY / 3;
constexpr float RUN = .285f, SW = 2.0f, TOP2 = -76.4f, FOOT2 = TOP2 - 16 * RUN, FOOT1 = FOOT2 - 11.0f, TOP1 = FOOT1 + 16 * RUN, LIFT = FOOT1 + 2.0f /* here the roof steps up to that of the mezzanine */, FARE = -74.3f, MN = -69.75f, WELL = FOOT2 + .95f;
constexpr float LX0 = 122.95f, LX1 = 124.73f, SFOOT = -78.27f, NFOOT = -69.53f;      // foot of the stairs from Broadway, east side
constexpr float XY0 = -169.6f, XY1 = -165.0f, XZ = P - 4 * .17f;                      // the way out to 115th Street
// ---- what things are made of (measures first: these are only tints yet)
const Look TILEW = look::TILES.tint({233, 232, 224}).args(15, 2), BUFF{fin(F_BRICK), {196, 150, 92}, 1, 0}, BLUE = look::TILES.tint({84, 130, 184}).args(8, 0), GREEN{fin(F_TILE), {92, 108, 98}, 20, 0}, FAIENCE{fin(F_PAINT), {100, 116, 104}, 60}, GOLD{fin(F_PAINT), {214, 180, 110}, 60}, NAVY{fin(F_MOSAIC), {34, 42, 84}, 0, 8}, AQUA = look::TILES.tint({128, 176, 184}).args(8, 0);
const Look FLOOR = look::TILES.tint({150, 150, 146}).args(30, 0), COVE{fin(F_CONCRETE), {128, 128, 126}}, YEL{fin(F_RUBBER), {214, 170, 52}}, CEIL{fin(F_PLASTER), {190, 186, 164}, 60, 60}, STEELG{fin(F_IRON), {92, 98, 92}}, STEELD{fin(F_IRON), {54, 54, 52}}, COLG{fin(F_IRON), {58, 104, 80}}, BLK{fin(F_IRON), {34, 34, 36}}, DIRT{fin(F_CONCRETE), {76, 70, 64}}, TIE{WOOD, {70, 58, 48}, 10}, RAILS{fin(F_STEEL), {150, 146, 140}}, RUSTY{fin(F_IRON), {96, 72, 54}}, STAINL = look::STEEL, TREAD{fin(F_CONCRETE), {132, 132, 128}}, SIGN{fin(F_PAINT), {26, 26, 28}, 50}, WHITE{fin(F_PAINT), {240, 240, 238}, 50}, RED{fin(F_PAINT), {196, 36, 36}, 50}, SOOT{fin(F_DARK), {14, 14, 14}};
typedef std::vector<vec2> Path;
struct Station {
    Kit& k; explicit Station(Kit& q) : k(q) {}
    static float X(int s, float u) { return XC + s * u; }
    // a face whose front looks along n, whichever way its corners go round
    void face(vec3 a, vec3 b, vec3 c, vec3 d, vec3 n, const Look& l) { const Mat m = k.use(l); if (dot(cross(b - a, c - a), n) >= 0) k.quad(a, b, c, d, m); else k.quad(b, a, d, c, m); }
    void tri(vec3 a, vec3 b, vec3 c, vec3 n, const Look& l) { const Mat m = k.use(l); if (dot(cross(b - a, c - a), n) >= 0) k.tri(a, b, c, m); else k.tri(a, c, b, m); }
    void box(int s, float u0, float u1, float y0, float y1, float z0, float z1, const Look& l, int skip = 0) { const float a = X(s, u0), b = X(s, u1); if (s < 0) skip = (skip & ~3) | (skip & 1) << 1 | (skip & 2) >> 1; k.slab({std::min(a, b), y0, z0}, {std::max(a, b), y1, z1}, l, skip); }
    void level(int s, float u0, float u1, float y0, float y1, float z, bool up, const Look& l) { face({X(s, u0), y0, z}, {X(s, u1), y0, z}, {X(s, u1), y1, z}, {X(s, u0), y1, z}, {0, 0, up ? 1.f : -1.f}, l); }
    void along(int s, float u, float y0, float y1, float z0, float z1, bool toTracks, const Look& l) { face({X(s, u), y0, z0}, {X(s, u), y1, z0}, {X(s, u), y1, z1}, {X(s, u), y0, z1}, {toTracks ? -float(s) : float(s), 0, 0}, l); }
    void across(int s, float u0, float u1, float y, float z0, float z1, bool north, const Look& l) { face({X(s, u0), y, z0}, {X(s, u1), y, z0}, {X(s, u1), y, z1}, {X(s, u0), y, z1}, {0, north ? 1.f : -1.f, 0}, l); }

    // ---- the roof: flat arches of concrete between steel beams five feet apart; every third beam over the old platforms has a band of leaves cast on it
    void arches(float x0, float x1, float y0, float y1, float z, float rise, bool leaves) {
        const int n = std::max(1, int(std::lround((y1 - y0) / FT5))); const float d = (y1 - y0) / n, w = .15f;
        for (int i = 0; i < n; i++) { const float a = y0 + i * d + w / 2, b = a + d - w; k.skin(5, 1, [&](float s, float t) { return vec3{mixf(x0, x1, t), mixf(a, b, s), z + rise * (1 - (2 * s - 1) * (2 * s - 1))}; }, [&](float s, float t) { return vec2{(x1 - x0) * t, d * s}; }, CEIL, {(x0 + x1) / 2, (a + b) / 2, z - 40}); }
        for (int i = 0; i <= n; i++) { const float y = y0 + i * d; const bool big = leaves && i % 3 == 0; k.slab({x0, y - (big ? .13f : w / 2), z - (big ? .10f : .03f)}, {x1, y + (big ? .13f : w / 2), z + .02f}, CEIL, 32); }
    }
    // ---- walls: a cove at the foot, long buff bricks, white tiles
    void dado(int s, float u, float y0, float y1, float z) { along(s, u - .035f, y0, y1, z, z + .10f, true, COVE); level(s, u - .035f, u, y0, y1, z + .10f, true, COVE); along(s, u - .015f, y0, y1, z + .10f, z + .76f, true, BUFF); level(s, u - .03f, u, y0, y1, z + .79f, true, BUFF); along(s, u - .03f, y0, y1, z + .76f, z + .79f, true, BUFF); }
    void dadoAcross(int s, float u0, float u1, float y, float z, bool north) { const float o = north ? 1.f : -1.f; across(s, u0, u1, y + o * .03f, z, z + .10f, north, COVE); across(s, u0, u1, y + o * .015f, z + .10f, z + .79f, north, BUFF); level(s, u0, u1, std::min(y, y + o * .03f), std::max(y, y + o * .03f), z + .79f, true, BUFF); }
    // a line of blue tiles on the wall, from corner to corner
    void line(int s, float u, std::vector<vec2> p, bool closed, float w = .078f) { const int n = int(p.size()); for (int i = 0; i + (closed ? 0 : 1) < n; i++) { vec2 a = p[size_t(i)], b = p[size_t((i + 1) % n)]; const bool up = std::fabs(a.x - b.x) < 1e-4f; if (up) along(s, u - .004f, a.x - w / 2, a.x + w / 2, std::min(a.y, b.y) - w / 2, std::max(a.y, b.y) + w / 2, true, BLUE); else along(s, u - .004f, std::min(a.x, b.x) + w / 2, std::max(a.x, b.x) - w / 2, a.y - w / 2, a.y + w / 2, true, BLUE); } }
    // the plaque on the line between two panels: a frame of faience, in it a wreath round the number or the figures of the seal
    void plaque(int s, float u, float y, bool number) {
        const float z = P + .06f; box(s, u - .06f, u, y - .36f, y + .36f, z + 2.62f, z + 3.40f, FAIENCE); box(s, u - .085f, u - .06f, y - .29f, y + .29f, z + 2.70f, z + 2.74f, FAIENCE); box(s, u - .085f, u - .06f, y - .29f, y + .29f, z + 3.30f, z + 3.34f, FAIENCE); for (int e : {-1, 1}) { box(s, u - .085f, u - .06f, y + e * .27f - .02f, y + e * .27f + .02f, z + 2.74f, z + 3.30f, FAIENCE); box(s, u - .10f, u, y + e * .22f - .09f, y + e * .22f + .09f, z + 2.40f, z + 2.60f, GOLD); box(s, u - .07f, u, y + e * .44f - .06f, y + e * .44f + .06f, z + 2.70f, z + 3.12f, FAIENCE); }
        box(s, u - .06f, u, y - .12f, y + .12f, z + 2.42f, z + 2.60f, FAIENCE);
        const vec3 c{X(s, u - .075f), y, z + 3.02f}; std::vector<vec3> ring; for (int i = 0; i <= 20; i++) { const float t = i * 2 * PI / 20; ring.push_back(c + vec3{0, .175f * std::cos(t), .23f * std::sin(t)}); } k.bent(ring, .038f, GOLD, 6); k.soft(true); std::vector<vec3> disc; for (int i = 0; i < 20; i++) tri(c + vec3{s * .010f, 0, 0}, {c.x + s * .010f, ring[size_t(i)].y, ring[size_t(i)].z}, {c.x + s * .010f, ring[size_t(i) + 1].y, ring[size_t(i) + 1].z}, {-float(s), 0, 0}, NAVY); k.soft(false);
        if (number) k.letters(c + vec3{0, 0, -.065f}, s > 0 ? -PI / 2 : PI / 2, "116", .13f, GOLD, 1, 0, 0); else { k.turned({{.055f, -.12f}, {.06f, -.02f}, {.035f, .05f}, {.03f, .08f}, {.032f, .11f}, {0, .14f}}, c, 8, GOLD); for (float e : {-.09f, .08f}) k.turned({{.022f, -.12f}, {.026f, -.04f}, {.016f, -.01f}, {.02f, .02f}, {0, .04f}}, c + vec3{0, e, 0}, 6, GOLD); }
    }
    void tablet(int s, float u, float y) {      // COLUMBIA UNIVERSITY in mosaic, with the book and the lamp at its shoulders
        const bool old = u > WALLX + 1; const float z1 = P + (old ? 2.89f : CE - P - .17f), z0 = z1 - .80f; along(s, u - .006f, y - .885f, y + .885f, z0 - .08f, z1 + .039f, true, BLUE); along(s, u - .006f, y - 1.01f, y + 1.01f, z1 - .235f, z1 + .039f, true, BLUE); along(s, u - .010f, y - .805f, y + .805f, z0, z1, true, FAIENCE); along(s, u - .014f, y - .71f, y + .71f, z0 + .16f, z1 - .10f, true, NAVY); for (int e : {-1, 1}) along(s, u - .011f, y + e * .87f - .085f, y + e * .87f + .085f, z1 - .17f, z1, true, FAIENCE);
        const float yaw = s > 0 ? -PI / 2 : PI / 2; const vec3 c{X(s, u - .016f), y, 0}; k.letters(c + vec3{0, 0, z0 + .475f}, yaw, "COLUMBIA", .19f, WHITE, 0, 1, 0); k.letters(c + vec3{0, 0, z0 + .225f}, yaw, "UNIVERSITY", .19f, WHITE, 0, 1, 0);
    }
    void panels(int s, float u, float y0, float y1, bool old) {      // white wall with its panels; the old part has the cornice and the plaques of 1904, the lengthened one plain frames
        const float z = P, top = old ? z + 3.04f : CE; dado(s, u, y0, y1, z); along(s, u, y0, y1, z + .79f, top, true, TILEW); if (old) { along(s, u - .03f, y0, y1, z + 3.04f, z + 3.25f, true, GREEN); level(s, u - .03f, u, y0, y1, z + 3.04f, false, GREEN); box(s, u - .05f, u, y0, y1, z + 3.25f, z + 3.42f, FAIENCE); box(s, u - .075f, u, y0, y1, z + 3.41f, z + 3.45f, FAIENCE); along(s, u, y0, y1, z + 3.45f, CO + .30f, true, CEIL); }
        const int n = int((y1 - y0) / BAY + .01f); const float lo = z + .93f, hi = old ? z + 2.93f : CE - .13f, g = .30f; for (int i = 0; i < n; i++) { const float a = y1 - (i + 1) * BAY + g, b = y1 - i * BAY - g, st = .13f; if (old) line(s, u, {{a, lo}, {b, lo}, {b, hi - 2 * st}, {b - st, hi - 2 * st}, {b - st, hi - st}, {b - 2 * st, hi - st}, {b - 2 * st, hi}, {a + 2 * st, hi}, {a + 2 * st, hi - st}, {a + st, hi - st}, {a + st, hi - 2 * st}, {a, hi - 2 * st}}, true); else line(s, u, {{a, lo}, {b, lo}, {b, hi}, {a, hi}}, true);
            if (i % 2 == 1) tablet(s, u, (a + b) / 2); if (old && i) line(s, u, {{y1 - i * BAY + .16f, lo}, {y1 - i * BAY + .16f, z + 2.50f}, {y1 - i * BAY - .16f, z + 2.50f}, {y1 - i * BAY - .16f, lo}}, true, .06f); if (old) plaque(s, u, y1 - i * BAY, i % 2 == 0); }
    }
    // ---- a platform
    void platform(int s) {
        level(s, EDGE + .62f, WALL, OLD, N0, P, true, FLOOR); level(s, EDGE + .62f, WALLX, S0, OLD, P, true, FLOOR); level(s, EDGE + .02f, EDGE + .62f, S0, N0, P + .004f, true, YEL); box(s, EDGE, EDGE + .02f, S0, N0, P - .10f, P + .003f, YEL); box(s, EDGE + .02f, EDGE + .40f, S0, N0, P - .16f, P, COVE, 32); along(s, EDGE + .38f, S0, N0, BED, P - .16f, true, DIRT);      // the slab stands out over a wall of concrete
        for (float y : {S0, N0}) { across(s, EDGE, WALL + .2f, y, P, CO + .3f, y < -100, TILEW); dadoAcross(s, EDGE + .7f, WALL, y, P, y < -100); }
        // walls: the old part, its step at the end of 1904, the part of 1948
        if (s < 0) panels(s, WALLX, S0, OLD, false); else { panels(s, WALLX, XY1, OLD, false); panels(s, WALLX, S0, XY0, false); }
        across(s, WALLX, WALL, OLD, P, CO + .3f, true, TILEW); dadoAcross(s, WALLX, WALL, OLD, P, true); for (float z : {.93f, 2.76f}) face({X(s, WALLX), OLD + .004f, P + z - .039f}, {X(s, WALL), OLD + .004f, P + z - .039f}, {X(s, WALL), OLD + .004f, P + z + .039f}, {X(s, WALLX), OLD + .004f, P + z + .039f}, {0, 1, 0}, BLUE);
        panels(s, WALL, OLD, FOOT1, true);
        // beside and beyond the stairs
        const float r = WALL - SW - .12f; along(s, WALL, FOOT1, MN, P, M, true, TILEW); along(s, WALL, FOOT1, FARE, M, CM + .3f, true, TILEW); along(s, WALL, FOOT1, LIFT, CO - .01f, CO + .3f, true, CEIL);
        along(s, r, TOP2 - .3f, -58.4f, P, P + 3.6f, true, TILEW); dado(s, r, TOP2 - .3f, -58.4f, P); box(s, r - .34f, r, TOP2 - .3f, TOP2 + .45f, P, P + 3.0f, TILEW, 48); across(s, r, WALL, -58.4f, P, CO + .3f, true, TILEW); dadoAcross(s, r, WALL, -58.4f, P, true); along(s, WALL, -58.4f, N0, P, CO + .3f, true, TILEW); dado(s, WALL, -58.4f, N0, P);
        for (float y : {-72.6f, -68.8f, -63.0f}) { box(s, r - .05f, r, y - .55f, y + .55f, P, P + 2.18f, STEELG); box(s, r - .06f, r, y - .47f, y + .47f, P + .01f, P + 2.10f, STAINL); }
        // columns with their girder
        for (float y = N0 - 2.0f; y > S0 + 1; y -= BAY) k.put(column, {X(s, COL), y, P}, s > 0 ? 0 : PI);
        const auto girder = [&](float y0, float y1, float z0, float z1) { box(s, COL - .012f, COL + .012f, y0, y1, z0, z1, STEELG); box(s, COL - .17f, COL + .17f, y0, y1, z0, z0 + .03f, STEELG); box(s, COL - .13f, COL + .13f, y0, y1, z1 - .16f, z1 - .13f, STEELG); for (float y = y1 - .4f; y > y0; y -= FT5) box(s, COL - .11f, COL + .11f, y - .02f, y + .02f, z0 + .03f, z1 - .16f, STEELG); };
        girder(OLD, LIFT, P + 2.50f, CO + .06f); girder(MN, N0, P + 2.50f, CO + .06f); girder(S0, OLD, P + 2.50f, CE + .02f);
        // roof of the platform
        const float a = X(s, COL), b = X(s, WALL), c = X(s, WALLX); arches(std::min(a, b), std::max(a, b), OLD, LIFT, CO, .17f, true); arches(std::min(a, b), std::max(a, b), MN, N0, CO, .17f, true); arches(std::min(a, c), std::max(a, c), S0, OLD, CE, .05f, false); along(s, WALLX, S0, OLD, CE - .01f, CE + .1f, true, CEIL); along(s, COL + .012f, S0, OLD, CE, CE + .1f, false, CEIL); for (int e : {0, 1}) { along(s, COL - .012f, e ? MN : S0 - 26, e ? N0 + 26 : LIFT, e ? CO : CE - .04f, CT + .2f, true, STEELD); along(s, COL + .012f, e ? MN : OLD, e ? N0 : LIFT, CO, CO + .2f, false, CEIL); } across(s, COL, WALL, OLD, CE, CO + .3f, true, CEIL); across(s, COL, WALL, LIFT, CO - .03f, CM + .3f, true, CEIL); across(s, COL, WALL, MN, P + 2.3f, CO + .3f, true, CEIL);
        // the two rows of tubes in their troughs, hung from rods
        for (int row : {0, 1}) for (float y0 = N0 - 3; y0 > S0 + 3; y0 -= 2.44f) { const bool ext = y0 - 1.2f < OLD; if (ext && row) continue; if (y0 - 2.44f > MN || y0 < LIFT) lit(lamp, {X(s, row ? 10.6f : COL + .60f), y0 - 1.22f, ext ? CE - .28f : CO - .52f}, 0, 2600); }
        for (float y0 = MN - 1; y0 > LIFT; y0 -= 2.44f) lit(lamp, {X(s, COL + .60f), y0 - 1.22f, M - SLAB - .22f}, 0, 2600);
    }
    // ---- a stair to the mezzanine: open steel at the side of the passage, a tiled wall under it
    void stair(int s, float foot, bool first) {
        const float u0 = WALL - SW, u1 = WALL; for (int i = 0; i < 17; i++) { const float y = foot + i * RUN, z = P + i * RISER; across(s, u0, u1, y, z, z + RISER, false, i == 0 || i == 16 ? YEL : TREAD); if (i < 16) { level(s, u0, u1, y - .02f, y + RUN, z + RISER, true, TREAD); box(s, u0, u1, y - .025f, y + .045f, z + RISER - .02f, z + RISER + .003f, BLK); } }
        const float L = 16 * RUN, H = 17 * RISER, slope = RISER / RUN; const vec3 n{-float(s), 0, 0};      // string, under it the wall
        for (int i = 0; i < 17; i++) { const float y = foot + i * RUN; box(s, u0 - .02f, u0, y - .02f, y + RUN, P + (i + 1) * RISER - .30f, P + (i + 1) * RISER, STEELG); }
        const float b = first ? TOP1 : TOP2; face({X(s, u0 - .012f), foot + .1f, P}, {X(s, u0 - .012f), b + .2f, P}, {X(s, u0 - .012f), b + .2f, P + H - .30f}, {X(s, u0 - .012f), foot + .1f, P + .02f}, n, TILEW);
        const float yd = foot + .79f / slope + .1f; face({X(s, u0 - .024f), foot + .1f, P}, {X(s, u0 - .024f), b + .2f, P}, {X(s, u0 - .024f), b + .2f, P + .79f}, {X(s, u0 - .024f), yd, P + .79f}, n, BUFF); if (first) { across(s, u0 - .024f, u1, b + .2f, P, M - .3f, true, TILEW); dadoAcross(s, u0 - .024f, u1, b + .2f, P, true); along(s, WALL, b + .2f, FOOT2, P, P + .10f, true, COVE); dado(s, WALL, b + .2f, FOOT2, P); }
        // guard with a sheet of steel, handrails
        const float g = u0 + .05f; const vec3 a{X(s, g), foot - .02f, P + .92f}, e{X(s, g), foot + L, M + .92f}; k.rod(a, e, .024f, STAINL); k.rod(a, {a.x, a.y, P}, .024f, STAINL); face({X(s, g), foot, P + .16f}, {X(s, g), foot + L, M + .10f}, {X(s, g), foot + L, M + .86f}, {X(s, g), foot, P + .86f}, n, STAINL); face({X(s, g + .004f), foot, P + .16f}, {X(s, g + .004f), foot + L, M + .10f}, {X(s, g + .004f), foot + L, M + .86f}, {X(s, g + .004f), foot, P + .86f}, -n, STAINL);
        for (float u : {g + .07f, WALL - .07f}) k.bent({{X(s, u), foot - .30f, P + .86f}, {X(s, u), foot, P + .90f}, {X(s, u), foot + L, M + .88f}, {X(s, u), foot + L + .30f, M + .88f}}, .020f, STAINL); k.fence({{X(s, u0), foot, P}, {X(s, u0), foot + L, M}}, 1.f);
        // the wall beside it follows the steps: grey string, blue line
        face({X(s, WALL - .008f), foot - .2f, P}, {X(s, WALL - .008f), foot + L, M - .05f}, {X(s, WALL - .008f), foot + L, M + .22f}, {X(s, WALL - .008f), foot - .2f, P + .22f}, n, COVE); face({X(s, WALL - .01f), foot, P + .93f}, {X(s, WALL - .01f), foot + L, M + .93f}, {X(s, WALL - .01f), foot + L, M + 1.01f}, {X(s, WALL - .01f), foot, P + 1.01f}, n, BLUE);
    }
    // ---- pickets between two points on the level
    void pickets(vec3 a, vec3 b, float h, const Look& l, float gap = .13f) { const vec3 d = b - a; const float len = length(d); const int n = std::max(1, int(len / gap)); const float yaw = std::atan2(d.y, d.x); k.frame(a, yaw); const Mat m = k.use(l); k.box({0, -.02f, .10f}, {len, .02f, .14f}, m); k.box({0, -.022f, h - .045f}, {len, .022f, h}, m); for (int i = 0; i <= n; i++) { const float x = len * i / n; k.box({x - .008f, -.008f, i % 12 ? .14f : 0}, {x + .008f, .008f, h - .045f}, m, 48); } k.frame({0, 0, 0}); k.fence({a, b}, h); }
    // ---- mezzanine: the paid side south of the line of turnstiles, the passage across Broadway north of it
    void mezzanine() {
        const float W = WALL; for (int s : {-1, 1}) { const float w0 = WALL - SW; level(s, 0, w0, TOP1, FARE, M, true, FLOOR); level(s, w0, W, TOP1, WELL, M, true, FLOOR); level(s, w0, W, TOP2, FARE, M, true, FLOOR); level(s, 0, LX(s, 0), FARE, MN, M, true, FLOOR);
            // underside over the platforms and the tracks, with its beams; the black girder at the south edge
            level(s, 0, w0, TOP1, MN, M - SLAB + .22f, false, CEIL); level(s, w0, W, TOP1, WELL, M - SLAB + .22f, false, CEIL); for (float y = TOP1 + FT5; y < MN; y += FT5) box(s, 0, y < WELL ? W : w0, y - .07f, y + .07f, M - SLAB, M - SLAB + .22f, STEELD, 32); box(s, 0, w0, TOP1 - .02f, TOP1 + .16f, M - SLAB, M + .02f, BLK); box(s, 0, W, MN - .16f, MN, M - SLAB, M, BLK); box(s, w0 - .10f, w0, WELL, TOP2, M - SLAB, M, BLK); box(s, w0, W, WELL - .10f, WELL, M - SLAB, M, BLK);
            pickets({X(s, 0), TOP1 + .07f, M}, {X(s, w0 - .02f), TOP1 + .07f, M}, 1.12f, BLK); pickets({X(s, w0 - .05f), WELL - .05f, M}, {X(s, W - .02f), WELL - .05f, M}, 1.07f, STAINL); pickets({X(s, w0 - .05f), WELL - .05f, M}, {X(s, w0 - .05f), TOP2, M}, 1.07f, STAINL);
            // walls of the paid side
            dado(s, W, TOP1, FARE, M); along(s, W - .004f, TOP1, FARE, M + .89f, M + .97f, true, BLUE); along(s, W - .004f, LIFT, FARE, CM - .16f, CM - .08f, true, BLUE);
            // the line of turnstiles from the wall to the booth in the middle
            const float zt = 2.12f; for (float u : {8.7f, COL, COLT}) { k.turned({{.20f, 0}, {.20f, .06f}, {.165f, .10f}, {.15f, .14f}, {.15f, CM - M - .16f}, {.19f, CM - M - .12f}, {.19f, CM - M}}, {X(s, u), FARE, M}, 16, COLG); }
            for (float u : {10.95f, 9.75f}) gate(s, u); for (float u : {7.95f, 7.2f, 6.55f}) k.put(turnstile, {X(s, u), FARE, M}, 0); box(s, EDGE - .55f, EDGE + .30f, FARE - .03f, FARE + .03f, M + .08f, M + zt, BLK); pickets({X(s, COLT + .2f), FARE, M}, {X(s, COL - .2f), FARE, M}, zt, BLK, .11f); box(s, COLT, W, FARE - .06f, FARE + .06f, M + zt, M + zt + .10f, STAINL);
            // passage to the stairs of this side of Broadway: a lobby between their feet
            const float e0 = LX(s, 0), e1 = LX(s, 1); along(s, W, SFOOT, FARE, M, CM, false, TILEW); level(s, e0, e1, SFOOT, NFOOT, M, true, FLOOR); level(s, W, e0, SFOOT, FARE, M, true, FLOOR); along(s, e1, SFOOT, NFOOT, M, CM, true, TILEW); dado(s, e1, SFOOT, NFOOT, M); across(s, W, e0, SFOOT, M, CM, true, TILEW); dadoAcross(s, W, e0, SFOOT, M, true); across(s, e0, e1, SFOOT, M + 2.15f, CM, true, TILEW); across(s, e0, e1, NFOOT, M + 2.15f, CM, false, TILEW); along(s, e0, MN, NFOOT, M, CM, false, TILEW); level(s, W, e1, SFOOT, NFOOT, CM + .02f, false, CEIL); across(s, 0, e0, MN, M, CM, false, TILEW); dadoAcross(s, 0, e0, MN, M, false); face({X(s, 0), MN - .004f, CM - .24f}, {X(s, e0), MN - .004f, CM - .24f}, {X(s, e0), MN - .004f, CM - .16f}, {X(s, 0), MN - .004f, CM - .16f}, {0, -1, 0}, BLUE);
            for (float y = FARE + 1.2f, u = 1.5f; u < W; u += 2.6f) lit(lampShort, {X(s, u), y + .6f, CM - .12f}, PI / 2, 1900); for (float u = 2.2f; u < 10; u += 2.6f) lit(lampShort, {X(s, u), -80.4f, CM - .12f}, PI / 2, 1900); lit(lampShort, {X(s, W + 2.6f), (SFOOT + NFOOT) / 2, CM - .10f}, 0, 1900);
            for (float u : {3.9f, 5.0f}) box(s, u, u + .92f, MN - .55f, MN - .02f, M, M + 1.95f, STAINL);      // where MetroCards were sold, OMNY since
        }
        arches(X(-1, WALL), X(1, WALL), LIFT, MN, CM, .15f, false); for (int s : {-1, 1}) { for (float u : {COLT, COL, 8.7f, WALL - .08f}) box(s, u - .15f, u + .15f, LIFT, MN, CM - .13f, CM + .16f, CEIL, 32); along(s, WALL, FARE, MN, CM, CM + .2f, true, CEIL); }
        // booth
        const float bx = 1.62f, y0 = FARE - 1.9f, y1 = FARE + .25f; k.slab({XC - bx, y0, M}, {XC + bx, y1, M + 1.02f}, {fin(F_PAINT), {214, 218, 220}, 40}, 48); k.slab({XC - bx - .02f, y0 - .02f, M + .82f}, {XC + bx + .02f, y1 + .02f, M + .98f}, {fin(F_PAINT), {44, 84, 150}, 50}); k.slab({XC - bx, y0, M + 2.0f}, {XC + bx, y1, M + 2.2f}, STAINL); for (float x : {-bx, -bx / 3, bx / 3, bx}) for (float y : {y0, y1}) k.slab({XC + x - .03f, y - .03f, M + 1.02f}, {XC + x + .03f, y + .03f, M + 2.0f}, STAINL, 48);
        for (float y : {y0, y1}) face({XC - bx, y, M + 1.02f}, {XC + bx, y, M + 1.02f}, {XC + bx, y, M + 2.0f}, {XC - bx, y, M + 2.0f}, {0, y == y1 ? 1.f : -1.f, 0}, look::PANE); for (float x : {-bx, bx}) face({XC + x, y0, M + 1.02f}, {XC + x, y1, M + 1.02f}, {XC + x, y1, M + 2.0f}, {XC + x, y0, M + 2.0f}, {x > 0 ? 1.f : -1.f, 0, 0}, look::PANE);
    }
    static float LX(int s, int i) { return s > 0 ? (i ? -LX0 - XC : -LX1 - XC) : (i ? 17.28f : 15.52f); }      // near and far side of the stairs from Broadway, from the middle track: the western pair stands nearer
    void gate(int s, float u) { k.put(high, {X(s, u), FARE, M}, 0); }
    // ---- tracks
    void tracks() {
        const float y0 = S0 - 26, y1 = N0 + 26; face({X(-1, EDGE + .4f), y0, BED}, {X(1, EDGE + .4f), y0, BED}, {X(1, EDGE + .4f), y1, BED}, {X(-1, EDGE + .4f), y1, BED}, {0, 0, 1}, DIRT);
        for (int t = -1; t <= 1; t++) { const float x = XC + t * TRK; for (int e : {-1, 1}) { const float r = x + e * .7525f; k.slab({r - .035f, y0, RAIL - .035f}, {r + .035f, y1, RAIL}, RAILS); k.slab({r - .008f, y0, RAIL - .13f}, {r + .008f, y1, RAIL - .035f}, RUSTY, 48); k.slab({r - .07f, y0, RAIL - .145f}, {r + .07f, y1, RAIL - .13f}, RUSTY); }
            for (float y = y0 + .3f; y < y1; y += .61f) k.put(tie, {x, y, RAIL - .145f}, 0); const float r3 = x + (t < 0 ? 1 : t > 0 ? -1 : 1) * 1.42f; k.slab({r3 - .05f, y0, RAIL - .02f}, {r3 + .05f, y1, RAIL + .07f}, RUSTY); k.slab({r3 - .13f, y0, RAIL + .16f}, {r3 + .13f, y1, RAIL + .20f}, TIE); }
        for (int s : {-1, 1}) for (float y = y0 + .5f; y < y1; y += FT5) { const bool under = y > LIFT - .3f && y < MN + .3f; k.put(under ? postLow : post, {X(s, COLT), y, BED}, 0); }
        const float a = X(-1, COL), b = X(1, COL); arches(a, b, y0, LIFT, CT, .15f, false); arches(a, b, MN, y1, CT, .15f, false); for (float y : {LIFT, MN}) face({a, y, CO}, {b, y, CO}, {b, y, CM + .3f}, {a, y, CM + .3f}, {0, y == LIFT ? 1.f : -1.f, 0}, STEELD);
        // the tunnel beyond the platforms, black at its end
        for (int s : {-1, 1}) { along(s, EDGE + .4f, y0, S0, BED, CT + .2f, true, DIRT); along(s, EDGE + .4f, N0, y1, BED, CT + .2f, true, DIRT); } for (float y : {y0, y1}) face({X(-1, EDGE + .5f), y, BED}, {X(1, EDGE + .5f), y, BED}, {X(1, EDGE + .5f), y, CT + .3f}, {X(-1, EDGE + .5f), y, CT + .3f}, {0, y == y0 ? 1.f : -1.f, 0}, SOOT);
        for (int s : {-1, 1}) for (int i = 0; i < 5; i++) { const float u = EDGE + .25f - i * .13f, z = P + 3.45f; k.rod({X(s, u), S0, z}, {X(s, u), LIFT - .3f, z}, .035f, STEELD, 6); }      // conduits over the edge
        k.fence({{X(-1, EDGE), S0, P}, {X(-1, EDGE), N0, P}}, 0);
    }
    // ---- the way out to 115th Street: four steps down through the wall, two tall gates, a long stair up
    void exit115() {
        const float x0 = X(1, WALLX), x1 = -LX1, x2 = -LX0, z = XZ, h = z + 2.20f, xs = x0 + 3.4f, low = -160.35f, F = P + 1.40f /* foot of the open stair */; const int n = 12; const float r = (F - z) / n, run = .285f, y0 = low - (n - 1) * run;
        for (int i = 0; i < 4; i++) { const float x = x0 + .25f + i * .30f, zt = P - i * .17f; face({x, XY0, zt - .17f}, {x, XY1, zt - .17f}, {x, XY1, zt}, {x, XY0, zt}, {1, 0, 0}, COVE); if (i < 3) face({x, XY0, zt - .17f}, {x + .30f, XY0, zt - .17f}, {x + .30f, XY1, zt - .17f}, {x, XY1, zt - .17f}, {0, 0, 1}, FLOOR); } face({x0, XY0, P}, {x0 + .25f, XY0, P}, {x0 + .25f, XY1, P}, {x0, XY1, P}, {0, 0, 1}, FLOOR); const float xf = x0 + .25f + .9f;
        k.floor(rect(xf, XY0, x2, XY1), z, FLOOR); k.floor({{x1, XY1}, {x2, XY1}, {x2, y0}, {x1, y0}}, z, FLOOR);
        const float zc = CE - .10f; for (float y : {XY0, XY1}) { const vec3 nn{0, y == XY0 ? 1.f : -1.f, 0}; const float xe = y == XY0 ? x2 : x1; face({x0, y, z}, {xs, y, z}, {xs, y, h}, {x0, y, zc}, nn, TILEW); face({xs, y, z}, {xe, y, z}, {xe, y, h}, {xs, y, h}, nn, TILEW); face({xf, y + nn.y * .02f, z}, {xe, y + nn.y * .02f, z}, {xe, y + nn.y * .02f, z + .22f}, {xf, y + nn.y * .02f, z + .22f}, nn, COVE); }
        face({x0, XY0, zc}, {x0, XY1, zc}, {xs, XY1, h}, {xs, XY0, h}, {0, 0, -1}, CEIL); k.ceiling(rect(xs, XY0, x2, XY1), h, CEIL); k.slab({xs - .08f, XY0, h - .16f}, {xs + .08f, XY1, h}, STAINL); face({x0, XY0, zc}, {x0, XY1, zc}, {x0, XY1, CE + .1f}, {x0, XY0, CE + .1f}, {-1, 0, 0}, TILEW); face({x2, XY0, z}, {x2, XY1, z}, {x2, XY1, h}, {x2, XY0, h}, {-1, 0, 0}, TILEW);
        // the stair in its shaft
        const float ye = low + .95f; for (int i = 0; i < n; i++) { const float y = y0 + i * run, a = z + i * r; face({x1, y, a}, {x2, y, a}, {x2, y, a + r}, {x1, y, a + r}, {0, -1, 0}, i == 0 || i == n - 1 ? YEL : TREAD); const float yb = i == n - 1 ? ye : y + run; face({x1, y, a + r}, {x2, y, a + r}, {x2, yb, a + r}, {x1, yb, a + r}, {0, 0, 1}, TREAD); }
        for (int e : {0, 1}) { const float x = e ? x2 : x1; const vec3 nn{e ? -1.f : 1.f, 0, 0}; face({x, XY1, z}, {x, y0, z}, {x, y0, h}, {x, XY1, h}, nn, TILEW); face({x, y0, z}, {x, low, F}, {x, low, F + 2.2f}, {x, y0, h}, nn, TILEW); face({x, low, F}, {x, ye, F}, {x, ye, F + 2.2f}, {x, low, F + 2.2f}, nn, TILEW); k.bent({{x + nn.x * .07f, y0 - .3f, z + .9f}, {x + nn.x * .07f, y0, z + .95f}, {x + nn.x * .07f, low, F + .92f}, {x + nn.x * .07f, ye, F + .92f}}, .02f, STAINL); }
        face({x1, XY1, h}, {x2, XY1, h}, {x2, y0, h}, {x1, y0, h}, {0, 0, -1}, CEIL); face({x1, y0, h}, {x2, y0, h}, {x2, low, F + 2.2f}, {x1, low, F + 2.2f}, {0, 0, -1}, CEIL); face({x1, low, F + 2.2f}, {x2, low, F + 2.2f}, {x2, ye, F + 2.2f}, {x1, ye, F + 2.2f}, {0, 0, -1}, CEIL);
        for (float y : {XY0 + 1.05f, XY1 - 1.05f}) k.put(high, {xs + 1.1f, y, z}, PI / 2); k.slab({xs + 1.05f, XY0 + 1.85f, z}, {xs + 1.15f, XY1 - 1.85f, z + 2.1f}, BLK); for (float y : {XY0 + .1f, (XY0 + XY1) / 2, XY1 - .1f}) k.bent({{x0 - .15f, y, P + .92f}, {x0 + .2f, y, P + .92f}, {xf + .1f, y, z + .92f}, {xf + .4f, y, z + .92f}}, .021f, STAINL); k.rod({x0 + .1f, (XY0 + XY1) / 2, P}, {x0 + .1f, (XY0 + XY1) / 2, P + .92f}, .024f, STAINL); k.rod({xf + .2f, (XY0 + XY1) / 2, z}, {xf + .2f, (XY0 + XY1) / 2, z + .92f}, .024f, STAINL);
        lit(lampShort, {xs + 2.6f, (XY0 + XY1) / 2, h - .10f}, 0, 1900); lit(lampShort, {(x1 + x2) / 2, y0 + 1.0f, h + .55f}, 0, 1900);
    }
    void lit(int id, vec3 p, float yaw, float lm) { k.put(id, p, yaw); k.light(p + vec3{0, 0, -.04f}, lm, -1, COOLC, .10f); }
    // ---- things of many copies
    int column = 0, post = 0, postLow = 0, lamp = 0, lampShort = 0, tie = 0, high = 0, turnstile = 0, bench = 0, bin = 0;
    void things() {
        column = k.thing("subway_column", {14, 40}, [&](int l) { const float z1 = 2.50f; k.slab({-HALF - .015f, -HALF - .015f, 0}, {HALF + .015f, HALF + .015f, .18f}, COVE); k.slab({-HALF, -HALF, .18f}, {HALF, HALF, 2.26f}, TILEW, 48); k.slab({-HALF - .001f, -HALF - .001f, 2.26f}, {HALF + .001f, HALF + .001f, 2.345f}, AQUA, 48); k.slab({-HALF, -HALF, 2.345f}, {HALF, HALF, z1}, TILEW, 16); if (l < 2) for (int i = 0; i < 4; i++) { const float a = i * PI / 2; k.letters({HALF * std::sin(a) * 1.006f, -HALF * std::cos(a) * 1.006f, 1.62f}, a, "116", .135f, BLK, 1, 1, 0); } k.block({-HALF, -HALF, 0}, {HALF, HALF, z1}); });
        const auto steel = [&](float h, bool braces, int l) { const Mat m = k.use(STEELD); (void)m; k.slab({-.10f, -.10f, 0}, {-.085f, .10f, h}, STEELD, 48); k.slab({.085f, -.10f, 0}, {.10f, .10f, h}, STEELD, 48); k.slab({-.085f, -.006f, 0}, {.085f, .006f, h}, STEELD, 48); k.slab({-.20f, -.20f, 0}, {.20f, .20f, .30f}, DIRT, 16); if (braces && l < 2) for (int e : {-1, 1}) k.rod({e * .10f, 0, h - .75f}, {e * .75f, 0, h - .02f}, .045f, STEELD, 4); k.block({-.1f, -.1f, 0}, {.1f, .1f, h}); };
        post = k.thing("subway_post", {16, 40}, [&](int l) { steel(CT - BED, true, l); }); postLow = k.thing("subway_postlow", {16, 40}, [&](int l) { steel(M - SLAB - BED, false, l); });
        lamp = k.thing("subway_lamp", {12, 40}, [&](int l) { k.slab({-.055f, -1.22f, .10f}, {.055f, 1.22f, .19f}, STEELD); k.slab({-.115f, -1.17f, .03f}, {.115f, 1.17f, .10f}, STAINL); k.slab({-.10f, -1.15f, 0}, {.10f, 1.15f, .03f}, look::TUBE); if (!l) for (float y : {-1.0f, 1.0f}) k.rod({0, y, .19f}, {0, y, .50f}, .006f, BLK, 4); });
        lampShort = k.thing("subway_lampshort", {12, 40}, [&](int l) { (void)l; k.slab({-.15f, -.61f, .02f}, {.15f, .61f, .12f}, WHITE); k.slab({-.125f, -.59f, 0}, {.125f, .59f, .02f}, look::TUBE); });
        tie = k.thing("subway_tie", {20, 60}, [&](int) { k.slab({-1.22f, -.10f, -.15f}, {1.22f, .10f, 0}, TIE, 16); });
        high = k.thing("subway_high", {8, 25}, [&](int l) {      // tall gate: a drum of bars in a cage
            for (int e : {-1, 1}) k.slab({e * .56f - .03f, -.55f, 0}, {e * .56f + .03f, -.47f, 2.12f}, STAINL); k.slab({-.59f, -.6f, 2.06f}, {.59f, .6f, 2.16f}, STAINL); k.rod({0, 0, 0}, {0, 0, 2.06f}, .045f, STAINL, 10); const int n = l ? 7 : 13; for (int a = 0; a < 3; a++) for (int i = 0; i < n; i++) { const float t = a * 2 * PI / 3 + .5f, z = .16f + i * (1.86f / (n - 1)); k.rod({0, 0, z}, {.50f * std::cos(t), .50f * std::sin(t), z}, .017f, STAINL, l ? 4 : 6); }
            for (int i = 0; i < 8; i++) { const float a0 = PI * .5f + i * PI / 8 * 1.1f, a1 = a0 + PI / 8 * 1.1f; const Mat m = k.use(STAINL); const vec3 a{.55f * std::cos(a0), .55f * std::sin(a0), .1f}, b{.55f * std::cos(a1), .55f * std::sin(a1), .1f}, u{0, 0, 1.0f}; k.quad(a, b, b + u, a + u, m); k.quad(b, a, a + u, b + u, m); } if (!l) for (int i = 0; i < 13; i++) { const float z = .24f + i * .152f; k.rod({.56f, -.5f, z}, {.14f, -.32f, z}, .014f, STAINL, 6); } k.block({-.6f, -.55f, 0}, {.6f, .55f, 2.1f}); });
        turnstile = k.thing("subway_turnstile", {8, 25}, [&](int l) { k.slab({-.15f, -.60f, 0}, {.15f, .60f, .98f}, STAINL); k.slab({-.13f, -.60f, .98f}, {.13f, -.05f, 1.10f}, STAINL); if (!l) for (int a = 0; a < 3; a++) { const float t = a * 2 * PI / 3 - PI / 2; k.rod({.15f, 0, .86f}, {.48f, .22f * std::cos(t), .86f + .25f * std::sin(t)}, .018f, STAINL, 6); } k.block({-.15f, -.6f, 0}, {.5f, .6f, 1.05f}); });
        bench = k.thing("subway_bench", {10, 30}, [&](int) { for (int i = 0; i < 6; i++) { const float y = -.95f + i * .38f; k.slab({y - .03f, -.02f, 0}, {y + .03f, .50f, .40f}, look::OAKDARK); k.slab({y - .03f, .42f, .40f}, {y + .03f, .50f, .84f}, look::OAKDARK); } k.slab({-.99f, -.03f, .40f}, {.98f, .48f, .45f}, look::OAKDARK); k.slab({-.99f, .44f, .52f}, {.98f, .48f, .82f}, look::OAKDARK); k.block({-1, 0, 0}, {1, .5f, .8f}); });
        bin = k.thing("subway_bin", {10, 30}, [&](int) { k.turned({{.30f, 0}, {.31f, .05f}, {.31f, .72f}, {.33f, .74f}, {.33f, .80f}, {.29f, .84f}, {.27f, .98f}, {.24f, 1.02f}, {0, 1.03f}}, {0, 0, 0}, 20, BLK); k.block({-.3f, -.3f, 0}, {.3f, .3f, 1}); });
    }
    void furniture() {
        for (int s : {-1, 1}) { const float yaw = s > 0 ? -PI / 2 : PI / 2; for (float y : {-101.5f, -112.8f, -128.0f, -141.6f}) k.put(bench, {X(s, WALL - .60f), y, P}, yaw); for (float y : {-103.4f, -130.0f, -150.2f, -190.0f}) k.put(bin, {X(s, (y < OLD ? WALLX : WALL) - .45f), y, P}, 0); }
        // the newsstand of the downtown platform before the first stair, shut
        k.slab({X(-1, WALL), FOOT1 - 7.4f, P}, {X(-1, WALL - 2.0f), FOOT1 - 3.9f, P + 2.55f}, COLG); k.slab({X(-1, WALL) - .02f, FOOT1 - 7.5f, P + 2.55f}, {X(-1, WALL - 2.1f), FOOT1 - 3.8f, P + 2.68f}, COLG);
    }
    void signs() {      // black enamel hung across the platform before the stairs
        for (int s : {-1, 1}) { const float a = X(s, WALL - 2.4f), b = X(s, WALL - .25f), y = FOOT1 - .9f; k.slab({std::min(a, b), y - .03f, P + 2.52f}, {std::max(a, b), y + .03f, P + 2.88f}, SIGN); const float x0 = std::min(a, b); k.slab({x0 + .02f, y - .034f, P + 2.54f}, {x0 + .40f, y - .03f, P + 2.86f}, RED); k.letters({x0 + .21f, y - .036f, P + 2.70f}, 0, "Exit", .10f, WHITE, 0, 1, 0); k.letters({x0 + .46f, y - .036f, P + 2.72f}, 0, "116 Street &", .075f, WHITE, 0, 1, -1); k.letters({x0 + .46f, y - .036f, P + 2.60f}, 0, "Broadway", .075f, WHITE, 0, 1, -1); }
    }
    void all() {
        const float top = 39.62f; k.room("station", {Box{{X(-1, WALL + .02f), OLD, BED - .1f}, {X(1, WALL + .02f), LIFT, CO + .32f}}, Box{{X(-1, WALLX + .02f), S0 - 26, BED - .1f}, {X(1, WALLX + .02f), OLD, CT + .2f}}, Box{{X(-1, WALL + .02f), LIFT, BED - .1f}, {X(1, WALL + .02f), MN, top}}, Box{{X(-1, WALL + .02f), MN, BED - .1f}, {X(1, WALL + .02f), N0 + 26, CO + .5f}}, Box{{X(-1, LX(-1, 1)), SFOOT, M - .1f}, {X(-1, WALL), NFOOT, top - .1f}}, Box{{X(1, WALL), SFOOT, M - .1f}, {X(1, LX(1, 1)), NFOOT, top - .1f}}, Box{{X(1, WALLX), XY0, XZ - .1f}, {-LX0, XY1, CE}}, Box{{-LX1, XY1, XZ - .1f}, {-LX0, -159.4f, P + 3.62f}}});
        for (int s : {-1, 1}) { const float x = X(s, (LX(s, 0) + LX(s, 1)) / 2); k.entrance({x, SFOOT - .02f}, 0, 1.76f, M, M + 2.15f, 0, 2.15f, .02f); k.entrance({x, NFOOT + .02f}, PI, 1.76f, M, M + 2.15f, 0, 2.15f, .02f); } k.entrance({-124.35f, -159.38f}, PI, 1.76f, P + 1.40f, P + 3.55f, 0, 2.15f, .02f);
        things(); for (int s : {-1, 1}) { platform(s); stair(s, FOOT1, true); stair(s, FOOT2, false); } mezzanine(); tracks(); exit115(); furniture(); signs();
    }
};
void build(Kit& k) { k.plan.key = 0; k.lampsByDay = 1; Station s(k); s.all(); }
Reg reg("subway", "116th Street-Columbia University station", build);
}
