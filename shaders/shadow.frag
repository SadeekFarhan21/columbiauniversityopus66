#if KIND == 2
in vec2 vUV; flat in int vMat; in float vCa; uniform sampler2DArray uLeaf;
// The threshold of twigs: in every block of four by four texels each sixteenth stands once, in an order of its own. As many texels are filled as with ign(), but not in a lattice: a tenth of them
// filled in even rows threw a net of round dots on a wall near the tree (the pedestal of the statue before Journalism).
float strewn(ivec2 p) { ivec2 b = p >> 2, q = p & 3; vec2 h = hash22(vec2(b) + 17.); int a = 2 * int(h.x * 8.) + 1, c = int(h.y * 16.); return (float(((q.x + 4 * q.y) * a + c) & 15) + hash12(vec2(p) + 5.)) / 16.; }
void main() { bool tw = vMat == 8 || vMat == 9; float a = tw ? texture(uLeaf, vec3(vUV, float(vMat)), 2.).a * (vMat == 8 ? .122 : .080) /* twig.glsl */ : texture(uLeaf, vec3(vUV, float(vMat))).a; bool crown = vMat < 3 || vMat == 10 || (vMat > 26 && vMat < 33); if (a * (tw ? vCa : 1.) < (tw ? strewn(ivec2(gl_FragCoord.xy)) : crown ? mix(.42, ign(gl_FragCoord.xy), .6) : .4)) discard; if (crown && vCa < .995 && ign(gl_FragCoord.yx + 9.) > vCa) discard; }
#else
void main() {}
#endif
