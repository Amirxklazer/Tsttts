// r3d.hpp - small OpenGL ES 2 renderer: math, meshes, toon shading, sky, 2D text
#pragma once
#include <GLES2/gl2.h>
#include <cstddef>

namespace r3 {

struct V3 { float x, y, z; };
static inline V3 v3(float x, float y, float z) { return V3{x, y, z}; }
static inline V3 operator+(V3 a, V3 b) { return v3(a.x + b.x, a.y + b.y, a.z + b.z); }
static inline V3 operator-(V3 a, V3 b) { return v3(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline V3 operator*(V3 a, float s) { return v3(a.x * s, a.y * s, a.z * s); }
static inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline V3 cross(V3 a, V3 b) { return v3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
static inline V3 norm(V3 a) { float l = sqrtf(dot(a, a)); return l > 1e-6f ? a * (1 / l) : v3(0, 1, 0); }

struct M4 { float m[16]; };
static M4 ident() { M4 r = {{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}}; return r; }
static M4 operator*(const M4& a, const M4& b) {
    M4 r;
    for (int c = 0; c < 4; c++) for (int w = 0; w < 4; w++) {
        float s = 0; for (int k = 0; k < 4; k++) s += a.m[k * 4 + w] * b.m[c * 4 + k];
        r.m[c * 4 + w] = s;
    }
    return r;
}
static M4 T(float x, float y, float z) { M4 r = ident(); r.m[12] = x; r.m[13] = y; r.m[14] = z; return r; }
static M4 S(float x, float y, float z) { M4 r = ident(); r.m[0] = x; r.m[5] = y; r.m[10] = z; return r; }
static M4 RX(float a) { M4 r = ident(); r.m[5] = cosf(a); r.m[6] = sinf(a); r.m[9] = -sinf(a); r.m[10] = cosf(a); return r; }
static M4 RY(float a) { M4 r = ident(); r.m[0] = cosf(a); r.m[2] = -sinf(a); r.m[8] = sinf(a); r.m[10] = cosf(a); return r; }
static M4 RZ(float a) { M4 r = ident(); r.m[0] = cosf(a); r.m[1] = sinf(a); r.m[4] = -sinf(a); r.m[5] = cosf(a); return r; }
static M4 persp(float fovy, float asp, float zn, float zf) {
    M4 r = {{0}}; float f = 1 / tanf(fovy / 2);
    r.m[0] = f / asp; r.m[5] = f; r.m[10] = (zf + zn) / (zn - zf); r.m[11] = -1; r.m[14] = 2 * zf * zn / (zn - zf);
    return r;
}

struct Vtx { float p[3], n[3]; Uint8 c[4]; Uint8 b[4]; };   // b = bone0, bone1, blend
typedef std::vector<Vtx> Tris;

// ---------- unit primitives (all fit in a 1x1x1 box centred on 0) ----------
static void tri(Tris& t, V3 a, V3 na, V3 b, V3 nb, V3 c, V3 nc) {
    V3 p[3] = {a, b, c}, n[3] = {na, nb, nc};
    for (int i = 0; i < 3; i++) t.push_back(Vtx{{p[i].x, p[i].y, p[i].z}, {n[i].x, n[i].y, n[i].z}, {255, 255, 255, 255}});
}
// superellipsoid: e=1 sphere, e small = rounded box. latFrom/latTo cut it (hair caps, domes)
static Tris superE(int seg, int ring, float e1, float e2, float latFrom = -1.5708f, float latTo = 1.5708f) {
    auto pw = [](float v, float e) { return v < 0 ? -powf(-v, e) : powf(v, e); };
    auto P = [&](float la, float lo) {
        float cl = pw(cosf(la), e1);
        return v3(0.5f * cl * pw(cosf(lo), e2), 0.5f * pw(sinf(la), e1), 0.5f * cl * pw(sinf(lo), e2));
    };
    auto N = [&](float la, float lo) {
        float cl = pw(cosf(la), 2 - e1);
        return norm(v3(cl * pw(cosf(lo), 2 - e2), pw(sinf(la), 2 - e1), cl * pw(sinf(lo), 2 - e2)));
    };
    Tris t;
    for (int r = 0; r < ring; r++) {
        float a = latFrom + (latTo - latFrom) * r / ring, b = latFrom + (latTo - latFrom) * (r + 1) / ring;
        for (int s = 0; s < seg; s++) {
            float c = 6.28318f * s / seg, d = 6.28318f * (s + 1) / seg;
            tri(t, P(a, c), N(a, c), P(b, c), N(b, c), P(b, d), N(b, d));
            tri(t, P(a, c), N(a, c), P(b, d), N(b, d), P(a, d), N(a, d));
        }
    }
    return t;
}
// tapered cylinder along Y; top = top radius relative to bottom
static Tris cylinder(int seg, float top) {
    Tris t;
    for (int s = 0; s < seg; s++) {
        float a = 6.28318f * s / seg, b = 6.28318f * (s + 1) / seg;
        V3 p0 = v3(cosf(a) * .5f, -.5f, sinf(a) * .5f), p1 = v3(cosf(b) * .5f, -.5f, sinf(b) * .5f);
        V3 q0 = v3(p0.x * top, .5f, p0.z * top), q1 = v3(p1.x * top, .5f, p1.z * top);
        V3 n0 = norm(v3(cosf(a), (1 - top) * .5f, sinf(a))), n1 = norm(v3(cosf(b), (1 - top) * .5f, sinf(b)));
        tri(t, p0, n0, q0, n0, q1, n1); tri(t, p0, n0, q1, n1, p1, n1);
        V3 up = v3(0, 1, 0), dn = v3(0, -1, 0);
        tri(t, v3(0, .5f, 0), up, q1, up, q0, up); tri(t, v3(0, -.5f, 0), dn, p0, dn, p1, dn);
    }
    return t;
}
static Tris cubeT() {
    Tris t;
    const V3 N[6] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
    const V3 U[6] = {{0, 0, -1}, {0, 0, 1}, {1, 0, 0}, {1, 0, 0}, {1, 0, 0}, {-1, 0, 0}};
    for (int f = 0; f < 6; f++) {
        V3 n = N[f], u = U[f], w = cross(n, u);
        V3 c = n * .5f, a = c - u * .5f - w * .5f, b = c + u * .5f - w * .5f, d = c + u * .5f + w * .5f, e = c - u * .5f + w * .5f;
        tri(t, a, n, b, n, d, n); tri(t, a, n, d, n, e, n);
    }
    return t;
}
static Tris P_CUBE, P_SPH, P_SPHLO, P_ROUND, P_CYL, P_CONE, P_TAPER, P_DOME, P_CAP;
static void initPrims() {
    P_CUBE = cubeT(); P_SPH = superE(16, 12, 1, 1); P_SPHLO = superE(8, 6, 1, 1);
    P_ROUND = superE(16, 10, .45f, .55f); P_CYL = cylinder(14, 1); P_CONE = cylinder(10, .02f); P_TAPER = cylinder(14, .78f);
    P_DOME = superE(16, 8, 1, 1, 0.0f, 1.5708f); P_CAP = superE(18, 10, 1, 1, 0.12f, 1.5708f);
}

// append a transformed, coloured primitive. alpha < 255 means "glows"
static void add(Tris& out, const Tris& prim, const M4& m, Col c) {
    V3 a = v3(m.m[0], m.m[1], m.m[2]), b = v3(m.m[4], m.m[5], m.m[6]), d = v3(m.m[8], m.m[9], m.m[10]);
    V3 na = cross(b, d), nb = cross(d, a), nc = cross(a, b);
    float sg = dot(a, na) < 0 ? -1.0f : 1.0f;
    for (const Vtx& v : prim) {
        Vtx o = {};
        for (int i = 0; i < 3; i++) o.p[i] = m.m[i] * v.p[0] + m.m[4 + i] * v.p[1] + m.m[8 + i] * v.p[2] + m.m[12 + i];
        V3 n = norm(na * v.n[0] + nb * v.n[1] + nc * v.n[2]) * sg;
        o.n[0] = n.x; o.n[1] = n.y; o.n[2] = n.z; o.c[0] = c.r; o.c[1] = c.g; o.c[2] = c.b; o.c[3] = c.a;
        out.push_back(o);
    }
}
static void box(Tris& o, float x, float y, float z, float w, float h, float d, Col c) { add(o, P_CUBE, T(x, y, z) * S(w, h, d), c); }
static void ball(Tris& o, float x, float y, float z, float w, float h, float d, Col c) { add(o, P_SPH, T(x, y, z) * S(w, h, d), c); }
static void rbox(Tris& o, float x, float y, float z, float w, float h, float d, Col c) { add(o, P_ROUND, T(x, y, z) * S(w, h, d), c); }
static void cyl(Tris& o, float x, float y, float z, float w, float h, float d, Col c) { add(o, P_CYL, T(x, y, z) * S(w, h, d), c); }

struct Mesh { GLuint vbo = 0; int n = 0; };
static std::vector<GLuint> BUFS;
static Mesh upload(const Tris& t) {
    Mesh m; m.n = (int)t.size(); if (!m.n) return m;
    glGenBuffers(1, &m.vbo); glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
    glBufferData(GL_ARRAY_BUFFER, t.size() * sizeof(Vtx), t.data(), GL_STATIC_DRAW);
    return m;
}
static void freeMesh(Mesh& m) { if (m.vbo) glDeleteBuffers(1, &m.vbo); m = Mesh(); }

static GLuint makeProg(const char* vs, const char* fs, const char* a0, const char* a1, const char* a2) {
    auto sh = [](GLenum type, const char* src) {
        GLuint s = glCreateShader(type); glShaderSource(s, 1, &src, nullptr); glCompileShader(s);
        GLint ok = 0; glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
        if (!ok) { char log[800]; glGetShaderInfoLog(s, 800, nullptr, log); fprintf(stderr, "shader: %s\n", log); }
        return s;
    };
    GLuint p = glCreateProgram(), v = sh(GL_VERTEX_SHADER, vs), f = sh(GL_FRAGMENT_SHADER, fs);
    glAttachShader(p, v); glAttachShader(p, f);
    glBindAttribLocation(p, 0, a0); glBindAttribLocation(p, 1, a1); glBindAttribLocation(p, 2, a2); glBindAttribLocation(p, 3, "aB");
    glLinkProgram(p); glDeleteShader(v); glDeleteShader(f);
    GLint ok = 0; glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) { char log[800]; glGetProgramInfoLog(p, 800, nullptr, log); fprintf(stderr, "link: %s\n", log); }
    return p;
}

static GLuint pLit, pSky, p2D, texFont, quadVbo, uiVbo;
static M4 VP; static V3 EYE;
struct Env { V3 sun; float sunC[3], amb[3], fog[3], fogD; float top[3], hor[3]; float grid, stars; };
static Env ENV;

static void initGL() {
    pLit = makeProg(
        "attribute vec3 aP; attribute vec3 aN; attribute vec4 aC; attribute vec4 aB;"
        "uniform mat4 uVP; uniform mat4 uB[12]; uniform mediump float uOut; uniform mediump vec3 uEye;"
        "varying vec3 vN; varying vec4 vC; varying vec3 vW; varying float vH;"
        "void main(){ vH = aB.w/255.0; float k = aB.z/255.0; mat4 M = uB[int(aB.x)]*(1.0-k) + uB[int(aB.y)]*k; vec3 n = normalize(mat3(M[0].xyz,M[1].xyz,M[2].xyz)*aN);"
        " vec4 w = M*vec4(aP,1.0); w.xyz += n*uOut*clamp(distance(w.xyz,uEye)*0.35,0.5,2.0);"
        " vN = n; vC = aC; vW = w.xyz; gl_Position = uVP*w; }",
        "precision mediump float; varying vec3 vN; varying vec4 vC; varying vec3 vW; varying float vH;"
        "uniform vec3 uSun,uSunC,uAmb,uFog,uEye,uTint; uniform float uFogD,uOut;"
        "void main(){ vec3 n = normalize(vN); vec3 col;"
        " if(uOut>0.0){ col = vC.rgb*0.3; }"
        " else { float d = dot(n,uSun); float band = smoothstep(-0.35,0.45,d)*0.7 + smoothstep(0.35,0.95,d)*0.3;"
        "  vec3 v = normalize(uEye-vW); float rim = pow(1.0-max(dot(n,v),0.0),3.0);"
        "  vec3 hemi = uAmb*(0.85+0.15*n.y);"
        "  col = vC.rgb*uTint*(hemi + uSunC*band) + uSunC*rim*0.12;"
        "  if(vH>0.01){ vec3 hv = normalize(uSun+v); float sp = pow(max(dot(n,hv),0.0),16.0); col += (vC.rgb*1.6+0.05)*sp*0.55*vH*uSunC; }"
        "  col = mix(vC.rgb*1.15, col, vC.a); }"
        " float f = 1.0-exp(-pow(distance(vW,uEye)*uFogD,2.0));"
        " gl_FragColor = vec4(mix(col,uFog,clamp(f,0.0,1.0)),1.0); }",
        "aP", "aN", "aC");
    pSky = makeProg(
        "attribute vec2 aP; varying vec2 vP; void main(){ vP=aP; gl_Position=vec4(aP,0.999,1.0); }",
        "precision mediump float; varying vec2 vP; uniform vec3 uTop,uHor,uF,uR,uU; uniform float uGrid,uStars,uT;"
        "float h(vec2 p){ return fract(sin(dot(p,vec2(12.9,78.2)))*437.5); }"
        "void main(){ vec3 d = normalize(uF + uR*vP.x + uU*vP.y);"
        " float k = clamp(d.y*1.6,0.0,1.0); vec3 c = mix(uHor,uTop,sqrt(k));"
        " vec2 sp = vec2(atan(d.x,d.z)*40.0, d.y*70.0);"
        " c += uStars*step(0.985,h(floor(sp)))*step(0.02,d.y)*0.8;"
        " if(uGrid>0.0){ vec2 q = vec2(atan(d.x,d.z)*7.0, d.y*11.0 - uT*0.15);"
        "  vec2 f = abs(fract(q)-0.5); float line = step(0.46,max(f.x,f.y));"
        "  float blk = step(1.0-uGrid*0.25, h(floor(q)+floor(uT*3.0)));"
        "  c = mix(c, vec3(0.02,0.03,0.05), uGrid*0.7); c += line*uGrid*vec3(0.1,0.9,0.7); c += blk*vec3(0.9,0.1,0.7)*0.6; }"
        " gl_FragColor = vec4(c,1.0); }",
        "aP", "b", "c");
    p2D = makeProg(
        "attribute vec2 aP; attribute vec2 aT; attribute vec4 aC; varying vec2 vT; varying vec4 vC;"
        "void main(){ vT=aT; vC=aC; gl_Position=vec4(aP.x/640.0-1.0, 1.0-aP.y/360.0, 0.0, 1.0); }",
        "precision mediump float; varying vec2 vT; varying vec4 vC; uniform sampler2D uTex;"
        "void main(){ float a = vT.x<0.0 ? 1.0 : texture2D(uTex,vT).a; gl_FragColor = vec4(vC.rgb, vC.a*a); }",
        "aP", "aT", "aC");
    std::vector<Uint8> px(256 * 512 * 4, 0);
    for (int y = 0; y < 448; y++) for (int x = 0; x < 256; x++) { int i = (y * 256 + x) * 4; px[i] = px[i + 1] = px[i + 2] = 255; px[i + 3] = FONT_ATLAS[y * 256 + x]; }
    glGenTextures(1, &texFont); glBindTexture(GL_TEXTURE_2D, texFont);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 256, 512, 0, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    const float q[12] = {-1, -1, 1, -1, 1, 1, -1, -1, 1, 1, -1, 1};
    glGenBuffers(1, &quadVbo); glBindBuffer(GL_ARRAY_BUFFER, quadVbo); glBufferData(GL_ARRAY_BUFFER, sizeof q, q, GL_STATIC_DRAW);
    glGenBuffers(1, &uiVbo);
    initPrims();
}

static void sky(V3 f, V3 r, V3 u, float tanY, float asp, float t) {
    glDisable(GL_DEPTH_TEST); glDisable(GL_CULL_FACE); glDisable(GL_BLEND); glDepthMask(GL_FALSE);
    glUseProgram(pSky);
    auto L = [&](const char* n) { return glGetUniformLocation(pSky, n); };
    V3 rr = r * (tanY * asp), uu = u * tanY;
    glUniform3fv(L("uTop"), 1, ENV.top); glUniform3fv(L("uHor"), 1, ENV.hor);
    glUniform3f(L("uF"), f.x, f.y, f.z); glUniform3f(L("uR"), rr.x, rr.y, rr.z); glUniform3f(L("uU"), uu.x, uu.y, uu.z);
    glUniform1f(L("uGrid"), ENV.grid); glUniform1f(L("uStars"), ENV.stars); glUniform1f(L("uT"), t);
    glBindBuffer(GL_ARRAY_BUFFER, quadVbo);
    glEnableVertexAttribArray(0); glDisableVertexAttribArray(1); glDisableVertexAttribArray(2); glDisableVertexAttribArray(3);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glDepthMask(GL_TRUE);
}

static GLint uM, uOut, uTint;
static void beginLit() {
    glUseProgram(pLit); glEnable(GL_DEPTH_TEST); glEnable(GL_CULL_FACE); glDisable(GL_BLEND); glCullFace(GL_BACK);
    auto L = [&](const char* n) { return glGetUniformLocation(pLit, n); };
    uM = L("uB[0]"); uOut = L("uOut"); uTint = L("uTint");
    glUniformMatrix4fv(L("uVP"), 1, GL_FALSE, VP.m);
    V3 s = norm(ENV.sun);
    glUniform3f(L("uSun"), s.x, s.y, s.z); glUniform3fv(L("uSunC"), 1, ENV.sunC); glUniform3fv(L("uAmb"), 1, ENV.amb);
    glUniform3fv(L("uFog"), 1, ENV.fog); glUniform1f(L("uFogD"), ENV.fogD); glUniform3f(L("uEye"), EYE.x, EYE.y, EYE.z);
    glUniform3f(uTint, 1, 1, 1); glUniform1f(uOut, 0);
}
static void draw(const Mesh& m, const M4& model, bool outline = false) {
    if (!m.n) return;
    glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
    glEnableVertexAttribArray(0); glEnableVertexAttribArray(1); glEnableVertexAttribArray(2); glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 4, GL_UNSIGNED_BYTE, GL_FALSE, sizeof(Vtx), (void*)offsetof(Vtx, b));
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vtx), (void*)offsetof(Vtx, p));
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vtx), (void*)offsetof(Vtx, n));
    glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(Vtx), (void*)offsetof(Vtx, c));
    glUniformMatrix4fv(uM, 1, GL_FALSE, model.m);
    glDrawArrays(GL_TRIANGLES, 0, m.n);
    if (outline) {
        glCullFace(GL_FRONT); glUniform1f(uOut, 0.0032f);
        glDrawArrays(GL_TRIANGLES, 0, m.n);
        glUniform1f(uOut, 0); glCullFace(GL_BACK);
    }
}

static void drawSkin(const Mesh& m, const M4* bones, int n, bool outline) {
    if (!m.n) return;
    glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
    for (int i = 0; i < 4; i++) glEnableVertexAttribArray(i);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vtx), (void*)offsetof(Vtx, p));
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vtx), (void*)offsetof(Vtx, n));
    glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(Vtx), (void*)offsetof(Vtx, c));
    glVertexAttribPointer(3, 4, GL_UNSIGNED_BYTE, GL_FALSE, sizeof(Vtx), (void*)offsetof(Vtx, b));
    glUniformMatrix4fv(uM, n, GL_FALSE, bones[0].m);
    glDrawArrays(GL_TRIANGLES, 0, m.n);
    if (outline) { glCullFace(GL_FRONT); glUniform1f(uOut, 0.0032f); glDrawArrays(GL_TRIANGLES, 0, m.n); glUniform1f(uOut, 0); glCullFace(GL_BACK); }
}

// ---------- 2D overlay (1280x720 space) ----------
struct V2 { float x, y, u, v; Uint8 c[4]; };
static std::vector<V2> UI;
static void quad(float x, float y, float w, float h, Col c, float u0 = -1, float v0 = -1, float u1 = -1, float v1 = -1) {
    V2 a = {x, y, u0, v0, {c.r, c.g, c.b, c.a}}, b = {x + w, y, u1, v0, {c.r, c.g, c.b, c.a}},
       d = {x + w, y + h, u1, v1, {c.r, c.g, c.b, c.a}}, e = {x, y + h, u0, v1, {c.r, c.g, c.b, c.a}};
    UI.push_back(a); UI.push_back(b); UI.push_back(d); UI.push_back(a); UI.push_back(d); UI.push_back(e);
}
static std::vector<int> utf8(const std::string& s) {
    std::vector<int> o;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = s[i];
        if (c >= 0xC0 && c < 0xE0 && i + 1 < s.size()) { o.push_back(((c & 31) << 6) | (s[i + 1] & 63)); i++; }
        else if (c >= 0xE0) { i += 2; o.push_back('?'); }
        else o.push_back(c);
    }
    return o;
}
static float gtextW(const std::string& s, float sc) { return utf8(s).size() * 10 * sc; }
static void gtext(const std::string& s, float x, float y, float sc, Col c, int align = 0) {
    std::vector<int> u = utf8(s);
    float w = u.size() * 10 * sc; if (align == 1) x -= w / 2; if (align == 2) x -= w;
    for (int pass = 0; pass < 2; pass++) {
        float px = x + (pass ? 0 : 2), py = y + (pass ? 0 : 2);
        Col k = pass ? c : C(0, 0, 0, c.a * 2 / 3);
        for (int ch : u) {
            if (ch >= 32 && ch < 256) {
                int i = ch - 32; float tu = (i % 16) * 16 / 256.0f, tv = (i / 16) * 32 / 512.0f;
                quad(px, py + 4 * sc, 10 * sc, 20 * sc, k, tu + .5f / 256, tv + 1.5f / 512, tu + 15.5f / 256, tv + 30.5f / 512);
            }
            px += 10 * sc;
        }
    }
}
static void flushUI() {
    if (UI.empty()) return;
    glDisable(GL_DEPTH_TEST); glDisable(GL_CULL_FACE); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glUseProgram(p2D); glBindTexture(GL_TEXTURE_2D, texFont);
    glBindBuffer(GL_ARRAY_BUFFER, uiVbo); glBufferData(GL_ARRAY_BUFFER, UI.size() * sizeof(V2), UI.data(), GL_STREAM_DRAW);
    glEnableVertexAttribArray(0); glEnableVertexAttribArray(1); glEnableVertexAttribArray(2);
    glDisableVertexAttribArray(3);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(V2), (void*)offsetof(V2, x));
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(V2), (void*)offsetof(V2, u));
    glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(V2), (void*)offsetof(V2, c));
    glDrawArrays(GL_TRIANGLES, 0, (int)UI.size());
    UI.clear();
}
}  // namespace r3
