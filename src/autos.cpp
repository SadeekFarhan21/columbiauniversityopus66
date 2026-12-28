// Cars modelled through and through: their maps, and the pass that draws their glass over the lit picture. Made by tools/blender/car_export.py, shaded by shaders/auto.glsl and carglass.frag.
#include "render.h"
bool packRead(const std::string& path, std::vector<uint8_t>& raw);
void Renderer::loadAutos() {
    int N = 1024; std::vector<uint8_t> r; size_t a = size_t(N) * N * 4, b = a * 2; bool ok = packRead(assetPath("assets/models/car_sedan.tex"), r); const int less = ok && r.size() == (a + b) / 4; /* telephones: half as fine (tools/web_bundle.py) */ if (less) N /= 2, a /= 4, b /= 4; ok = ok && r.size() >= a + b; if (!ok) { fprintf(stderr, "assets/models/car_sedan.tex missing: cars without their maps\n"); r.assign(a + b, 0); }
    glActiveTexture(GL_TEXTURE0); auto mk = [&](GLuint& t, GLenum in, int w, int h, GLenum f, GLenum ty, const void* d, GLenum wrap, int most) { glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t); glTexImage2D(GL_TEXTURE_2D, 0, GLint(in), w, h, 0, f, ty, d); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, most); glGenerateMipmap(GL_TEXTURE_2D); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GLint(wrap)); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); };
    mk(texCarN, GL_RG16F, N, N, GL_RG, GL_HALF_FLOAT, r.data(), GL_CLAMP_TO_EDGE, 3 - less); mk(texCarT, GL_RGBA8, N * 2, N, GL_RGBA, GL_UNSIGNED_BYTE, r.data() + a, GL_REPEAT, 5 - less);      // the panels lie 12 dots apart: coarser pictures would mix them
    pCarGlass[3] = build("gbuffer.vert", "carglass.frag", "#define INST\n#define CARPANE\n#define KIND 3\n");
}
// Units 13 and 14 belong to the borders of the still world, which no placed thing has. (With those of the leaves and the rooms, 2 and 10, browsers drew no car at all at High: the program for vehicles knows rooms too, and two kinds of texture may not share a unit)
void Renderer::autoMaps(Prog& p) { bind(13, GL_TEXTURE_2D, texCarN, p, "uCarN"); bind(14, GL_TEXTURE_2D, texCarT, p, "uCarT"); }
void Renderer::carGlass() {
    static const bool off = getenv("NOCARGLASS"); if (off || !pCarGlass[3].id) return; panes.draws.clear(); for (auto& d : seenList.draws) if (world->protos[size_t(d.proto)].clear && d.lod < 2) panes.draws.push_back(d); if (panes.draws.empty()) return; panes.buf = seenList.buf;
    glBindFramebuffer(GL_FRAMEBUFFER, fGlass); glViewport(0, 0, rw, rh); glEnable(GL_DEPTH_TEST); glDepthMask(GL_FALSE); glEnable(GL_BLEND);
    for (int k = 0; k < 2; k++) { k ? glBlendFunc(GL_ONE, GL_ONE) : glBlendFunc(GL_ZERO, GL_SRC_COLOR); drawInst(panes, pCarGlass, [&](Prog& p) { const char* vn[6] = {"uS0", "uB0", "uD0", "uS1", "uB1", "uD1"}; for (int j = 0; j < 6; j++) bind(j, GL_TEXTURE_3D, vol[j], p, vn[j]); mirrorMaps(p, 6); /* 6 to 10. Unit 11 has the copies, where they are read from a picture (lists.cpp: drawInst): the last of the mirror's lay there too, and a browser drew no pane of a car at High */ bind(12, GL_TEXTURE_2D, day.on ? day.tex() : texSky, p, "uSky"); bind(13, GL_TEXTURE_2D, texCarN, p, "uCarN"); glUniform1i(p.u("uPass"), k); }); }
    glDisable(GL_BLEND); glDepthMask(GL_TRUE); glDisable(GL_DEPTH_TEST);
}
