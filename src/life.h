// Faces that live. The bodies' own heads have neither shapes nor bones for lids and jaw: when they are loaded, lifeOf() works out from the mesh how far each corner goes with them. (Heads of face.cpp and those made from a photograph have shapes; all are told by the same PersonDraw::mien and gaze.)
#pragma once
#include "core.h"
enum { MIEN_SHUT_L = 0, MIEN_SHUT_R = 1, MIEN_JAW = 4 };      // places in PersonDraw::mien, as assets/person/face has them (faceShape)
struct LifePart { std::vector<vec3> p; std::vector<uint32_t> tri; /* three numbers of p each */ std::vector<std::array<uint8_t, 3>> b; };      // b: what person.vert reads. 0: with the lid, 128 stays, 127 steps are .8 radians round the middle of the eye, up is more; 1: with the jaw, 0 to 255; 2: how deep inside the mouth, 255 the edge of the mesh, which goes back when it opens
bool lifeOf(const std::vector<vec3>& eyes /* corners of both balls */, LifePart* head, int heads /* the finest first */, LifePart* lash, int lashes, vec3& eye /* middle of the left ball */);      // false: this mesh has no lids or lips that one could find
