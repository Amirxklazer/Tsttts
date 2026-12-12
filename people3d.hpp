// people3d.hpp - characters: one smooth skinned body per person, a sculpted head with
// painted-on face features, and hair grown over the skull. Built from the same Look data as the 2D game.
#pragma once
#include "r3d.hpp"
#include <functional>

namespace r3 {

enum { BN_HIPS, BN_CHEST, BN_HEAD, BN_UAL, BN_UAR, BN_LAL, BN_LAR, BN_THL, BN_THR, BN_SHL, BN_SHR, BN_N };

struct Person {
    std::string key, name;
    Mesh body, head, hair, hairFar, lids, mouthO, smile, chipM;
    float scale = 1, headScale = 1;
    // live state
    float x = 0, y = 0, z = 0, yaw = 0, tx = 0, tz = 0, walk = 0, amp = 0, headYaw = 0, speed = 2.2f;
    bool visible = true, sit = false, chip = false, talking = false, moving = false, cheer = false;
};

static Col shade(Col c, float f) { return C((int)std::min(255.f, c.r * f), (int)std::min(255.f, c.g * f), (int)std::min(255.f, c.b * f)); }
static float clamp01(float v) { return v < 0 ? 0 : (v > 1 ? 1 : v); }
static float ease(float a, float b, float v) { float t = clamp01((v - a) / (b - a)); return t * t * (3 - 2 * t); }

// ---------- smooth grid surfaces ----------
struct GV { V3 p; Col c; int b0, b1; float w; };
// rows x cols grid; wrap joins the last column to the first. Normals are smoothed from neighbours.
static void grid(Tris& out, int rows, int cols, bool wrap, const std::function<GV(int, int)>& f, bool flip = false) {
    std::vector<GV> g(rows * cols);
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) g[r * cols + c] = f(r, c);
    std::vector<V3> n(rows * cols);
    auto at = [&](int r, int c) -> const GV& { r = std::max(0, std::min(rows - 1, r)); c = wrap ? (c + cols) % cols : std::max(0, std::min(cols - 1, c)); return g[r * cols + c]; };
    for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) {
        V3 du = at(r, c + 1).p - at(r, c - 1).p, dv = at(r + 1, c).p - at(r - 1, c).p;
        V3 k = cross(dv, du);
        if (dot(k, k) < 1e-14f) { du = at(r > 0 ? r - 1 : r + 1, c + 1).p - at(r > 0 ? r - 1 : r + 1, c - 1).p; k = cross(dv, du); }
        n[r * cols + c] = norm(k) * (flip ? -1.f : 1.f);
    }
    auto put = [&](int r, int c) {
        const GV& v = g[r * cols + (c % cols)]; V3 nn = n[r * cols + (c % cols)];
        Vtx o = {{v.p.x, v.p.y, v.p.z}, {nn.x, nn.y, nn.z}, {v.c.r, v.c.g, v.c.b, v.c.a}, {(Uint8)v.b0, (Uint8)v.b1, (Uint8)(clamp01(v.w) * 255), 0}};
        out.push_back(o);
    };
    int cn = wrap ? cols : cols - 1;
    for (int r = 0; r + 1 < rows; r++) for (int c = 0; c < cn; c++) {
        if (!flip) { put(r, c); put(r + 1, c); put(r + 1, c + 1); put(r, c); put(r + 1, c + 1); put(r, c + 1); }
        else { put(r, c); put(r + 1, c + 1); put(r + 1, c); put(r, c); put(r, c + 1); put(r + 1, c + 1); }
    }
}

// a tube through a list of rings (bottom to top). col(row, angle) paints it; angle 0 = front (+Z)
struct Ring { float x, y, z, rx, rz; int b0, b1; float w; float sq; };
static void loft(Tris& out, const std::vector<Ring>& R, int seg, const std::function<Col(int, float)>& col, float fold = 0, float f0 = 0, float f1 = 0) {
    const int SUB = 5; int n = (int)R.size();
    auto cr = [&](float a, float b, float c, float d, float t) { return .5f * (2 * b + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t * t + (3 * b - a - 3 * c + d) * t * t * t); };
    grid(out, (n - 1) * SUB + 1, seg, true, [&](int r, int c) {
        int i = std::min(n - 2, r / SUB); float t = (r - i * SUB) / (float)SUB;
        const Ring &p0 = R[std::max(0, i - 1)], &p1 = R[i], &p2 = R[i + 1], &p3 = R[std::min(n - 1, i + 2)];
        float x = cr(p0.x, p1.x, p2.x, p3.x, t), y = cr(p0.y, p1.y, p2.y, p3.y, t), z = cr(p0.z, p1.z, p2.z, p3.z, t);
        float rx = cr(p0.rx, p1.rx, p2.rx, p3.rx, t), rz = cr(p0.rz, p1.rz, p2.rz, p3.rz, t), sq = p1.sq + (p2.sq - p1.sq) * t;
        float a = 6.28318f * c / seg;
        float near_ = fold > 0 ? std::max(expf(-(y - f0) * (y - f0) / .0012f), expf(-(y - f1) * (y - f1) / .0009f)) : 0;
        float k = 1 + fold * near_ * sinf(y * 190 + 2.2f * sinf(a * 2 + y * 23));
        auto pw = [&](float v) { return v < 0 ? -powf(-v, sq) : powf(v, sq); };
        int b0 = t < .5f ? p1.b0 : p2.b0, b1 = t < .5f ? p1.b1 : p2.b1; float w = p1.w + (p2.w - p1.w) * t;
        if (p1.b0 != p2.b0 || p1.b1 != p2.b1) {          // blend weights across a change of bone pair
            auto share = [](const Ring& q, int bone) { return (q.b0 == bone ? 1 - q.w : 0) + (q.b1 == bone ? q.w : 0); };
            b0 = p1.b0; b1 = p1.b1 != p1.b0 ? p1.b1 : p2.b1;
            float s1 = share(p1, b1) * (1 - t) + share(p2, b1) * t; w = b1 == b0 ? 0 : s1;
        }
        return GV{v3(x + pw(sinf(a)) * rx * k, y, z + pw(cosf(a)) * rz * k), col(std::min(n - 1, (r + SUB / 2) / SUB), a), b0, b1, w};
    }, true);
}
// a tapered lock / strap / finger along a curve
static void tube(Tris& out, const std::vector<V3>& path, float r0, float r1, Col c, int bone, int seg = 8, float flat = 1.0f) {
    int n = (int)path.size();
    grid(out, n + 2, seg, true, [&](int r, int s) {
        int i = std::max(0, std::min(n - 1, r - 1));
        V3 d = norm(path[std::min(n - 1, i + 1)] - path[std::max(0, i - 1)]);
        V3 side = norm(cross(d, fabsf(d.y) > .9f ? v3(0, 0, 1) : v3(0, 1, 0))), up = cross(side, d);
        float rad = (r == 0 || r == n + 1) ? 0.0001f : r0 + (r1 - r0) * i / (float)(n - 1);
        float a = 6.28318f * s / seg;
        return GV{path[i] + side * (cosf(a) * rad) + up * (sinf(a) * rad * flat), c, bone, bone, 0};
    });
}
static std::vector<V3> curve(V3 a, V3 b, V3 c, int n = 9) { std::vector<V3> p; for (int i = 0; i < n; i++) { float t = i / (float)(n - 1), u = 1 - t; p.push_back(a * (u * u) + b * (2 * u * t) + c * (t * t)); } return p; }
static void blob(Tris& out, V3 at, float rx, float ry, float rz, Col c, int bone) {
    Tris t; add(t, P_SPH, T(at.x, at.y, at.z) * S(rx * 2, ry * 2, rz * 2), c);
    for (auto& v : t) { v.b[0] = v.b[1] = (Uint8)bone; out.push_back(v); }
}

// ---------- the skull: az 0 = front, el = up ----------
static V3 skull(float az, float el) {
    float dx = sinf(az) * cosf(el), dy = sinf(el), dz = cosf(az) * cosf(el);
    float x = dx * .108f, y = dy * .122f, z = dz * .116f;
    float low = clamp01(-dy);
    x *= 1 - .22f * low * low;                                    // jaw tapers to the chin
    if (dz > 0) { z *= 1 - .07f * dz * (1 - low); z += .014f * ease(.55f, .95f, low) * dz; y *= 1 - .04f * low; }
    else z *= 1 + .06f * (1 - low);                               // fuller back of the head
    auto g = [&](float a0, float e0, float wa, float we) { float u = (az - a0) / wa, v = (el - e0) / we; return expf(-u * u - v * v); };
    z -= .008f * (g(.36f, .02f, .17f, .13f) + g(-.36f, .02f, .17f, .13f));   // eye sockets
    z += .020f * g(0, -.24f, .085f, .11f) + .008f * g(0, -.08f, .06f, .2f);  // nose
    z += .005f * g(0, -.52f, .22f, .08f);                                     // lips
    return v3(x, y, z);
}
static V3 skullAt(float az, float el, float off) { V3 p = skull(az, el); return p + norm(p) * off; }

// a flat feature that hugs the face: inside an ellipse of half-size (hw, hh) radians
static void decal(Tris& out, float az, float el, float hw, float hh, float off, Col c, float tilt = 0, float pinch = 0, float arch = 0, int bone = 0) {
    grid(out, 9, 17, false, [&](int r, int k) {
        float u = k / 16.0f * 2 - 1, v = r / 8.0f * 2 - 1;
        float half = sqrtf(std::max(0.f, 1 - u * u)); if (pinch > 0) half = powf(half, 1 + pinch);
        float x = u * hw, y = v * half * hh + arch * (1 - u * u) + tilt * u * hw;
        return GV{skullAt(az + x, el + y, off), c, bone, bone, 0};
    }, true);
}

#include "hair3d.hpp"

static void buildHead(Tris& h, const Look& l, bool girl) {
    Col sk = l.skin, hr = l.hair;
    grid(h, 61, 64, true, [&](int r, int c) {
        float el = -1.5708f + 3.14159f * r / 60, az = 6.28318f * c / 64; if (az > 3.14159f) az -= 6.28318f;
        float u = (fabsf(az) - .62f) / .2f, v = (el + .27f) / .2f, bl = expf(-u * u - v * v) * .5f;   // soft cheek colour
        Col k = mix(sk, C(std::min(255, sk.r + 14), sk.g * 80 / 100, sk.b * 80 / 100), bl);
        return GV{skull(az, el), k, 0, 0, 0};
    }, true);
    Col lash = shade(hr.r > 150 ? C(70, 45, 30) : hr, .55f), iris = hr.r < 90 ? C(96, 60, 36) : C(80, 105, 120);
    for (int s = -1; s <= 1; s += 2) {
        float az = s * .36f;
        decal(h, az, .015f, .175f, .088f, .0012f, C(246, 244, 240), s * .10f, .35f);
        decal(h, az - s * .012f, .012f, .074f, .080f, .0019f, shade(iris, .75f));
        decal(h, az - s * .012f, .004f, .056f, .058f, .0024f, iris);
        decal(h, az - s * .012f, .010f, .032f, .040f, .0029f, C(20, 14, 12));
        decal(h, az - s * .012f + .024f, .040f, .017f, .018f, .0035f, C(255, 255, 255, 0));
        decal(h, az, .092f, .205f, girl ? .024f : .016f, .0038f, lash, s * .12f, 0, .012f);
        if (girl) for (int i = 0; i < 4; i++) { float a0 = az + s * (.11f + i * .03f); tube(h, curve(skullAt(a0, .09f - i * .012f, .004f), skullAt(a0 + s * .03f, .12f - i * .012f, .010f), skullAt(a0 + s * .055f, .15f - i * .016f, .011f), 5), .0014f, .0002f, lash, 0, 5); }
        decal(h, az - s * .012f - .022f, -.030f, .008f, .009f, .0035f, C(255, 255, 255, 0));          // upper lash line
        decal(h, az, -.078f, .140f, .006f, .0022f, shade(sk, .72f), s * .10f, 0, -.012f);
        decal(h, az, .150f, .170f, .007f, .0016f, shade(sk, .84f), s * .10f, 0, .02f); // lid crease
        decal(h, az + s * .012f, .232f, .215f, .030f, .0035f, shade(hr, .8f), s * .08f, .2f, .028f);   // brow
        // ear
        V3 e = skull(s * 1.62f, -.04f);
        blob(h, e + v3(s * .004f, 0, 0), .013f, .030f, .021f, sk, 0);
        blob(h, e + v3(s * .013f, -.002f, .004f), .006f, .017f, .010f, shade(sk, .80f), 0);
        decal(h, s * .055f, -.300f, .022f, .014f, .0016f, shade(sk, .68f));           // nostril
    }
    // ---- accessories ----
    Col frame = C(34, 32, 40);
    auto shell = [&](float fromEl, float off, Col c) { grid(h, 14, 49, false, [&](int r, int k) { float az = -3.14159f + 6.28318f * k / 48; float e0 = fromEl - .28f * ease(.6f, 2.6f, fabsf(az)); return GV{skullAt(az, e0 + (1.5708f - e0) * r / 13, off * (r == 0 ? .75f : 1)), c, 0, 0, 0}; }, true); };
    auto band = [&](float el, float off, float w, Col c) { std::vector<V3> p; for (int i = 0; i <= 40; i++) { float az = 6.28318f * i / 40; p.push_back(skullAt(remainderf(az, 6.28318f), el - .22f * ease(.8f, 2.8f, fabsf(remainderf(az, 6.28318f))), off)); } tube(h, p, w, w, c, 0, 8, 1.6f); };
    switch (l.acc) {
        case 1: case 19:
            for (int s = -1; s <= 1; s += 2) {
                std::vector<V3> p; for (int i = 0; i <= 24; i++) { float a = 6.28318f * i / 24; p.push_back(skullAt(s * .36f + cosf(a) * .23f, .01f + sinf(a) * .165f, .017f)); }
                tube(h, p, .0034f, .0034f, frame, 0, 6);
                if (l.acc == 19) decal(h, s * .36f, .01f, .23f, .165f, .015f, C(28, 28, 40));
                tube(h, curve(skullAt(s * .58f, .05f, .017f), skullAt(s * 1.1f, .08f, .032f), skullAt(s * 1.6f, .02f, .014f)), .003f, .003f, frame, 0, 6);
            }
            tube(h, curve(skullAt(-.13f, .04f, .018f), skullAt(0, .09f, .020f), skullAt(.13f, .04f, .018f), 6), .003f, .003f, frame, 0, 6); break;
        case 2: shell(.58f, .030f, ORANGE); decal(h, 0, .60f, .55f, .02f, .034f, shade(ORANGE, .7f)); tube(h, curve(skullAt(-.55f, .60f, .034f), v3(0, .082f, .205f), skullAt(.55f, .60f, .034f), 14), .012f, .012f, ORANGE, 0, 8, .4f); break;
        case 3: tube(h, curve(v3(-.128f, 0, -.01f), v3(0, .30f, -.01f), v3(.128f, 0, -.01f), 20), .010f, .010f, frame, 0, 8); for (int s = -1; s <= 1; s += 2) { blob(h, v3(s * .128f, -.012f, -.006f), .022f, .040f, .034f, frame, 0); blob(h, v3(s * .146f, -.012f, -.006f), .008f, .024f, .020f, ORANGE, 0); } break;
        case 5: shell(.50f, .036f, l.trim); band(.52f, .036f, .010f, shade(l.trim, .8f)); blob(h, v3(0, .185f, -.02f), .030f, .030f, .030f, WHITE, 0); break;
        case 6: band(.55f, .024f, .009f, l.trim); break;
        case 8: decal(h, -.36f, .01f, .21f, .14f, .006f, C(16, 16, 16)); band(.30f, .019f, .003f, C(16, 16, 16)); break;
        case 10: shell(.55f, .027f, C(200, 50, 60)); band(.57f, .028f, .007f, C(165, 35, 45)); break;
        case 11: for (int s = -1; s <= 1; s += 2) { std::vector<V3> p; for (int i = 0; i <= 18; i++) { float a = 6.28318f * i / 18; p.push_back(skullAt(s * .32f + cosf(a) * .2f, .78f + sinf(a) * .13f, .034f)); } tube(h, p, .007f, .007f, C(70, 180, 200), 0, 6); } break;
        default: break;
    }
}

// ---------- body (bind pose, metres, feet at 0, about 1.45 tall) ----------
static const float J_SH_X = .140f, J_SH_Y = 1.075f, J_EL_Y = .865f, J_HIP_X = .068f, J_HIP_Y = .715f, J_KNEE_Y = .395f, J_WAIST = .84f, J_NECK = 1.16f;

static void buildBody(Tris& o, const Look& l, bool girlCut) {
    Col top = l.shirt, dk = shade(top, .74f), pant = l.pants, sk = l.skin;
    int ts = l.topStyle;
    // torso: hips -> neck
    std::vector<Ring> R = {
        {0, .655f, 0, .050f, .045f, BN_HIPS, BN_HIPS, 0, 1}, {0, .690f, 0, .108f, .075f, BN_HIPS, BN_HIPS, 0, .9f},
        {0, .735f, -.004f, .122f, .084f, BN_HIPS, BN_HIPS, 0, .85f}, {0, .775f, 0, .110f, .077f, BN_HIPS, BN_HIPS, 0, .85f},
        {0, .780f, 0, .116f, .083f, BN_HIPS, BN_CHEST, .15f, .85f}, {0, .835f, 0, .106f, .074f, BN_HIPS, BN_CHEST, .5f, .85f},
        {0, .900f, .002f, .112f, .078f, BN_HIPS, BN_CHEST, .85f, .85f}, {0, .965f, .006f, .125f, .086f, BN_CHEST, BN_CHEST, 0, .85f},
        {0, 1.030f, .004f, .138f, .084f, BN_CHEST, BN_CHEST, 0, .8f}, {0, 1.075f, 0, .142f, .075f, BN_CHEST, BN_CHEST, 0, .9f},
        {0, 1.110f, -.004f, .118f, .064f, BN_CHEST, BN_CHEST, 0, 1}, {0, 1.138f, -.006f, .078f, .052f, BN_CHEST, BN_CHEST, 0, 1},
        {0, 1.155f, -.006f, .050f, .046f, BN_CHEST, BN_CHEST, 0, 1}};
    if (ts == 6) { R[1].rx = .140f; R[1].rz = .100f; R[1].y = .62f; R[2].rx = .138f; R[2].rz = .098f; }
    loft(o, R, 64, [&](int r, float a) {
        float fr = fabsf(remainderf(a, 6.28318f));
        if (r <= 3 && ts != 6) return pant;
        if (r == 4 && ts != 6) return shade(top, .86f);
        Col c = top;
        if (ts == 2 && fr < .34f) c = l.trim.r > 240 && l.trim.g > 240 && top.r > 200 ? C(70, 70, 80) : l.trim;
        if (ts == 3 && r % 2 == 1) c = l.trim;
        if (ts == 4 && fr < .42f && r > 6) c = l.trim;
        if (ts == 7 && fabsf(fr - 1.5708f) < .14f) c = WHITE;
        if (ts == 5 && (r <= 6 || (fr < .55f && r <= 8))) c = pant;
        return c;
    }, .035f, .80f, .85f);
    auto ringTube = [&](float y, float rx, float rz, float z, float w, Col c, int bone, float from = 0, float to = 6.28318f) {
        std::vector<V3> p; for (int i = 0; i <= 28; i++) { float a = from + (to - from) * i / 28; p.push_back(v3(sinf(a) * rx, y - cosf(a) * .008f, z + cosf(a) * rz)); }
        tube(o, p, w, w, c, bone, 8);
    };
    ringTube(1.152f, .050f, .048f, -.004f, .009f, ts == 2 ? shade(top, .9f) : dk, BN_CHEST);      // collar
    auto strip = [&](float x, float y0, float y1, float w, float z, Col c, int bone = BN_CHEST) { tube(o, curve(v3(x, y0, z), v3(x, (y0 + y1) / 2, z + .006f), v3(x, y1, z - .008f), 8), w, w, c, bone, 6, .35f); };
    if (ts == 1) {   // hoodie: hood, strings, pocket
        tube(o, curve(v3(-.050f, 1.150f, -.012f), v3(0, 1.04f, -.165f), v3(.050f, 1.150f, -.012f), 18), .022f, .022f, dk, BN_CHEST, 10, .8f);
        for (int s = -1; s <= 1; s += 2) { strip(s * .022f, 1.04f, 1.125f, .0035f, .082f, WHITE); }
        tube(o, curve(v3(-.075f, .87f, .066f), v3(0, .895f, .092f), v3(.075f, .87f, .066f)), .006f, .006f, dk, BN_CHEST);
    }
    if (ts == 2) { strip(.042f, .80f, 1.11f, .006f, .082f, dk); strip(-.042f, .80f, 1.11f, .006f, .082f, dk); for (int i = 0; i < 4; i++) blob(o, v3(0, .88f + i * .06f, .088f), .006f, .006f, .004f, C(235, 235, 235), BN_CHEST); }
    if (ts == 2 && l.trim.r > 150 && l.trim.g < 90) strip(0, .93f, 1.13f, .013f, .091f, l.trim);   // tie
    if (ts == 5) for (int s = -1; s <= 1; s += 2) { tube(o, curve(v3(s * .060f, .96f, .082f), v3(s * .085f, 1.10f, .080f), v3(s * .080f, 1.13f, -.02f)), .012f, .012f, pant, BN_CHEST, 6, .4f); blob(o, v3(s * .062f, .965f, .088f), .010f, .010f, .005f, C(250, 210, 90), BN_CHEST); }
    if (ts == 4) for (int i = 0; i < 4; i++) blob(o, v3(0, .87f + i * .065f, .087f), .006f, .006f, .004f, C(40, 40, 46), BN_CHEST);
    if (ts != 6 && ts != 1 && ts != 5) { ringTube(.778f, .112f, .080f, 0, .008f, shade(pant, .6f), BN_HIPS); blob(o, v3(0, .776f, .085f), .014f, .010f, .006f, C(215, 185, 110), BN_HIPS); }
    if (l.tag14 || ts == 8) { V3 c = v3(.062f, 1.01f, .0875f); blob(o, c, .030f, .024f, .004f, ORANGE, BN_CHEST); strip(.052f, .997f, 1.024f, .004f, .092f, WHITE); strip(.072f, .997f, 1.024f, .004f, .092f, WHITE); tube(o, curve(v3(.072f, 1.022f, .093f), v3(.064f, 1.012f, .094f), v3(.058f, 1.005f, .093f), 4), .0035f, .0035f, WHITE, BN_CHEST, 6); }
    if (l.acc == 4) { ringTube(1.150f, .062f, .060f, -.002f, .026f, C(205, 55, 60), BN_CHEST); tube(o, curve(v3(.035f, 1.14f, .065f), v3(.055f, 1.05f, .105f), v3(.048f, .96f, .098f)), .024f, .022f, C(190, 45, 55), BN_CHEST, 8, .35f); }
    if (l.acc == 7) for (int s = -1; s <= 1; s += 2) tube(o, curve(v3(0, 1.128f, .068f), v3(s * .022f, 1.132f, .072f), v3(s * .040f, 1.130f, .062f), 6), .004f, .018f, C(30, 30, 34), BN_CHEST, 6, .5f);
    // neck
    loft(o, {{0, 1.13f, -.006f, .040f, .040f, BN_CHEST, BN_CHEST, 0, 1}, {0, 1.17f, -.004f, .036f, .036f, BN_CHEST, BN_HEAD, .3f, 1}, {0, 1.215f, 0, .037f, .037f, BN_CHEST, BN_HEAD, .9f, 1}, {0, 1.25f, 0, .030f, .030f, BN_HEAD, BN_HEAD, 0, 1}}, 20, [&](int r, float) { return r < 2 ? shade(sk, .9f) : sk; });

    bool longSl = ts == 1 || ts == 2 || ts == 6 || ts == 7;
    for (int s = -1; s <= 1; s += 2) {
        int ua = s < 0 ? BN_UAL : BN_UAR, la = s < 0 ? BN_LAL : BN_LAR, th = s < 0 ? BN_THL : BN_THR, sh = s < 0 ? BN_SHL : BN_SHR;
        // arm: one surface from shoulder to wrist, blended at the elbow
        float x = s * J_SH_X;
        std::vector<Ring> A = {
            {x - s * .030f, 1.108f, 0, .012f, .014f, BN_CHEST, ua, .2f, 1}, {x - s * .004f, 1.092f, 0, .036f, .040f, BN_CHEST, ua, .5f, 1},
            {x + s * .012f, 1.058f, 0, .042f, .045f, ua, ua, 0, 1}, {x + s * .022f, 1.000f, 0, .039f, .040f, ua, ua, 0, 1},
            {x + s * .030f, .925f, 0, .033f, .034f, ua, ua, 0, 1}, {x + s * .034f, .893f, 0, .031f, .031f, ua, la, .2f, 1},
            {x + s * .036f, .865f, 0, .030f, .030f, ua, la, .5f, 1}, {x + s * .038f, .838f, .001f, .031f, .031f, ua, la, .8f, 1},
            {x + s * .041f, .790f, .002f, .030f, .030f, la, la, 0, 1}, {x + s * .046f, .710f, .003f, .024f, .023f, la, la, 0, 1},
            {x + s * .048f, .662f, .004f, .020f, .018f, la, la, 0, 1}};
        for (auto& q : A) { q.rx *= 1.13f; q.rz *= 1.13f; }
        std::reverse(A.begin(), A.end());
        loft(o, A, 18, [&](int r, float) { int i = 10 - r; if (longSl) return i >= 10 ? dk : top; return i <= 4 ? top : sk; }, longSl ? .09f : 0.f, .865f, .675f);
        if (!longSl) { std::vector<V3> p; for (int i = 0; i <= 18; i++) { float a = 6.28318f * i / 18; p.push_back(v3(x + s * .030f + sinf(a) * .034f, .928f, cosf(a) * .035f)); } tube(o, p, .0045f, .0045f, dk, ua, 6); }
        // hand: palm, four fingers, thumb
        float hx = x + s * .050f;
        loft(o, {{hx, .575f, .006f, .008f, .014f, la, la, 0, 1}, {hx, .592f, .006f, .013f, .028f, la, la, 0, .8f}, {hx, .625f, .006f, .016f, .029f, la, la, 0, .8f}, {hx, .665f, .004f, .017f, .019f, la, la, 0, 1}}, 14, [&](int, float) { return sk; });
        for (int i = 0; i < 4; i++) { float fz = -.016f + i * .0145f, len = i == 0 ? .026f : (i == 3 ? .033f : .037f); tube(o, curve(v3(hx, .592f, fz), v3(hx - s * .001f, .575f - len * .4f, fz), v3(hx - s * .010f, .590f - len, fz), 6), .0078f, .0062f, sk, la, 7); }
        tube(o, curve(v3(hx - s * .006f, .642f, .022f), v3(hx - s * .012f, .615f, .044f), v3(hx - s * .014f, .592f, .043f), 6), .011f, .0075f, sk, la, 8);
        // leg: one surface from hip to ankle, blended at the knee
        float lx = s * J_HIP_X;
        std::vector<Ring> L = {
            {lx * .9f, .745f, 0, .052f, .065f, BN_HIPS, th, .3f, 1}, {lx, .690f, 0, .062f, .068f, BN_HIPS, th, .75f, 1},
            {lx, .620f, .002f, .059f, .062f, th, th, 0, 1}, {lx, .520f, .002f, .048f, .050f, th, th, 0, 1},
            {lx, .450f, .002f, .041f, .043f, th, sh, .15f, 1}, {lx, .395f, .003f, .040f, .042f, th, sh, .5f, 1},
            {lx, .345f, 0, .039f, .041f, th, sh, .85f, 1}, {lx, .270f, -.004f, .041f, .044f, sh, sh, 0, 1},
            {lx, .180f, -.002f, .035f, .036f, sh, sh, 0, 1}, {lx, .100f, 0, .031f, .032f, sh, sh, 0, 1}, {lx, .065f, 0, .034f, .035f, sh, sh, 0, 1}};
        for (auto& q : L) { float k = girlCut ? 1.10f : 1.18f; q.rx *= k; q.rz *= k; }
        std::reverse(L.begin(), L.end());
        loft(o, L, 20, [&](int r, float a) { if (r == 0) return shade(pant, .7f); if (ts == 7 && fabsf(remainderf(a - s * 1.5708f, 6.28318f)) < .2f) return WHITE; return pant; }, .085f, .395f, .11f);
        // shoe: sole, upper, laces
        Col shoe = l.shoes, sole = C(232, 230, 224);
        auto shoeLayer = [&](float y0, float y1, float w, float len, float z, Col c, float round) {
            grid(o, 7, 24, true, [&](int r, int k) {
                float t = r / 6.0f, a = 6.28318f * k / 24;
                float shrink = 1 - round * t * t;
                float zz = cosf(a) * len * shrink, xx = sinf(a) * w * (1 - round * .5f * t * t) * (zz > 0 ? 1 : .88f);
                float toeDrop = round > 0 && zz > 0 ? (zz / len) * .022f * t : 0;
                return GV{v3(lx + xx, y0 + (y1 - y0) * t - toeDrop, z + zz - round * .02f * t), c, sh, sh, 0};
            }, true);
        };
        shoeLayer(.000f, .024f, .050f, .100f, .028f, sole, 0);
        shoeLayer(.022f, .092f, .048f, .096f, .028f, shoe, .62f);
        for (int i = 0; i < 3; i++) tube(o, curve(v3(lx - .020f, .075f - i * .008f, .046f + i * .022f), v3(lx, .086f - i * .008f, .048f + i * .022f), v3(lx + .020f, .075f - i * .008f, .046f + i * .022f), 5), .0035f, .0035f, shoe.r > 200 && shoe.g > 200 ? C(120, 120, 130) : WHITE, sh, 6);
    }
}

static void buildPerson(Person& p, const std::string& key, const std::string& name, const Look& look, float scale) {
    Look l = look;
    int hs = HS_FADE;
    if (key == "dalia") hs = HS_BUN; else if (key == "alicia") hs = HS_CURLS; else if (key == "adam_t") hs = HS_CURLYFADE; else if (key == "jilali") hs = HS_BUZZ;
    if (l.acc == 2 || l.acc == 5 || l.acc == 6 || l.acc == 10) l.acc = 0;   // no hats or bands hiding the hair
    p.key = key; p.name = name; p.scale = scale;
    p.headScale = scale < .82f ? 1.30f : (scale < .95f ? 1.19f : (scale > 1.15f ? 1.02f : 1.12f));   // younger = bigger head
    bool girl = key == "dalia" || key == "alicia" || key == "amira" || key == "maysanne" || key == "anais";
    Tris b; buildBody(b, l, girl); p.body = upload(b);
    Tris h; buildHead(h, l, girl); p.head = upload(h);
    Col hc = l.hair; if (hc.r + hc.g + hc.b < 90) hc = C(40, 28, 22);   // near-black hair still needs visible strands
    Tris hh; buildHair(hh, hs, hc, l.skin, (unsigned)(key.size() * 131 + key[0] * 7 + key.back())); p.hair = upload(hh);
    Tris hf; HAIR_SKIP = 3; buildHair(hf, hs, hc, l.skin, (unsigned)(key.size() * 131 + key[0] * 7 + key.back())); HAIR_SKIP = 1; p.hairFar = upload(hf);
    Tris lid; for (int s = -1; s <= 1; s += 2) { decal(lid, s * .36f, .018f, .190f, .100f, .0046f, l.skin, s * .10f, .1f); decal(lid, s * .36f, -.012f, .185f, .014f, .0052f, shade(l.hair, .5f), s * .10f, 0, -.02f); } p.lids = upload(lid);
    Col lip = C(std::min(255, l.skin.r * 92 / 100), l.skin.g * 62 / 100, l.skin.b * 62 / 100);
    Tris mo; decal(mo, 0, -.515f, .155f, .082f, .0030f, C(95, 32, 38)); decal(mo, 0, -.475f, .115f, .018f, .0036f, C(240, 236, 228)); decal(mo, 0, -.562f, .085f, .022f, .0037f, C(215, 105, 108)); decal(mo, 0, -.425f, .160f, .014f, .0042f, lip, 0, 0, .012f); decal(mo, 0, -.600f, .125f, .017f, .0042f, lip, 0, 0, -.012f); p.mouthO = upload(mo);
    Tris sm; decal(sm, 0, -.505f, .170f, .009f, .0030f, shade(lip, .62f), 0, 0, -.035f); decal(sm, 0, -.480f, .120f, .014f, .0026f, lip, 0, .5f, -.022f); decal(sm, 0, -.553f, .100f, .019f, .0024f, mix(lip, l.skin, .25f), 0, .3f, -.015f); p.smile = upload(sm);
    Tris ch; blob(ch, skull(1.95f, .02f) + v3(.006f, 0, -.004f), .006f, .016f, .016f, C(90, 230, 255, 0), 0); p.chipM = upload(ch);
}
static void freePerson(Person& p) { Mesh* m[] = {&p.body, &p.head, &p.hair, &p.hairFar, &p.lids, &p.mouthO, &p.smile, &p.chipM}; for (auto x : m) freeMesh(*x); }

// base = world placement of the feet (already includes yaw)
static void drawPersonAt(const Person& p, const M4& base, float t, bool carried = false) {
    float ph = p.walk, amp = p.amp, breathe = sinf(t * 2.0f + p.x * 3);
    float bob = fabsf(cosf(ph)) * .030f * amp;
    float shift = sinf(t * .7f + p.z * 2) * (1 - amp);                  // idle weight shift
    bool sit = p.sit || carried;
    M4 root = base * S(p.scale, p.scale, p.scale);
    if (p.sit) root = root * T(0, -.24f, 0);
    auto about = [](const M4& parent, float x, float y, float z, const M4& rot) { return parent * T(x, y, z) * rot * T(-x, -y, -z); };
    M4 B[BN_N];
    B[BN_HIPS] = root * T(shift * .006f, bob, 0) * about(ident(), 0, J_HIP_Y, 0, RY(sinf(ph) * .10f * amp) * RZ(shift * .020f));
    B[BN_CHEST] = about(B[BN_HIPS], 0, J_WAIST, 0, RY(-sinf(ph) * .20f * amp) * RX(amp * .10f + breathe * .006f) * RZ(-shift * .022f));
    float nod = p.talking ? sinf(t * 8) * .045f : 0;
    B[BN_HEAD] = about(B[BN_CHEST], 0, J_NECK + .03f, 0, RY(p.headYaw) * RX(nod) * RZ(sinf(t * 1.1f + p.z) * .025f));
    for (int k = 0; k < 2; k++) {
        float s = k ? 1.f : -1.f;
        float sw = sinf(ph + (k ? 3.14159f : 0));
        float ax = sw * .62f * amp + breathe * .012f, az = s * (.015f + breathe * .006f), bend = -.14f - std::max(0.f, -sw) * .65f * amp - amp * .1f;
        if (p.cheer) { ax = -.2f; az = s * (2.55f + sinf(t * 8) * .2f); bend = -.35f; }
        else if (p.talking && k == 1 && amp < .1f) { ax = -.32f + sinf(t * 2.7f) * .14f; az = s * .12f; bend = -1.0f - sinf(t * 3.9f) * .25f; }
        if (p.sit && !carried) { ax = -.35f; bend = -.75f; }
        if (carried) { ax = -1.05f; az = -s * .1f; bend = -.55f; }
        B[BN_UAL + k] = about(B[BN_CHEST], s * J_SH_X, J_SH_Y - .02f, 0, RZ(az) * RX(ax));
        B[BN_LAL + k] = about(B[BN_UAL + k], s * (J_SH_X + .036f), J_EL_Y, 0, RX(bend));
        float lx = -sw * .55f * amp, knee = std::max(0.f, -cosf(ph + (k ? 3.14159f : 0))) * 1.0f * amp + .02f;
        lx += (k ? 1 : -1) * shift * .012f;
        if (sit) { lx = -1.50f; knee = 1.45f; }
        B[BN_THL + k] = about(B[BN_HIPS], s * J_HIP_X, J_HIP_Y, 0, RX(lx) * RZ(s * (sit ? .06f : .012f)));
        B[BN_SHL + k] = about(B[BN_THL + k], s * J_HIP_X, J_KNEE_Y, 0, RX(knee));
    }
    drawSkin(p.body, B, BN_N, true);
    float hs = p.headScale;
    M4 head = B[BN_HEAD] * T(0, 1.305f + (hs - 1) * .1f, .004f) * S(hs, hs, hs);
    draw(p.head, head, true);
    float ddx = head.m[12] - EYE.x, ddy = head.m[13] - EYE.y, ddz = head.m[14] - EYE.z;
    draw(ddx * ddx + ddy * ddy + ddz * ddz > 9.0f ? p.hairFar : p.hair, head);
    if (fmodf(t + p.x * 1.7f + p.z, 3.7f) < .13f) draw(p.lids, head);
    if (p.talking && sinf(t * 16) > -.25f) draw(p.mouthO, head); else draw(p.smile, head);
    if (p.chip) draw(p.chipM, head);
}
static void drawPersonW(const Person& p, float t) { if (p.visible) drawPersonAt(p, T(p.x, p.y, p.z) * RY(p.yaw), t); }

}  // namespace r3
