in vec3 vB; flat in float vKind; uniform vec2 uSpin;      // blades 0 stand .. 1 a disc; the lamps
bool gone(float r) { int k = int(vKind + .5); return k == 1 ? r > .30 * smoothstep(.25, .8, uSpin.x) : k == 2 ? r < smoothstep(.25, .8, uSpin.x) : false; }
#ifdef SHADOW
void main() { if (gone(fract(sin(dot(floor(gl_FragCoord.xy), vec2(12.9898, 78.233))) * 43758.5))) discard; }
#else
layout(location = 0) out vec4 o0; layout(location = 1) out vec4 o1; layout(location = 2) out vec4 o2;
in vec3 vP; in vec3 vN; in vec4 vNow; in vec4 vWas; in vec3 vBN; in vec3 vC; in vec2 vS;
float gh(vec2 p) { return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453); }
float gn(vec2 p) { vec2 i = floor(p), f = p - i; f = f * f * (3. - 2. * f); return mix(mix(gh(i), gh(i + vec2(1., 0.)), f.x), mix(gh(i + vec2(0., 1.)), gh(i + vec2(1.)), f.x), f.y); }
void main() {
    if (gone(ign(gl_FragCoord.xy + FRAME * 5.3))) discard; int k = int(vKind + .5); vec3 N = normalize(vN), c = vC; float rough = vS.x, metal = vS.y; if (!gl_FrontFacing) N = -N; vec3 a = abs(vBN); vec2 q = a.z > a.x && a.z > a.y ? vB.xy : a.x > a.y ? vB.yz : vB.xz; float far = length(uCam.xyz - vP);
    if (k == 3) { vec2 t = q / .0011; float fade = smoothstep(2.2, .5, far), w = step(.5, fract((floor(t.x) + floor(t.y)) * .25)); vec2 f = fract(t) - .5; float th = w > .5 ? f.x : f.y; c *= 1. + fade * (.55 * w - .28 - .5 * th * th); rough = mix(rough, w > .5 ? .30 : .42, fade); }      // twill: over two, under two
    if (k == 4) { float g = gn(q * 1400.) * .6 + gn(q * 3100.) * .4; c *= .65 + .7 * g + step(.86, gn(q * 2300.)) * .9 * smoothstep(2., .4, far); rough = .92; }
    if (k != 3 && k != 4 && k != 1) { float d = gn(q * 240.) * .5 + gn(q * 900.) * .5, u = smoothstep(.62, .80, gn(q * 60. + 7.) * .6 + d * .4); c *= .94 + .12 * d; rough = clamp(rough + .16 * u * (1. - metal * .4), .05, 1.); }      // handled, not new
    if (k == 5) c *= 1. + 4. * uSpin.y; o0 = vec4(sqrt(clamp(c, 0., 1.)), 1.); o1 = vec4(octEnc(N), rough, metal); o2 = moved(vNow, vWas, 1.);
}
#endif
