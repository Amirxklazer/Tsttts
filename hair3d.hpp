// hair3d.hpp - hair made of thousands of individual strands. Included by people3d.hpp after skull().
// Styles come from Amir's reference photos: long ringlet curls, messy half-up bun, mid fade with swept top.
#pragma once

enum { HS_CURLS, HS_BUN, HS_FADE, HS_CURLYFADE, HS_BUZZ };

struct Rnd { unsigned s; float f() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return (s & 0xFFFFFF) / 16777216.f; } float r(float a, float b) { return a + (b - a) * f(); } };

static void hairVtx(Tris& o, V3 p, V3 n, Col c) { Vtx v = {{p.x, p.y, p.z}, {n.x, n.y, n.z}, {c.r, c.g, c.b, 255}, {0, 0, 0, 255}}; o.push_back(v); }   // b[3] = shiny hair

static int HAIR_SKIP = 1, HAIR_N_ = 0;   // far-away copy keeps every third strand, three times as wide

// one strand: a thin ribbon that faces away from the head, visible from both sides
static void strand(Tris& o, const std::vector<V3>& p, float w0, float w1, Col root, Col tip) {
    if (HAIR_SKIP > 1) { if (HAIR_N_++ % HAIR_SKIP) return; w0 *= HAIR_SKIP * .9f; w1 *= HAIR_SKIP * .9f; }
    int n = (int)p.size();
    std::vector<V3> L(n), R(n), N(n); std::vector<Col> C_(n);
    for (int i = 0; i < n; i++) {
        V3 d = norm(p[std::min(n - 1, i + 1)] - p[std::max(0, i - 1)]);
        V3 out = norm(p[i] - v3(0, std::min(p[i].y, .02f), 0));
        V3 side = norm(cross(d, out));
        float t = i / (float)(n - 1), w = w0 + (w1 - w0) * t * t;
        L[i] = p[i] - side * w; R[i] = p[i] + side * w; N[i] = out; C_[i] = mix(root, tip, t);
    }
    for (int i = 0; i + 1 < n; i++) {
        hairVtx(o, L[i], N[i], C_[i]); hairVtx(o, R[i], N[i], C_[i]); hairVtx(o, R[i + 1], N[i + 1], C_[i + 1]);
        hairVtx(o, L[i], N[i], C_[i]); hairVtx(o, R[i + 1], N[i + 1], C_[i + 1]); hairVtx(o, L[i + 1], N[i + 1], C_[i + 1]);
        hairVtx(o, L[i], N[i], C_[i]); hairVtx(o, R[i + 1], N[i + 1], C_[i + 1]); hairVtx(o, R[i], N[i], C_[i]);
        hairVtx(o, L[i], N[i], C_[i]); hairVtx(o, L[i + 1], N[i + 1], C_[i + 1]); hairVtx(o, R[i + 1], N[i + 1], C_[i + 1]);
    }
}

static float hairlineAt(float az) {
    float a = fabsf(az);
    float e = a < 1.0f ? .60f : .60f - .56f * ease(1.0f, 1.45f, a);
    return e - .66f * ease(1.75f, 2.7f, a) + .022f * sinf(az * 23) + .014f * sinf(az * 41 + 1);
}
static void rootOnScalp(Rnd& g, float& az, float& el) {   // even spread over the hair area
    for (int k = 0; k < 40; k++) { az = g.r(-3.14159f, 3.14159f); el = asinf(g.r(-.65f, 1.f)); if (el > hairlineAt(az)) return; }
    el = 1.2f;
}
static V3 slerpDir(float az0, float el0, float az1, float el1, float t) {
    V3 a = v3(sinf(az0) * cosf(el0), sinf(el0), cosf(az0) * cosf(el0)), b = v3(sinf(az1) * cosf(el1), sinf(el1), cosf(az1) * cosf(el1));
    return norm(a * (1 - t) + b * t);
}
static V3 onHead(V3 d, float off) { return skullAt(atan2f(d.x, d.z), asinf(std::max(-1.f, std::min(1.f, d.y))), off); }

// scalp painted under the strands so no skin shows through; fade = skin on the sides turning into hair
static void scalp(Tris& o, Col hair, Col skin, bool fade) {
    grid(o, 34, 73, false, [&](int r, int c) {
        float t = r / 33.0f, az = -3.14159f + 6.28318f * c / 72;
        float e0 = hairlineAt(az) - (fade ? .05f : 0), el = e0 + (1.5708f - e0) * t;
        Col k = shade(hair, .72f);
        if (fade) k = mix(mix(skin, hair, .12f), shade(hair, .85f), ease(.02f, .72f, el + .12f * ease(1.8f, 2.8f, fabsf(az))));
        return GV{skullAt(az, el, .0022f), k, 0, 0, 0};
    }, true);
    for (size_t i = 0; i < o.size(); i++) o[i].b[3] = 100;   // barely shiny
}

static void buildHair(Tris& o, int kind, Col hr, Col skin, unsigned seed) {
    Rnd g{seed * 2654435761u + 12345u};
    bool fadeKind = kind == HS_FADE || kind == HS_CURLYFADE || kind == HS_BUZZ;
    scalp(o, hr, skin, fadeKind);
    Col lift = mix(hr, C(205, 150, 90), .38f);                 // warm highlight colour
    auto tone = [&](float base) { return shade(hr, base * g.r(.85f, 1.18f)); };

    if (fadeKind) {   // short sides: thousands of tiny hairs that get longer going up
        for (int i = 0; i < 2600; i++) {
            float az, el; rootOnScalp(g, az, el);
            float top = ease(.05f, .75f, el);
            if (top < g.f() * .8f) continue;
            float len = .004f + .010f * top + (kind == HS_BUZZ ? .002f : 0);
            V3 a = skullAt(az, el, .002f), b = skullAt(az + g.r(-.04f, .04f), el + len * 4, .002f + len * .7f);
            strand(o, {a, (a + b) * .5f, b}, .0011f, .0002f, mix(skin, hr, .35f + .65f * top), tone(1.0f));
        }
    }
    if (kind == HS_FADE) {   // long textured top, pushed up at the front and swept across
        float quiff = g.r(.35f, 1.1f), way = g.f() < .5f ? -1.f : 1.f;   // everyone wears it a bit differently
        for (int c = 0; c < 190; c++) {
            float az = g.r(-3.14159f, 3.14159f), el = g.r(.80f, 1.5f);
            if (c < 70) { az = g.r(-.95f, .95f); el = g.r(.62f, .95f); }          // front hairline
            float front = ease(1.7f, .2f, fabsf(az));
            float endAz = az * .4f + way * (1.25f + g.r(-.3f, .3f)), endEl = g.r(1.0f, 1.25f);
            float high = .013f + .040f * front * quiff * g.r(.7f, 1.15f);
            Col rc = tone(.78f), tc = g.f() < .25f ? shade(lift, g.r(.85f, 1.05f)) : tone(1.12f);
            for (int k = 0; k < 6; k++) {
                float ja = g.r(-.05f, .05f), je = g.r(-.04f, .04f);
                std::vector<V3> p;
                for (int i = 0; i <= 9; i++) { float t = i / 9.f; V3 d = slerpDir(az + ja, el + je, endAz + ja, endEl + je, t * .9f); p.push_back(onHead(d, .004f + high * sinf(t * 2.5f) + g.r(0, .0015f))); }
                strand(o, p, .0017f, .0002f, rc, tc);
            }
        }
    }
    if (kind == HS_CURLYFADE || kind == HS_CURLS) {
        bool longC = kind == HS_CURLS;
        int clumps = longC ? 150 : 150;
        for (int c = 0; c < clumps; c++) {
            float az, el;
            if (longC) rootOnScalp(g, az, el); else { az = g.r(-3.14159f, 3.14159f); el = g.r(.62f, 1.55f); }
            bool bang = longC && c < 34;
            if (bang) { az = (c % 2 ? 1 : -1) * g.r(.05f, .75f); el = g.r(.85f, 1.15f); }
            float side = az < 0 ? -1.f : 1.f;
            float rad = longC ? g.r(.010f, .017f) : g.r(.007f, .011f), turns = g.r(150.f, 190.f), ph = g.r(0, 6.28f);
            // where the clump ends up lying before it drops
            float aA = az, eA = el;
            if (longC) { float minA = bang ? .95f : 1.05f; if (fabsf(az) < minA) aA = side * (minA + g.r(0, .35f)); eA = bang ? g.r(.05f, .35f) : g.r(-.05f, .3f); }
            float drop = longC ? (bang ? g.r(.04f, .09f) : g.r(.10f, .24f)) : 0;
            Col rc = tone(.75f), tc = g.f() < .3f ? shade(lift, g.r(.9f, 1.1f)) : tone(1.2f);
            std::vector<V3> spine;
            if (longC) {
                for (int i = 0; i <= 8; i++) { float t = i / 8.f; spine.push_back(onHead(slerpDir(az, el, aA, eA, t), .010f + .022f * sinf(t * 2.4f) + g.r(0, .002f))); }
                V3 end = spine.back(), out = norm(v3(end.x, 0, end.z));
                for (int i = 1; i <= 12; i++) { float t = i / 12.f; spine.push_back(end + v3(0, -drop * t, 0) + out * (.038f * sinf(t * 2.0f)) + v3(0, 0, -.015f * t)); }
            } else {
                V3 a = skullAt(az, el, .008f), n = norm(a), lean = v3(g.r(-.02f, .02f), g.r(0, .02f), g.r(0, .025f));
                for (int i = 0; i <= 10; i++) { float t = i / 10.f; spine.push_back(a + (n * .032f + lean) * t); }
            }
            for (int k = 0; k < (longC ? 6 : 5); k++) {
                V3 jit = v3(g.r(-.004f, .004f), g.r(-.004f, .004f), g.r(-.004f, .004f));
                float pj = ph + g.r(-.35f, .35f);
                std::vector<V3> p; float len = 0;
                for (size_t i = 0; i < spine.size(); i++) {
                    V3 d = norm(spine[std::min(spine.size() - 1, i + 1)] - spine[i > 0 ? i - 1 : 0]);
                    V3 s1 = norm(cross(d, fabsf(d.z) > .9f ? v3(1, 0, 0) : v3(0, 0, 1))), s2 = cross(d, s1);
                    if (i) { V3 dd = spine[i] - spine[i - 1]; len += sqrtf(dot(dd, dd)); }
                    float ramp = longC ? ease(.02f, .09f, len) : ease(0.f, .012f, len);
                    // two helix samples per segment keep the ringlets round
                    int sub = longC ? 2 : 1;
                    for (int q = 0; q < sub; q++) {
                        if (i == 0 && q) continue;
                        float f = sub == 1 || i == 0 ? 1.f : (q + 1) / (float)sub;
                        V3 base = i ? spine[i - 1] * (1 - f) + spine[i] * f : spine[0];
                        float l2 = len; if (i) { V3 dd = spine[i] - spine[i - 1]; l2 = len - sqrtf(dot(dd, dd)) * (1 - f); }
                        float a = pj + l2 * turns;
                        p.push_back(base + (s1 * cosf(a) + s2 * sinf(a)) * (rad * ramp) + jit);
                    }
                }
                strand(o, p, longC ? .0029f : .0019f, .0005f, rc, tc);
            }
        }
    }
    if (kind == HS_BUN) {
        const float bAz = 3.14159f, bEl = .98f;
        V3 bun = skullAt(bAz, bEl, .055f);
        for (int c = 0; c < 330; c++) {
            float az, el; rootOnScalp(g, az, el);
            Col rc = tone(.72f), tc = g.f() < .35f ? shade(lift, g.r(.95f, 1.25f)) : tone(1.15f);
            bool loose = el < .42f + g.r(-.15f, .15f);
            for (int k = 0; k < 3; k++) {
                float ja = g.r(-.06f, .06f), je = g.r(-.05f, .05f);
                std::vector<V3> p;
                if (!loose) {   // pulled back and up into the bun
                    for (int i = 0; i <= 11; i++) { float t = i / 11.f; p.push_back(onHead(slerpDir(az + ja, el + je, bAz, bEl, t), .004f + .014f * sinf(t * 3.14f) + .0018f * sinf(t * 19 + c) + .022f * ease(.8f, 1.f, t))); }
                } else {        // left down, wavy, to the shoulders
                    float a1 = fabsf(az) < 1.25f ? (az < 0 ? -1.3f : 1.3f) : az;
                    for (int i = 0; i <= 5; i++) { float t = i / 5.f; p.push_back(onHead(slerpDir(az + ja, el + je, a1, -.05f, t), .004f + .013f * t)); }
                    V3 end = p.back(), out = norm(v3(end.x, 0, end.z)), sd = v3(out.z, 0, -out.x);
                    float drop = g.r(.11f, .19f), ph = c * 1.7f;
                    for (int i = 1; i <= 11; i++) { float t = i / 11.f; p.push_back(end + v3(0, -drop * t, 0) + out * (.018f * sinf(t * 2.2f) + .006f * sinf(t * 11 + ph)) + sd * (.010f * sinf(t * 9 + ph) * t)); }
                }
                strand(o, p, .0024f, .0003f, rc, tc);
            }
        }
        for (int c = 0; c < 110; c++) {   // the knot itself
            V3 n = norm(v3(g.r(-1, 1), g.r(-1, 1), g.r(-1, 1))), u = norm(cross(n, v3(.2f, 1, .1f))), w = cross(n, u);
            float r = g.r(.026f, .050f), a0 = g.r(0, 6.28f), span = g.r(3.0f, 5.6f);
            Col rc = tone(.8f), tc = g.f() < .4f ? shade(lift, g.r(.95f, 1.2f)) : tone(1.15f);
            for (int k = 0; k < 2; k++) {
                std::vector<V3> p; for (int i = 0; i <= 14; i++) { float a = a0 + span * i / 14.f; p.push_back(bun + (u * cosf(a) + w * sinf(a)) * (r + k * .003f) + n * (.012f * sinf(a * 2))); }
                strand(o, p, .0022f, .0004f, rc, tc);
            }
        }
        for (int c = 0; c < 20; c++) {   // loose strands framing the face
            float s = c % 2 ? 1.f : -1.f, az = s * g.r(.10f, .65f), el = g.r(.72f, 1.0f);
            Col rc = tone(.9f), tc = shade(lift, g.r(1.0f, 1.35f));
            float a1 = s * g.r(.82f, 1.15f), drop = g.r(.06f, .17f), ph = g.r(0, 6.28f);
            for (int k = 0; k < 4; k++) {
                float j = g.r(-.035f, .035f);
                std::vector<V3> p; for (int i = 0; i <= 8; i++) { float t = i / 8.f; p.push_back(onHead(slerpDir(az + j, el, a1 + j, .0f + j, t), .006f + .024f * sinf(t * 2.3f))); }
                V3 end = p.back();
                for (int i = 1; i <= 11; i++) { float t = i / 11.f; p.push_back(end + v3(s * (.010f * sinf(t * 8 + ph) + .008f * t), -drop * t, .014f * sinf(t * 2.6f))); }
                strand(o, p, .0017f, .0003f, rc, tc);
            }
        }
    }
}
