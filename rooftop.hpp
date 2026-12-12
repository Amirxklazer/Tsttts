// rooftop.hpp - Chapter 5 "Rooftop Rules": one long first-person 3D chapter, no days.
// Story, tasks and places are all in this file; buildSteps() is the script.
#pragma once
#include "people3d.hpp"
#ifdef __SWITCH__
#include <switch.h>
#endif

namespace rt {
using namespace r3;

enum { SC_ROOF, SC_STREET, SC_METRO, SC_TRAIN, SC_DZ, SC_LOT };
enum { K_DO, K_SEQ, K_CINE, K_THROTTLE, K_CARD };
enum { PR_NONE, PR_CHAIR, PR_DISH, PR_CRATE, PR_DOOR, PR_CHIP, PR_SWITCH, PR_RUBBLE, PR_RING, PR_SEAT, PR_TANK, PR_PAINT, PR_FOOT, PR_BLOCK };

struct Line { std::string who, txt; };
struct Target { float x, z; std::string label; float hold; int prop; std::string npc; std::vector<Line> after; bool done = false; };
struct Step { int scene; int kind; std::string goal; std::vector<Line> intro; std::vector<Target> t; std::string card, sub; };

static std::vector<Step> STEPS;

static Target TG(float x, float z, const std::string& label, float hold, int prop, std::vector<Line> after = {}, const std::string& npc = "") {
    Target t; t.x = x; t.z = z; t.label = label; t.hold = hold; t.prop = prop; t.after = after; t.npc = npc; return t;
}
static Target NP(const std::string& npc, const std::string& label, std::vector<Line> after, float hold = 0, int prop = PR_NONE) { return TG(0, 0, label, hold, prop, after, npc); }
static void ST(int scene, int kind, const std::string& goal, std::vector<Line> intro, std::vector<Target> t = {}, const std::string& card = "", const std::string& sub = "") {
    Step s; s.scene = scene; s.kind = kind; s.goal = goal; s.intro = intro; s.t = t; s.card = card; s.sub = sub; STEPS.push_back(s);
}

static int STEP_GOV = 0, STEP_CHIPS = 0, STEP_PICK = 0, STEP_SIT = 0, STEP_M1 = 0, STEP_END = 0;

static void buildSteps() {
    STEPS.clear();
    // ------------------------------------------------ the rooftop
    ST(SC_ROOF, K_CARD, "", {}, {}, "ROOFTOP RULES", "Chapter 5");
    ST(SC_ROOF, K_DO, "Tell everyone the rooftop picnic is starting.",
       {{"Dalia", "Rooftop Rules! Rule one: nobody sits until the picnic is ready. Rule two: I make the rules."},
        {"Amir", "Great. I love rules I didn't vote for."}},
       {NP("dalia", "Talk to Dalia", {{"Dalia", "You're on chairs, antenna and water. Yes, all three. You're welcome."}}),
        NP("gabriel", "Talk to Gabriel", {{"Gabriel", "I already agreed to every rule. Dalia made them, so they're probably amazing."}, {"Dalia", "Stop agreeing with me. It's weird."}}),
        NP("amine", "Talk to Amine", {{"Amine", "I came all the way from Ilot 22. There better be snacks."}}),
        NP("jilali", "Talk to Jilali", {{"Jilali", "I'm ten. Ten-year-olds get the first sandwich. It's a rule."}, {"Dalia", "It is NOT one of the rules."}}),
        NP("alicia", "Talk to Alicia", {{"Alicia", "Amir! Is the sky always that shiny? It blinked at me."}, {"Amir", "Skies don't blink, Alicia."}}),
        NP("tansaouti", "Talk to Adam Tansaouti", {{"Adam Tansaouti", "Cousin! I saved you a spot. And I only ate a little bit of it."}}),
        NP("amyas", "Talk to Amyas", {{"Amyas", "I brought ice cream. It's not for you."}, {"Amyas", "...Fine. One."}, {"Amir", "I didn't even want it. Which flavour."}})});
    ST(SC_ROOF, K_DO, "Set up the chairs around the table.", {{"Dalia", "Four chairs. Around the table. Not 'near'. Around."}},
       {TG(-9, -7, "Place chair", 1.6f, PR_CHAIR), TG(-7, -7, "Place chair", 1.6f, PR_CHAIR), TG(-9, -4, "Place chair", 1.6f, PR_CHAIR), TG(-7, -4, "Place chair", 1.6f, PR_CHAIR)});
    ST(SC_ROOF, K_SEQ, "Fix the antenna so the music works.", {{"Raceem", "The antenna's in pieces. Spare dish is by the water tanks. Don't drop it."}},
       {TG(11, -10, "Take the spare dish", 1.5f, PR_CRATE), TG(10, 9, "Mount the dish", 4.0f, PR_DISH), TG(12, 1, "Reconnect the cable box", 3.0f, PR_SWITCH),
        TG(10, 9, "Aim the dish", 4.0f, PR_DISH, {{"Raceem", "Signal! ...Wait. It's only picking up one channel. It just says PLEASE STAY INSIDE."}})});
    ST(SC_ROOF, K_DO, "Fill the water from both tanks.", {{"Amine", "Two tanks, two valves. Teamwork. You do the work, I do the team."}},
       {TG(11, -12, "Turn the valve", 3.5f, PR_TANK), TG(7, -12, "Turn the valve", 3.5f, PR_TANK, {{"Adam", "Guys... why are there trucks around the whole building?"}})});
    STEP_GOV = (int)STEPS.size();
    ST(SC_ROOF, K_CINE, "The government has arrived.",
       {{"Loudspeaker", "ATTENTION. BY ORDER OF THE GOVERNMENT, BUILDING 14 WILL BE DEMOLISHED."},
        {"Loudspeaker", "DEMOLITION BEGINS NOW. PLEASE REMAIN CALM AND REMAIN INSIDE."},
        {"Gabriel", "Remain INSIDE a building you're knocking down?"},
        {"Dalia", "They can't do this. It's OUR building. Rule three: nobody touches the 14!"},
        {"Amyas", "I don't think they read your rules."},
        {"Amir", "Grab what matters. Everyone to the roof door. Now."}});
    ST(SC_ROOF, K_DO, "Save what matters before the roof breaks.", {{"Amir", "My hard drive. The photo wall. Alicia's plush. The first 14 sign. Go."}},
       {TG(-11, 9, "Grab Amir's hard drive", 3.0f, PR_CRATE), TG(-12, -11, "Take down the photo wall", 4.0f, PR_CRATE),
        TG(3, 11, "Rescue Alicia's plush", 2.0f, PR_CRATE, {{"Alicia", "MISTER BISCUIT! You saved him!"}}), TG(0, -12.5f, "Unbolt the old 14 sign", 5.0f, PR_SWITCH)});
    STEP_CHIPS = (int)STEPS.size();
    ST(SC_ROOF, K_DO, "Help everyone take out the chips.",
       {{"Gabriel", "Wait. When the loudspeaker talks, something buzzes behind my ear."},
        {"Amine", "Mine too. It's... a little light. A chip. It comes off like a sticker."},
        {"Amir", "Everybody hold still. We're taking them all off."}},
       {NP("gabriel", "Peel off Gabriel's chip", {{"Gabriel", "Oh. The sun has a corner. Why does the sun have a corner?"}}, 3, PR_CHIP),
        NP("dalia", "Peel off Dalia's chip", {{"Dalia", "I remember... there was never a smell of rain here. Not once."}}, 3, PR_CHIP),
        NP("amine", "Peel off Amine's chip", {{"Amine", "My walk from Ilot 22. I can't remember a single step of it."}}, 3, PR_CHIP),
        NP("alicia", "Gently peel off Alicia's chip", {{"Alicia", "Tickles! Amir, the clouds are squares!"}}, 3, PR_CHIP),
        NP("tansaouti", "Peel off Adam's chip", {{"Adam Tansaouti", "Cousin... the birds are the same bird. Over and over."}}, 3, PR_CHIP),
        NP("amyas", "Peel off Amyas's chip", {{"Amyas", "If this is fake, then my ice cream..."}, {"Amir", "Focus."}}, 3, PR_CHIP),
        NP("raceem", "Peel off Raceem's chip", {{"Raceem", "The antenna only had one channel because there's only one channel."}}, 3, PR_CHIP),
        NP("adam_t", "Peel off Adam Bachouche's chip", {{"Adam Bachouche", "...Huh. I've been seventeen for a really long time."}}, 3, PR_CHIP),
        NP("jilali", "Peel off Jilali's chip", {{"Jilali", "I've been ten forever. I counted my birthdays. There aren't any."}}, 3, PR_CHIP),
        TG(0, 3, "Take out your own chip", 4.0f, PR_RING, {{"Amir", "...There it is. The sky isn't a sky. It's a screen."}, {"Amir", "This whole planet is fake."}, {"Dalia", "Then where's the real one?"}, {"Gabriel", "The metro. Every map stops at the metro."}, {"Amir", "Then we run."}})});
    // ------------------------------------------------ the run
    ST(SC_STREET, K_CARD, "", {}, {}, "THE RUN", "The 14 is coming down.");
    STEP_PICK = (int)STEPS.size();
    ST(SC_STREET, K_DO, "Pick up Alicia and Adam.", {{"Alicia", "My legs are too small for running away!"}, {"Adam Tansaouti", "Mine are medium small. Carry me too."}},
       {NP("alicia", "Pick up Alicia", {{"Alicia", "Up! Don't drop me. Don't drop Mister Biscuit."}}, 1),
        NP("tansaouti", "Pick up Adam", {{"Adam Tansaouti", "Two passengers. You're a bus now, cousin."}}, 1)});
    ST(SC_STREET, K_SEQ, "Run to the metro. Stay out of the searchlights.", {{"Amir", "Hold on tight. Both of you."}},
       {TG(0, -40, "Reach the first cover", -1, PR_RING, {{"Amine", "Drones! Don't step in the light."}}),
        TG(-4, -78, "Reach the old bus stop", -1, PR_RING, {{"Dalia", "Don't look back at it, Amir."}, {"Amir", "I'm not. ...That was our whole life."}}),
        TG(4, -112, "Cross the broken square", -1, PR_RING, {{"Alicia", "The road has squares under it!"}}),
        TG(0, -146, "Get down to the metro", -1, PR_RING)});
    ST(SC_METRO, K_SEQ, "Get everyone onto the train.", {{"Gabriel", "Empty. No guards, no people, no driver on the platform. Just a train with its doors open."}},
       {TG(0, -6, "Cross the platform", -1, PR_RING), TG(2.6f, -6, "Board the train", -1, PR_RING)});
    STEP_SIT = (int)STEPS.size();
    ST(SC_TRAIN, K_SEQ, "Sit everyone down, then sit for a moment.", {{"Amir", "Alicia, Adam, you get the window seats."}},
       {TG(-.8f, 2, "Put Alicia and Adam on the seats", 2, PR_SEAT, {{"Alicia", "Is the real world nice?"}, {"Amir", "It has real rain. You'll see."}}),
        TG(.8f, -1, "Sit down", 2, PR_SEAT, {{"Dalia", "...We left everything."}, {"Gabriel", "We didn't leave us."}, {"Dalia", "Gabriel. That was almost good."}, {"Amine", "The train isn't moving. Who's driving this thing?"}, {"Amir", "I'll ask the pilot."}})});
    ST(SC_TRAIN, K_SEQ, "Walk to the front and find the pilot.", {},
       {TG(0, -34, "Open the cab door", 1.5f, PR_DOOR, {{"Amir", "Hello? ...There's no one. The seat's empty. There was never anyone."}, {"Amir", "Fine. I'll drive."}})});
    ST(SC_TRAIN, K_SEQ, "Start up the train.", {},
       {TG(-.9f, -36.2f, "Power switch", 1.5f, PR_SWITCH), TG(.9f, -36.2f, "Door lock switch", 1.5f, PR_SWITCH), TG(0, -36.6f, "Release the brake", 2.5f, PR_SWITCH)});
    ST(SC_TRAIN, K_THROTTLE, "Hold A: push to the speed of light.", {{"Amir", "Everyone hold on to something!"}});
    // ------------------------------------------------ the real world
    ST(SC_DZ, K_CARD, "", {}, {}, "", "");
    ST(SC_DZ, K_SEQ, "Get off at your station.",
       {{"Announcement", "Prochain arr\xC3\xAAt: AADL CNEP Reghaia 2000 Logements."},
        {"Gabriel", "That's... a real station. Real tracks. Real Algeria."},
        {"Alicia", "Amir, the air smells like bread."}},
       {TG(-4.5f, -4, "Step onto the platform", -1, PR_RING, {{"Amine", "AADL. CNEP. 2000 Logements. We're really in Reghaia."}}), TG(-9, -26, "Leave the station", -1, PR_RING)});
    ST(SC_LOT, K_SEQ, "Find Ilot14.", {{"Amir", "Past Ilot 10, past Ilot 11. It should be right here."}},
       {TG(0, 24, "Follow the street", -1, PR_RING), TG(0, 10, "Look for the 14", -1, PR_RING,
        {{"Dalia", "...It's gone."}, {"Adam Tansaouti", "Maybe it's hiding?"}, {"Amir", "It's not hiding. So we build it."}, {"Gabriel", "All of it?"}, {"Amir", "All of it. Better."}})});
    // ------------------------------------------------ five months
    STEP_M1 = (int)STEPS.size();
    ST(SC_LOT, K_CARD, "", {}, {}, "MONTH 1", "Clear the ground");
    std::vector<Target> rub;
    const float rx[8] = {-9, -5, 2, 8, 9, -8, 1, 6}, rz[8] = {-8, 2, -5, -9, 3, 7, 5, 8};
    for (int i = 0; i < 8; i++) rub.push_back(TG(rx[i], rz[i], "Clear rubble", 3.0f, PR_RUBBLE));
    ST(SC_LOT, K_DO, "Month 1: clear all the rubble.", {{"Amine", "Gloves on. Month one is just rocks. So many rocks."}}, rub);
    ST(SC_LOT, K_CARD, "", {}, {}, "MONTH 2", "Foundations");
    std::vector<Target> ft;
    const float fx[8] = {-10, 0, 10, 10, 10, 0, -10, -10}, fz[8] = {-10, -10, -10, 0, 10, 10, 10, 0};
    for (int i = 0; i < 8; i++) ft.push_back(TG(fx[i], fz[i], "Pour a footing", 3.5f, PR_FOOT));
    ft[7].after = {{"Dalia", "Rule four: this time the building gets a REAL foundation."}};
    ST(SC_LOT, K_DO, "Month 2: pour the foundations.", {{"Raceem", "Stronger than before. Eight footings."}}, ft);
    ST(SC_LOT, K_CARD, "", {}, {}, "MONTH 3", "Walls and floors");
    std::vector<Target> wl;
    for (int i = 0; i < 6; i++) {
        float tx = (i % 3 - 1) * 9.0f, tz = i < 3 ? -11.0f : 11.0f;
        wl.push_back(TG(15, -4 + i * 1.8f, "Pick up blocks", 1.5f, PR_BLOCK)); wl.push_back(TG(tx, tz, "Lay the blocks", 3.0f, PR_RING));
    }
    wl[11].after = {{"Amyas", "I hate to say it, but it looks like home."}, {"Amir", "Don't cry on the wet cement."}};
    ST(SC_LOT, K_SEQ, "Month 3: carry blocks and raise the walls.", {{"Adam Bachouche", "Pallets are on the right. I'm not carrying yours."}}, wl);
    ST(SC_LOT, K_CARD, "", {}, {}, "MONTH 4", "Better than before");
    ST(SC_LOT, K_DO, "Month 4: add the new stuff.", {{"Amine", "Wishlist time. Everything the old one didn't have."}},
       {TG(-6, 13, "Install real doors", 4, PR_DOOR), TG(6, 13, "Install big windows", 4, PR_DOOR), TG(-13, 0, "Build an elevator that works", 5, PR_SWITCH, {{"Gabriel", "It goes up AND down. On purpose."}}),
        TG(13, -10, "Wire the solar panels", 4, PR_SWITCH), TG(-13, -10, "Plant the rooftop garden", 4, PR_CRATE, {{"Alicia", "Mister Biscuit wants a flower."}}), TG(0, -13, "Set up the new cinema room", 4, PR_CRATE)});
    ST(SC_LOT, K_CARD, "", {}, {}, "MONTH 5", "Paint it 14");
    ST(SC_LOT, K_DO, "Month 5: paint it and hang the sign.", {{"Dalia", "Orange. Obviously."}},
       {TG(-9, 13, "Paint the wall", 3, PR_PAINT), TG(9, 13, "Paint the wall", 3, PR_PAINT), TG(13, 6, "Paint the wall", 3, PR_PAINT), TG(-13, 6, "Paint the wall", 3, PR_PAINT),
        TG(0, 13.5f, "Hang the old 14 sign", 6, PR_SWITCH, {{"Alicia", "IT'S HOME!"}, {"Amir", "Yeah. It's home."}})});
    STEP_END = (int)STEPS.size();
    ST(SC_LOT, K_DO, "Life goes on. Say hi to everyone.", {{"Amir", "Five months. Real ground, real sky, real us."}},
       {NP("dalia", "Talk to Dalia", {{"Dalia", "Rule one of the new roof: everyone sits whenever they want."}}),
        NP("gabriel", "Talk to Gabriel", {{"Gabriel", "Did you hear her? She changed a rule. History."}}),
        NP("amine", "Talk to Amine", {{"Amine", "I walked here from Ilot 22. I remember every step."}}),
        NP("alicia", "Talk to Alicia", {{"Alicia", "It rained! It was so wet!"}}),
        NP("tansaouti", "Talk to Adam Tansaouti", {{"Adam Tansaouti", "Carry me to the roof, cousin."}, {"Amir", "There's an elevator."}, {"Adam Tansaouti", "Carry me to the elevator."}}),
        NP("jilali", "Talk to Jilali", {{"Jilali", "My real eleventh birthday is coming. A real one!"}}),
        NP("amyas", "Talk to Amyas", {{"Amyas", "Real ice cream. I checked. Here."}, {"Amir", "...Thanks."}})});
    ST(SC_LOT, K_CARD, "", {}, {}, "AND LIFE CONTINUES", "Rooftop Rules - complete");
}

// ================================================================ world
struct Box2 { float x0, z0, x1, z1; };
static std::vector<Box2> WALLS;
static std::vector<Person> CAST;
static Mesh WORLD, DYN_PROPS[16], mWindowsA, mStreak, mDrone, mBall, mChunk, mDisc, mArrow;
static float BX0, BX1, BZ0, BZ1;

static int curStep = 0, curScene = -1;
static float px, pz, yaw, pitch, bobT, tm, stepT, shake, holdT, speedT, flashT, spotT, cardT, fadeIn;
static std::vector<Line> Q; static float typeT = 0;
static bool carryA = false, carryT = false, paused = false, quitReq = false, invertY = false;
static int pauseSel = 0, sens = 1;
static V3 checkpoint;

static void block(float x0, float z0, float x1, float z1) { WALLS.push_back({x0, z0, x1, z1}); }
static void solid(Tris& o, float x, float y, float z, float w, float h, float d, Col c) { box(o, x, y, z, w, h, d, c); block(x - w / 2, z - d / 2, x + w / 2, z + d / 2); }

// an apartment block with windows on all sides
static void tower(Tris& o, float x, float z, float w, float h, float d, Col c, int seed) {
    box(o, x, h / 2, z, w, h, d, c);
    box(o, x, h + .15f, z, w + .3f, .3f, d + .3f, shade(c, .75f));
    Col gl = C(60, 80, 110), lit = C(255, 214, 130, 40);
    for (float y = 2; y < h - 1; y += 2.6f) {
        for (float u = -w / 2 + 1.4f; u < w / 2 - .8f; u += 2.6f) for (int s = -1; s <= 1; s += 2) {
            Col g2 = ((int)(u * 7 + y * 13 + seed + s) % 9 == 0) ? lit : gl;
            box(o, x + u, y, z + s * (d / 2 + .02f), 1.0f, 1.3f, .06f, g2); box(o, x + u, y - .75f, z + s * (d / 2 + .1f), 1.25f, .12f, .2f, WHITE);
        }
        for (float u = -d / 2 + 1.4f; u < d / 2 - .8f; u += 2.6f) for (int s = -1; s <= 1; s += 2)
            box(o, x + s * (w / 2 + .02f), y, z + u, .06f, 1.3f, 1.0f, gl);
    }
}
static void palm(Tris& o, float x, float z) {
    cyl(o, x, 1.8f, z, .35f, 3.6f, .35f, C(130, 95, 60));
    for (int i = 0; i < 7; i++) add(o, P_SPH, T(x, 3.6f, z) * RY(i * .9f) * RZ(-.35f) * T(.9f, 0, 0) * S(1.9f, .14f, .5f), C(60, 140, 70));
}
static void lamp(Tris& o, float x, float z, bool on) { cyl(o, x, 1.6f, z, .12f, 3.2f, .12f, C(50, 55, 65)); ball(o, x, 3.3f, z, .38f, .38f, .38f, on ? C(255, 225, 150, 0) : C(200, 200, 205)); }

static int lotStage() {   // how far the rebuild is: 0 empty .. 5 finished
    int n = 0;
    for (int i = STEP_M1; i < curStep && i < (int)STEPS.size(); i++) if (STEPS[i].scene == SC_LOT && STEPS[i].kind != K_CARD) n++;
    return n;
}

static void sign14(Tris& o, float x, float y, float z, float s) {   // "14" facing +Z
    box(o, x - .75f * s, y, z, .28f * s, 1.6f * s, .08f, ORANGE); add(o, P_CUBE, T(x - .98f * s, y + .55f * s, z) * RZ(.75f) * S(.55f * s, .24f * s, .08f), ORANGE);
    box(o, x + .75f * s, y, z, .28f * s, 1.6f * s, .09f, ORANGE); box(o, x + .45f * s, y - .25f * s, z, 1.3f * s, .26f * s, .08f, ORANGE);
    add(o, P_CUBE, T(x + .27f * s, y + .28f * s, z) * RZ(-.66f) * S(.24f * s, 1.3f * s, .07f), ORANGE);
}
static void newBuilding(Tris& o, int stage) {
    int doneT = 0; if (curStep < (int)STEPS.size() && STEPS[curStep].kind != K_CARD) for (auto& t : STEPS[curStep].t) if (t.done) doneT++;
    Col wall = C(225, 215, 198), orange = ORANGE;
    if (stage >= 1) {
        int foot = stage >= 2 ? 8 : doneT;
        for (int i = 0; i < foot; i++) { const float fx[8] = {-10, 0, 10, 10, 10, 0, -10, -10}, fz[8] = {-10, -10, -10, 0, 10, 10, 10, 0}; box(o, fx[i], .06f, fz[i], 3, .12f, 3, C(150, 150, 155)); }
    }
    if (stage < 2) return;
    // double-nested ring: outer block, inner recessed block, stepped notch on the east side
    float H = stage >= 3 ? 11.0f : 1.2f + (stage == 2 ? (doneT / 2) * 1.6f : 0);
    Col c = stage >= 5 ? C(245, 236, 220) : (stage >= 3 ? wall : C(170, 160, 150));
    struct B { float x, z, w, d; };
    const B outer[] = {{0, -18, 36, 5}, {-15.5f, 0, 5, 31}, {15.5f, -9, 5, 13}, {12.5f, -1, 5, 4}, {15.5f, 9, 5, 13}, {-10, 18, 16, 5}, {10, 18, 16, 5}};
    for (auto& b : outer) {
        box(o, b.x, H / 2, b.z, b.w, H, b.d, c);
        if (stage >= 3) for (float y = 2.6f; y <= H; y += 2.8f) box(o, b.x, y, b.z, b.w + .25f, .18f, b.d + .25f, stage >= 5 ? orange : C(200, 190, 175));
        if (stage >= 4) for (float y = 1.4f; y < H - 1; y += 2.8f) {
            bool wide = b.w > b.d;
            for (float u = -(wide ? b.w : b.d) / 2 + 1.5f; u < (wide ? b.w : b.d) / 2 - 1; u += 2.8f) for (int s = -1; s <= 1; s += 2)
                box(o, b.x + (wide ? u : s * (b.w / 2 + .03f)), y, b.z + (wide ? s * (b.d / 2 + .03f) : u), wide ? 1.5f : .08f, 1.3f, wide ? .08f : 1.5f, C(130, 200, 235, 120));
        }
        if (stage >= 4) { box(o, b.x, H + .2f, b.z, b.w * .8f, .3f, b.d * .7f, C(90, 150, 80)); for (int i = 0; i < 4; i++) ball(o, b.x - b.w * .3f + i * b.w * .2f, H + .6f, b.z, .9f, .8f, .9f, C(70, 140, 75)); }
    }
    for (int i = -1; i <= 1; i += 2) { box(o, i * 6.f, H * .3f, -14.6f, 7, H * .6f, 1.8f, shade(c, .9f)); }
    if (stage >= 4) {
        box(o, -18.6f, H * .65f, 0, 1.2f, H * 1.3f, 2.4f, C(120, 200, 230, 140));
        for (int i = 0; i < 5; i++) add(o, P_CUBE, T(8 + i * 2.0f, H + .9f, -18) * RX(.5f) * S(1.7f, .08f, 1.4f), C(40, 70, 130));
    }
    if (stage >= 5) {
        box(o, 0, H + 1.6f, 18, 7, 2.6f, .5f, C(20, 18, 14));
        sign14(o, 0, H + 1.6f, 18.3f, 1.3f);
        for (int i = 0; i < 9; i++) ball(o, -16 + i * 4.f, 3.4f, 21, .3f, .4f, .3f, i % 2 ? C(255, 190, 90, 0) : C(255, 120, 120, 0));
    }
}

static void setEnv(float tr, float tg, float tb, float hr, float hg, float hb, float sun, float amb, float fogD) {
    ENV.top[0] = tr; ENV.top[1] = tg; ENV.top[2] = tb; ENV.hor[0] = hr; ENV.hor[1] = hg; ENV.hor[2] = hb;
    ENV.fog[0] = hr; ENV.fog[1] = hg; ENV.fog[2] = hb; ENV.fogD = fogD;
    ENV.sunC[0] = sun; ENV.sunC[1] = sun * .94f; ENV.sunC[2] = sun * .84f; ENV.amb[0] = amb * .93f; ENV.amb[1] = amb * .96f; ENV.amb[2] = amb * 1.08f;
    ENV.sun = v3(.45f, .8f, .4f); ENV.stars = 0; ENV.grid = 0;
}
static void envFor() {
    switch (curScene) {
        case SC_ROOF: if (curStep < STEP_GOV) setEnv(.25f, .52f, .92f, .97f, .78f, .60f, .55f, .58f, .006f); else setEnv(.20f, .08f, .12f, .78f, .33f, .22f, .50f, .50f, .011f); break;
        case SC_STREET: setEnv(.04f, .03f, .09f, .30f, .14f, .22f, .32f, .46f, .016f); ENV.grid = .7f; break;
        case SC_METRO: setEnv(.02f, .02f, .03f, .06f, .07f, .09f, .35f, .62f, .018f); break;
        case SC_TRAIN: setEnv(.01f, .01f, .02f, .02f, .02f, .04f, .30f, .68f, .010f); break;
        default: setEnv(.22f, .55f, .95f, .82f, .90f, .98f, .58f, .60f, .0045f); break;
    }
    if (curStep == STEP_CHIPS) { int n = 0; for (auto& t : STEPS[curStep].t) if (t.done) n++; ENV.grid = n / 10.0f; }
}

static void buildScene() {
    Tris o; WALLS.clear();
    int s = curScene;
    if (s == SC_ROOF) {
        BX0 = -14; BX1 = 14; BZ0 = -14; BZ1 = 14;
        box(o, 0, -10.2f, 0, 29, 20, 29, C(150, 130, 120));
        for (int i = -14; i < 14; i += 2) for (int j = -14; j < 14; j += 2) box(o, i + 1.f, .0f, j + 1.f, 1.96f, .04f, 1.96f, ((i + j) / 2) % 2 ? C(160, 150, 140) : C(172, 162, 150));
        for (int i = -1; i <= 1; i += 2) { box(o, i * 14.4f, .5f, 0, .5f, 1.0f, 29.3f, C(200, 185, 170)); box(o, 0, .5f, i * 14.4f, 29.3f, 1.0f, .5f, C(200, 185, 170)); box(o, i * 14.4f, 1.06f, 0, .7f, .12f, 29.5f, ORANGE); box(o, 0, 1.06f, i * 14.4f, 29.5f, .12f, .7f, ORANGE); }
        for (float x : {7.f, 11.f}) { for (int a = -1; a <= 1; a += 2) for (int b = -1; b <= 1; b += 2) cyl(o, x + a * .8f, .6f, -13 + b * .5f, .15f, 1.2f, .15f, C(70, 70, 80)); cyl(o, x, 2.2f, -13, 2.6f, 2.2f, 1.8f, C(90, 130, 190)); add(o, P_DOME, T(x, 3.3f, -13) * S(2.6f, 1.0f, 1.8f), C(110, 150, 210)); block(x - 1.3f, -13.9f, x + 1.3f, -12.4f); }
        solid(o, -8, .45f, -5.5f, 2.4f, .1f, 1.4f, C(150, 100, 60)); for (int a = -1; a <= 1; a += 2) for (int b = -1; b <= 1; b += 2) box(o, -8 + a * 1.0f, .22f, -5.5f + b * .55f, .12f, .44f, .12f, C(110, 70, 45));
        ball(o, -8.4f, .66f, -5.5f, .5f, .3f, .5f, C(230, 190, 120)); cyl(o, -7.6f, .68f, -5.4f, .22f, .36f, .22f, C(220, 80, 70));
        solid(o, -11, .9f, 11, 3, 1.8f, 2.4f, C(180, 165, 150)); box(o, -11, .8f, 9.76f, .9f, 1.6f, .06f, C(90, 60, 45));
        solid(o, 0, 1.4f, -13.6f, 3.2f, 1.6f, .3f, C(30, 26, 20)); sign14(o, 0, 1.4f, -13.4f, .65f);
        cyl(o, 10.6f, 1.6f, 9.6f, .18f, 3.2f, .18f, C(120, 125, 135));
        for (int i = 0; i < 2; i++) { cyl(o, -3.f + i * 6, 1.2f, 12.5f, .1f, 2.4f, .1f, C(120, 120, 130)); }
        box(o, 0, 2.3f, 12.5f, 6, .03f, .03f, WHITE);
        const Col cl[5] = {C(230, 90, 90), C(90, 160, 230), C(240, 220, 120), C(140, 210, 140), C(230, 140, 210)};
        for (int i = 0; i < 5; i++) box(o, -2.2f + i * 1.1f, 1.85f, 12.5f, .8f, .9f, .05f, cl[i]);
        for (int i = 0; i < 6; i++) { float x = -10 + i * 3.6f; rbox(o, x, .25f, 13.6f, 1.2f, .5f, .7f, C(170, 110, 80)); ball(o, x, .75f, 13.6f, .9f, .7f, .7f, C(80, 150, 85)); }
        // the city below
        for (int i = 0; i < 26; i++) { float a = i * 6.283f / 26, r = 46 + (i % 3) * 14; tower(o, cosf(a) * r, sinf(a) * r, 11, 14 + (i * 7) % 12, 11, i % 2 ? C(214, 200, 182) : C(190, 176, 168), i); }
        box(o, 0, -20.5f, 0, 300, 1, 300, C(90, 95, 100));
        // government trucks around the base (seen over the edge)
        if (curStep >= STEP_GOV) for (int i = 0; i < 12; i++) { float a = i * .5236f; add(o, P_ROUND, T(cosf(a) * 24, -19, sinf(a) * 24) * RY(-a) * S(3, 2, 6), C(35, 40, 50)); ball(o, cosf(a) * 24, -17.8f, sinf(a) * 24, .7f, .5f, .7f, C(255, 50, 50, 0)); }
    } else if (s == SC_STREET) {
        BX0 = -9; BX1 = 9; BZ0 = -150; BZ1 = 4;
        box(o, 0, -.5f, -75, 18, 1, 175, C(62, 62, 72));
        for (int i = -1; i <= 1; i += 2) box(o, i * 8.f, .06f, -75, 2.4f, .12f, 175, C(120, 115, 112));
        for (int z = 2; z > -150; z -= 6) box(o, 0, .02f, (float)z, .18f, .02f, 2.6f, C(240, 210, 80));
        for (int i = 0; i < 18; i++) for (int sd = -1; sd <= 1; sd += 2) tower(o, sd * 15.f, 4 - i * 9.6f, 10, 8 + ((i * 5 + sd + 7) % 9), 8.4f, (i + sd) % 2 ? C(160, 140, 135) : C(130, 122, 138), i);
        const float bz[6] = {-24, -54, -66, -94, -126, -136}, bx[6] = {4, -4, 3.5f, -3, 3, -4.5f};
        for (int i = 0; i < 6; i++) { solid(o, bx[i], .6f, bz[i], 8, 1.2f, .8f, C(230, 200, 60)); for (int k = -3; k <= 3; k += 2) box(o, bx[i] + k, .6f, bz[i] + .42f, .7f, 1.2f, .05f, C(30, 30, 34)); ball(o, bx[i], 1.4f, bz[i], .3f, .3f, .3f, C(255, 60, 60, 0)); }
        for (int i = 0; i < 40; i++) { float x = ((i * 37) % 17) - 8.f, z = -(float)((i * 53) % 150); add(o, P_CUBE, T(x, .15f, z) * RY(i * 1.3f) * RX(i * .7f) * S(.5f + (i % 3) * .2f, .3f, .6f), C(140, 130, 125)); }
        solid(o, -7.6f, 1.3f, -80, 1.6f, 2.6f, 5, C(60, 110, 170));
        box(o, -3, 1.6f, -149.5f, .6f, 3.2f, .6f, C(60, 70, 90)); box(o, 3, 1.6f, -149.5f, .6f, 3.2f, .6f, C(60, 70, 90)); box(o, 0, 3.4f, -149.5f, 7, .8f, .7f, C(30, 120, 200)); ball(o, 0, 4.4f, -149.5f, 1.2f, 1.2f, .4f, C(90, 200, 255, 0));
        box(o, 0, 1.4f, -152, 5.4f, 2.8f, .2f, C(8, 8, 12));
    } else if (s == SC_METRO) {
        BX0 = -9; BX1 = 2.9f; BZ0 = -20; BZ1 = 8;
        box(o, -3.5f, -.5f, -6, 12, 1, 32, C(150, 150, 160)); box(o, 2.3f, .02f, -6, .35f, .03f, 32, C(250, 210, 60));
        box(o, -10, 2.5f, -6, 1, 5, 32, C(70, 110, 130)); box(o, -9.48f, 1.3f, -6, .06f, .5f, 32, ORANGE);
        box(o, -2, 5.2f, -6, 18, .4f, 32, C(50, 55, 62)); box(o, -2, 2.5f, -22.3f, 18, 5, .5f, C(60, 90, 110)); box(o, -2, 2.5f, 10.3f, 18, 5, .5f, C(60, 90, 110));
        for (int i = 0; i < 5; i++) { float z = 5 - i * 6.0f; solid(o, -5.5f, 2.5f, z, .7f, 5, .7f, C(190, 195, 200)); box(o, -2, 4.95f, z, 7, .08f, .5f, C(235, 245, 255, 0)); rbox(o, -9, .5f, z - 3, .7f, .15f, 2.4f, C(40, 90, 150)); }
        box(o, 4.4f, -1.2f, -6, 4, .4f, 32, C(30, 28, 30)); for (int i = -1; i <= 1; i += 2) box(o, 4.4f + i * .8f, -.95f, -6, .12f, .12f, 32, C(150, 150, 160));
        // the waiting train
        for (int c = 0; c < 2; c++) { float z = 1.5f - c * 15; box(o, 4.6f, 1.7f, z, 2.8f, 2.6f, 13, C(225, 228, 235)); box(o, 3.19f, 1.1f, z, .04f, .35f, 13, ORANGE);
            for (int w = 0; w < 6; w++) box(o, 3.18f, 2.1f, z - 5.2f + w * 2.1f, .05f, .95f, 1.4f, C(255, 235, 190, 30)); }
        box(o, 3.14f, 1.45f, -6, .06f, 2.3f, 1.8f, C(255, 225, 160, 0));
        box(o, -9.45f, 3.3f, -6, .08f, .9f, 6, C(15, 40, 90));
    } else if (s == SC_TRAIN) {
        BX0 = -1.25f; BX1 = 1.25f; BZ0 = -37; BZ1 = 9;
        box(o, 0, -.15f, -15, 3.6f, .3f, 50, C(70, 75, 95));
        for (int z = 8; z > -32; z -= 1) box(o, 0, .005f, (float)z, .9f, .01f, .5f, C(95, 100, 120));
        box(o, 0, 2.9f, -15, 3.6f, .2f, 50, C(215, 220, 230));
        for (int i = -1; i <= 1; i += 2) {
            box(o, i * 1.75f, .55f, -15, .18f, 1.1f, 50, C(200, 205, 218)); box(o, i * 1.75f, 2.55f, -15, .18f, .6f, 50, C(200, 205, 218)); box(o, i * 1.65f, 1.08f, -15, .05f, .08f, 50, ORANGE);
            for (int z = 9; z >= -39; z -= 3) box(o, i * 1.75f, 1.65f, (float)z, .2f, 1.3f, .5f, C(200, 205, 218));
        }
        for (int c = 0; c < 4; c++) {
            float z0 = 6 - c * 10.0f;
            box(o, 0, 2.77f, z0 - 3, .5f, .05f, 4.5f, C(250, 250, 255, 0));
            for (int i = -1; i <= 1; i += 2) {
                for (int k = 0; k < 4; k++) { float z = z0 - k * 1.3f; rbox(o, i * 1.38f, .42f, z, .5f, .16f, 1.15f, C(40, 90, 170)); rbox(o, i * 1.6f, .82f, z, .14f, .65f, 1.15f, C(40, 90, 170)); }
                cyl(o, i * .72f, 1.4f, z0 - 5.4f, .06f, 2.8f, .06f, C(240, 200, 70));
            }
            if (c < 3) for (int i = -1; i <= 1; i += 2) solid(o, i * 1.3f, 1.4f, z0 - 7, .9f, 2.8f, .25f, C(170, 175, 190));
        }
        // the cab
        for (int i = -1; i <= 1; i += 2) solid(o, i * 1.25f, 1.4f, -33.5f, 1.0f, 2.8f, .2f, C(120, 125, 145));
        add(o, P_CUBE, T(0, .95f, -37.4f) * RX(.35f) * S(3.2f, .25f, 1.1f), C(45, 50, 65)); box(o, 0, .45f, -37.8f, 3.2f, .9f, .6f, C(60, 65, 80));
        for (int i = 0; i < 14; i++) ball(o, -1.3f + i * .2f, 1.12f, -37.3f, .09f, .06f, .09f, i % 3 == 0 ? C(255, 80, 80, 0) : (i % 3 == 1 ? C(80, 255, 140, 0) : C(255, 210, 80, 0)));
        rbox(o, 0, .55f, -35.4f, .8f, .18f, .7f, C(30, 30, 40)); rbox(o, 0, 1.05f, -35.1f, .8f, .95f, .16f, C(30, 30, 40)); cyl(o, 0, .25f, -35.4f, .14f, .5f, .14f, C(90, 90, 100));
        for (int i = -1; i <= 1; i += 2) box(o, i * 1.65f, 1.9f, -38.4f, .3f, 1.8f, .2f, C(45, 50, 65));
    } else if (s == SC_DZ) {
        BX0 = -13; BX1 = -2.2f; BZ0 = -28; BZ1 = 8;
        box(o, -10, -.5f, -10, 16, 1, 44, C(200, 190, 170)); box(o, -2.2f, .02f, -10, .35f, .03f, 44, C(250, 210, 60));
        box(o, 1.6f, -1.1f, -10, 7, .4f, 50, C(120, 110, 95)); for (int i = -1; i <= 1; i += 2) box(o, .6f + i * .75f, -.8f, -10, .12f, .14f, 50, C(120, 120, 130));
        for (int z = 14; z > -34; z -= 1) box(o, .6f, -.88f, (float)z, 2.4f, .06f, .35f, C(90, 65, 45));
        for (int c = 0; c < 2; c++) { float z = 3 - c * 14; box(o, .6f, 1.7f, z, 2.8f, 2.6f, 12.5f, C(235, 238, 242)); box(o, -.82f, 1.0f, z, .04f, .4f, 12.5f, C(30, 130, 80)); for (int w = 0; w < 5; w++) box(o, -.82f, 2.1f, z - 4.6f + w * 2.3f, .05f, .9f, 1.5f, C(90, 130, 170)); }
        for (int i = 0; i < 4; i++) { float z = 2 - i * 8.0f; solid(o, -8, 1.7f, z, .3f, 3.4f, .3f, C(70, 90, 80)); box(o, -6, 3.5f, z, 7, .18f, 4.5f, C(40, 130, 90)); rbox(o, -10.5f, .45f, z - 3, .7f, .14f, 2.2f, C(150, 100, 60)); }
        box(o, -12.6f, 2.6f, -10, .12f, 1.3f, 12, C(20, 90, 60));
        for (int i = 0; i < 7; i++) palm(o, -14.5f, 9 - i * 6.5f);
        for (int i = 0; i < 7; i++) { tower(o, -27, 14 - i * 11.f, 9, 13 + (i % 3) * 3, 8.5f, i % 2 ? C(238, 225, 200) : C(228, 205, 180), i); tower(o, 17, 14 - i * 11.f, 9, 11 + (i % 2) * 4, 8.5f, C(236, 232, 220), i + 3); }
        box(o, 0, -1.6f, -10, 200, .5f, 200, C(180, 165, 130));
    } else {
        BX0 = -28; BX1 = 28; BZ0 = -28; BZ1 = 44;
        box(o, 0, -.5f, 0, 160, 1, 160, C(196, 170, 135));
        box(o, 0, .02f, 34, 8, .03f, 30, C(95, 95, 102)); box(o, 0, .02f, 27, 60, .04f, 7, C(95, 95, 102));
        for (int z = 46; z > 30; z -= 4) box(o, 0, .045f, (float)z, .2f, .02f, 1.8f, C(245, 245, 245));
        const int nums[8] = {2, 5, 8, 10, 11, 18, 20, 3};
        const float tx[8] = {-38, -38, 38, 38, -18, 18, -38, 38}, tz[8] = {-20, 8, -20, 8, -42, -42, 36, 36};
        for (int i = 0; i < 8; i++) { tower(o, tx[i], tz[i], 14, 12 + i % 3 * 2, 12, i % 2 ? C(236, 222, 198) : C(228, 208, 186), i); block(tx[i] - 7, tz[i] - 6, tx[i] + 7, tz[i] + 6); box(o, tx[i] * .8f, 2, tz[i] + 4, 1.6f, .9f, .12f, C(30, 70, 150)); for (int k = 0; k < nums[i] && k < 20; k++) box(o, tx[i] * .8f - .6f + (k % 10) * .13f, 2.15f - (k / 10) * .3f, tz[i] + 4.08f, .07f, .22f, .03f, WHITE); }
        for (int i = 0; i < 6; i++) { palm(o, -7.f, 27.f + i * 3); palm(o, 7.f, 27.f + i * 3); }
        for (int i = -1; i <= 1; i += 2) lamp(o, i * 5.f, 23, false);
        int stage = lotStage();
        newBuilding(o, stage);
        if (stage >= 3) { block(-18, -20.5f, 18, -15.5f); block(-18, -15.5f, -13.6f, 15.5f); block(13.6f, -15.5f, 18, -2.5f); block(13.6f, 2.5f, 18, 15.5f); block(-18, 15.5f, -2, 20.5f); block(2, 15.5f, 18, 20.5f); }
        if (stage == 0) for (int i = 0; i < 60; i++) { float x = ((i * 41) % 31) - 15.f, z = ((i * 29) % 29) - 14.f; add(o, P_CUBE, T(x, .08f, z) * RY(i * 1.7f) * RZ(i * .4f) * S(.3f + (i % 4) * .15f, .15f, .4f), C(150, 135, 120)); }
        if (stage == 2 && curStep < STEP_END) for (int i = 0; i < 6; i++) box(o, 15, .2f, -4 + i * 1.8f, 1.1f, .4f, 1.1f, C(140, 100, 60));
    }
    freeMesh(WORLD); WORLD = upload(o);
}

static void buildProps() {
    auto mk = [](int id, Tris& o) { DYN_PROPS[id] = upload(o); o.clear(); };
    Tris o;
    Col wd = C(170, 115, 70);
    rbox(o, 0, .45f, 0, .55f, .1f, .55f, wd); rbox(o, 0, .82f, -.24f, .55f, .55f, .08f, wd); for (int a = -1; a <= 1; a += 2) for (int b = -1; b <= 1; b += 2) box(o, a * .22f, .2f, b * .22f, .07f, .42f, .07f, wd); mk(PR_CHAIR, o);
    add(o, P_DOME, T(0, .9f, 0) * RX(2.2f) * S(1.3f, .6f, 1.3f), C(225, 228, 235)); cyl(o, 0, .45f, 0, .12f, .9f, .12f, C(90, 95, 105)); ball(o, 0, 1.0f, .35f, .14f, .14f, .14f, C(255, 80, 60, 0)); mk(PR_DISH, o);
    rbox(o, 0, .3f, 0, .65f, .55f, .65f, C(200, 140, 70)); box(o, 0, .3f, 0, .67f, .1f, .67f, C(240, 220, 150)); mk(PR_CRATE, o);
    rbox(o, 0, 1.1f, 0, 1.1f, 2.2f, .14f, C(140, 90, 60)); ball(o, .38f, 1.05f, .1f, .12f, .12f, .12f, C(250, 210, 90)); mk(PR_DOOR, o);
    rbox(o, 0, .7f, 0, .5f, .7f, .25f, C(70, 80, 100)); box(o, 0, .35f, 0, .12f, .7f, .12f, C(50, 55, 65)); add(o, P_CYL, T(0, .85f, .16f) * RX(-.6f) * S(.06f, .3f, .06f), C(230, 70, 60)); ball(o, .15f, .95f, .13f, .1f, .1f, .06f, C(90, 255, 140, 0)); mk(PR_SWITCH, o);
    for (int i = 0; i < 9; i++) add(o, P_ROUND, T(cosf(i * 2.4f) * (i % 3) * .35f, .2f + (i % 2) * .2f, sinf(i * 2.4f) * (i % 3) * .35f) * RY((float)i) * RZ(i * .5f) * S(.7f, .45f, .55f), i % 2 ? C(160, 140, 125) : C(130, 118, 110)); mk(PR_RUBBLE, o);
    for (int i = 0; i < 24; i++) { float a = i * .2618f; ball(o, cosf(a) * .8f, .08f, sinf(a) * .8f, .14f, .08f, .14f, C(255, 200, 60, 0)); } mk(PR_RING, o);
    for (int i = 0; i < 16; i++) { float a = i * .3927f; ball(o, cosf(a) * .4f, .06f, sinf(a) * .4f, .1f, .06f, .1f, C(90, 220, 255, 0)); } mk(PR_SEAT, o);
    cyl(o, 0, .6f, 0, .12f, 1.2f, .12f, C(120, 125, 135)); for (int i = 0; i < 16; i++) { float a = i * .3927f; ball(o, cosf(a) * .32f, 1.2f + sinf(a) * .32f, 0, .1f, .1f, .1f, C(220, 60, 60)); } mk(PR_TANK, o);
    add(o, P_TAPER, T(0, .28f, 0) * RX(3.14159f) * S(.55f, .55f, .55f), C(190, 195, 205)); cyl(o, 0, .56f, 0, .5f, .04f, .5f, ORANGE); box(o, .35f, .75f, 0, .05f, .6f, .05f, C(120, 80, 50)); mk(PR_PAINT, o);
    box(o, 0, .06f, 0, 1.6f, .12f, 1.6f, C(130, 130, 138)); for (int a = -1; a <= 1; a += 2) cyl(o, a * .4f, .4f, 0, .07f, .7f, .07f, C(160, 80, 60)); mk(PR_FOOT, o);
    for (int y = 0; y < 3; y++) for (int i = 0; i < 2; i++) rbox(o, -.25f + i * .5f, .15f + y * .27f, 0, .48f, .26f, .7f, C(190, 120, 90)); mk(PR_BLOCK, o);
    Tris d; rbox(d, 0, 0, 0, 1.6f, .4f, 1.6f, C(35, 40, 55)); for (int a = -1; a <= 1; a += 2) for (int b = -1; b <= 1; b += 2) cyl(d, a * .9f, .15f, b * .9f, .9f, .05f, .9f, C(90, 95, 110)); ball(d, 0, -.25f, 0, .4f, .3f, .4f, C(255, 50, 50, 0)); mDrone = upload(d);
    Tris w; ball(w, 0, 0, 0, 3, 3, 3, C(45, 45, 52)); cyl(w, 0, 8, 0, .15f, 14, .15f, C(30, 30, 34)); mBall = upload(w);
    Tris ch; box(ch, 0, 0, 0, 1, 1, 1, C(165, 150, 138)); mChunk = upload(ch);
    Tris st; box(st, 0, 0, 0, .06f, .06f, 3, C(190, 225, 255, 0)); mStreak = upload(st);
    Tris ds; for (int i = 0; i < 36; i++) { float a = i * .1745f; ball(ds, cosf(a) * 2.4f, 0, sinf(a) * 2.4f, .3f, .05f, .3f, C(255, 250, 200, 0)); } for (int i = 0; i < 18; i++) { float a = i * .349f; ball(ds, cosf(a) * 1.2f, 0, sinf(a) * 1.2f, .5f, .03f, .5f, C(255, 250, 200, 60)); } mDisc = upload(ds);
    Tris ar; add(ar, P_CONE, T(0, 0, 0) * RX(3.14159f) * S(.32f, .42f, .32f), C(255, 200, 60, 0)); mArrow = upload(ar);
}

// ---------------------------------------------------------------- cast (scale follows age; 1.0 = twelve years old)
static const char* CAST_KEYS[] = {"dalia", "gabriel", "amine", "alicia", "tansaouti", "amyas", "raceem", "adam_t", "jilali"};
static const float CAST_SCALE[] = {.99f, 1.0f, 1.04f, .75f, .80f, 1.20f, 1.0f, 1.18f, .92f};
static const int CAST_N = 9;

static Person* who(const std::string& key) { for (auto& p : CAST) if (p.key == key) return &p; return nullptr; }

static void buildCast() {
    for (int i = 0; i < CAST_N; i++) {
        CharDef* c = charBy(CAST_KEYS[i]); if (!c) continue;
        Person p; buildPerson(p, c->key, c->name, c->look, CAST_SCALE[i]); CAST.push_back(p);
    }
}
static void place(const std::string& k, float x, float z, float y = 0, float yw = 0, bool sit = false) {
    Person* p = who(k); if (!p) return; p->x = p->tx = x; p->z = p->tz = z; p->y = y; p->yaw = yw; p->sit = sit; p->visible = true; p->moving = false; p->amp = 0;
}
static void placeCast() {
    int s = curScene;
    for (auto& p : CAST) { p.visible = false; p.cheer = false; p.chip = false; }
    if (s == SC_ROOF) {
        place("dalia", -6.2f, -5.5f); place("gabriel", -4.5f, -2); place("amine", 4, -7); place("alicia", 1, 6); place("tansaouti", -2, 7); place("amyas", -10, 3); place("raceem", 8, 6); place("adam_t", 6, -2); place("jilali", -5, 7);
        if (curStep >= STEP_CHIPS) { place("dalia", -3, -1); place("gabriel", -1.6f, -2); place("amine", 1, -2.2f); place("alicia", 3, -1); place("tansaouti", 4, 1); place("amyas", -4, 1.5f); place("raceem", -3, 4); place("adam_t", 3.5f, 4); place("jilali", 0, -3); }
        for (auto& p : CAST) p.chip = curStep >= STEP_CHIPS;
        if (curStep == STEP_CHIPS) for (auto& t : STEPS[curStep].t) if (t.done) { Person* p = who(t.npc); if (p) p->chip = false; }
    } else if (s == SC_STREET) {
        const char* k[8] = {"dalia", "gabriel", "amine", "amyas", "raceem", "adam_t", "alicia", "tansaouti"};
        place("jilali", 2.4f, pz - 4.0f, 0, 3.14f);
        for (int i = 0; i < 8; i++) place(k[i], (i % 3 - 1) * 1.8f, pz - 2.5f - (i / 3) * 1.4f, 0, 3.14f);
        place("alicia", -1.2f, 1.2f); place("tansaouti", 1.2f, 1.2f);
        if (curStep > STEP_PICK) { who("alicia")->visible = false; who("tansaouti")->visible = false; }
    } else if (s == SC_METRO) {
        const char* k[6] = {"dalia", "gabriel", "amine", "amyas", "raceem", "adam_t"};
        for (int i = 0; i < 6; i++) place(k[i], -1.5f - (i % 2) * 1.5f, 2 - i * 1.6f, 0, 1.57f);
        place("jilali", -1.5f, -8, 0, 1.57f);
    } else if (s == SC_TRAIN) {
        const char* k[8] = {"dalia", "gabriel", "amine", "amyas", "raceem", "adam_t", "alicia", "tansaouti"};
        const int side[8] = {-1, -1, 1, 1, -1, 1, -1, -1}; const float zz[8] = {6, 4.7f, 6, 4.7f, 3.4f, 3.4f, 2.1f, .8f};
        for (int i = 0; i < 8; i++) place(k[i], side[i] * 1.15f, zz[i], 0, -side[i] * 1.5708f, true);
        place("jilali", 1.15f, 2.1f, 0, -1.5708f, true);
        bool sat = curStep > STEP_SIT || (curStep == STEP_SIT && STEPS[curStep].t[0].done);
        who("alicia")->visible = who("tansaouti")->visible = sat;
    } else if (s == SC_DZ) {
        const char* k[8] = {"dalia", "gabriel", "amine", "amyas", "raceem", "adam_t", "alicia", "tansaouti"};
        for (int i = 0; i < 8; i++) place(k[i], -3.6f - (i % 3) * 1.5f, 1 - (i / 3) * 1.8f - (i % 3) * .5f, 0, 3.14f);
        place("jilali", -5.5f, -4.6f, 0, 3.14f);
    } else if (s == SC_LOT) {
        const char* k[8] = {"dalia", "gabriel", "amine", "amyas", "raceem", "adam_t", "alicia", "tansaouti"};
        const float x[8] = {-4, -1.5f, 3, 7, -7, 9, -2.5f, 1.5f}, z[8] = {4, 2, 3, -2, -3, 4, 8, 8};
        for (int i = 0; i < 8; i++) place(k[i], x[i], curStep < STEP_M1 ? 27 + (i % 3) * 1.5f : z[i], 0, curStep < STEP_M1 ? 3.14f : 0);
        place("jilali", 5, curStep < STEP_M1 ? 28.f : 9.f, 0, curStep < STEP_M1 ? 3.14f : 0);
    }
}

// ---------------------------------------------------------------- step flow
static std::string savePath() { return std::string(SAVE_DIR) + "rooftop.dat"; }
static void saveStep() { ensureDir(); writeFile(savePath(), "step=" + std::to_string(curStep) + "\ninvert=" + std::to_string(invertY) + "\nsens=" + std::to_string(sens) + "\n"); }

static void spawnFor(int s) {
    pitch = -.05f; yaw = 0;
    switch (s) {
        case SC_ROOF: px = -2; pz = 9; break;
        case SC_STREET: px = 0; pz = 3; break;
        case SC_METRO: px = -2; pz = 6; break;
        case SC_TRAIN: px = 0; pz = curStep > STEP_SIT + 1 ? -31.f : 7; break;
        case SC_DZ: px = -3; pz = 4; break;
        default: px = 0; pz = curStep < STEP_M1 ? 40.f : (curStep >= STEP_END ? 30.f : 22.f); break;
    }
    if (s == SC_TRAIN && curStep > STEP_SIT + 2) pz = -34.6f;
    checkpoint = v3(px, 0, pz);
}

static void enterStep(int i) {
    curStep = i;
    if (curStep >= (int)STEPS.size()) return;
    Step& s = STEPS[curStep];
    for (auto& t : s.t) t.done = false;
    bool newScene = s.scene != curScene;
    curScene = s.scene; stepT = 0; holdT = 0; cardT = 0; speedT = 0; spotT = 0;
    if (newScene) { spawnFor(curScene); fadeIn = 1; }
    if (s.kind == K_THROTTLE) { px = 0; pz = -36.0f; yaw = 0; pitch = -.02f; }
    buildScene(); placeCast(); envFor();
    carryA = carryT = curScene == SC_STREET && curStep > STEP_PICK;
    if (curScene == SC_METRO || (curScene == SC_TRAIN && curStep == STEP_SIT)) carryA = carryT = true;
    if (curScene == SC_METRO) { who("alicia")->visible = false; who("tansaouti")->visible = false; }
    Q = s.intro; typeT = 0;
    saveStep();
}

static void say(const std::vector<Line>& l) { if (l.empty()) return; if (Q.empty()) typeT = 0; Q.insert(Q.end(), l.begin(), l.end()); }

// NPC-bound targets follow their person
static void targetPos(const Target& t, float& x, float& z) {
    x = t.x; z = t.z;
    if (!t.npc.empty()) { Person* p = who(t.npc); if (p) { x = p->x; z = p->z; } }
}
static int activeTarget(const Step& s) {   // nearest open target (or the next one in order)
    int best = -1; float bd = 1e9f;
    for (size_t i = 0; i < s.t.size(); i++) {
        if (s.t[i].done) continue;
        if (s.kind == K_SEQ) return (int)i;
        float x, z; targetPos(s.t[i], x, z); float d = (x - px) * (x - px) + (z - pz) * (z - pz);
        if (d < bd) { bd = d; best = (int)i; }
    }
    return best;
}

static void completeTarget(Step& s, Target& t) {
    t.done = true; holdT = 0;
    say(t.after);
    if (curStep == STEP_CHIPS) { Person* p = who(t.npc); if (p) p->chip = false; envFor(); }
    if (curStep == STEP_PICK) { if (t.npc == "alicia") carryA = true; else carryT = true; who(t.npc)->visible = false; }
    if (curStep == STEP_SIT && !s.t[1].done) { carryA = carryT = false; placeCast(); }
    if (s.scene == SC_LOT && curStep >= STEP_M1 && curStep < STEP_END) buildScene();
}

static float speedOf() { return std::min(1.0f, speedT / 14.0f); }

static void collide(float& x, float& z) {
    const float r = .32f;
    x = std::max(BX0, std::min(BX1, x)); z = std::max(BZ0, std::min(BZ1, z));
    for (auto& w : WALLS) {
        if (x > w.x0 - r && x < w.x1 + r && z > w.z0 - r && z < w.z1 + r) {
            float a = x - (w.x0 - r), b = (w.x1 + r) - x, c = z - (w.z0 - r), d = (w.z1 + r) - z, m = std::min(std::min(a, b), std::min(c, d));
            if (m == a) x = w.x0 - r; else if (m == b) x = w.x1 + r; else if (m == c) z = w.z0 - r; else z = w.z1 + r;
        }
    }
}

// drones over the street: each light sweeps across the road
static void lightPos(int i, float& x, float& z) { const float zz[6] = {-16, -34, -60, -86, -106, -132}; x = sinf(tm * (.55f + i * .06f) + i * 1.9f) * 7.0f; z = zz[i] + cosf(tm * .4f + i) * 2.5f; }

struct Ctl { float mx, my, lx, ly; bool a, aHit, plus, up, down, left, right, b; };

static void update(const Ctl& c, float dt) {
    if (paused) {
        if (c.up) pauseSel = (pauseSel + 4) % 5;
        if (c.down) pauseSel = (pauseSel + 1) % 5;
        if (c.plus) paused = false;
        if (pauseSel == 1 && (c.left || c.right || c.aHit)) sens = (sens + (c.left ? 2 : 1)) % 3;
        else if (pauseSel == 2 && (c.left || c.right || c.aHit)) invertY = !invertY;
        else if (c.aHit) { if (pauseSel == 0) paused = false; else if (pauseSel == 3) { curScene = -1; enterStep(0); paused = false; } else if (pauseSel == 4) quitReq = true; }
        return;
    }
    if (c.plus) { paused = true; pauseSel = 0; return; }
    tm += dt; stepT += dt; typeT += dt * 55; fadeIn = std::max(0.f, fadeIn - dt * .8f); flashT = std::max(0.f, flashT - dt * .28f);
    if (curStep >= (int)STEPS.size()) return;
    Step& s = STEPS[curStep];
    if (s.kind == K_CARD) {
        cardT += dt;
        if (cardT > 3.5f || (cardT > 1.0f && c.aHit)) {
            if (curStep == (int)STEPS.size() - 1) { quitReq = true; curStep = 0; curScene = -1; saveStep(); awardBadge("ch5"); return; }
            enterStep(curStep + 1);
        }
        return;
    }
    // look
    float sp = sens == 0 ? 1.6f : (sens == 1 ? 2.4f : 3.3f);
    yaw -= c.lx * sp * dt; pitch -= c.ly * sp * .7f * dt * (invertY ? -1 : 1);
    pitch = std::max(-1.2f, std::min(1.2f, pitch));
    // walk
    bool seated = curScene == SC_TRAIN && ((curStep == STEP_SIT && s.t[1].done) || s.kind == K_THROTTLE);
    float fx = -sinf(yaw), fz = -cosf(yaw), rx = cosf(yaw), rz = -sinf(yaw);
    float v = (carryA && carryT) ? 4.0f : 4.3f; if (c.b) v *= 1.45f;
    float mx = (fx * -c.my + rx * c.mx), mz = (fz * -c.my + rz * c.mx), ml = sqrtf(mx * mx + mz * mz);
    if (ml > 1) { mx /= ml; mz /= ml; ml = 1; }
    if (!seated) { px += mx * v * dt; pz += mz * v * dt; collide(px, pz); bobT += ml * v * dt * 2.1f; }
    // dialogue
    bool talking = !Q.empty();
    if (talking && c.aHit) {
        if (typeT < (float)Q[0].txt.size()) typeT = 999; else { Q.erase(Q.begin()); typeT = 0; }
    }
    // characters
    for (auto& p : CAST) {
        p.talking = !Q.empty() && Q[0].who == p.name && typeT < Q[0].txt.size();
        if (curScene == SC_STREET && curStep > STEP_PICK && p.visible) {   // friends run with you
            int i = (int)(&p - &CAST[0]); p.tx = std::max(-8.f, std::min(8.f, px + (i % 3 - 1) * 1.7f)); p.tz = pz - 2.4f - (i / 3) * 1.2f; p.speed = 6.2f;
        }
        float dx = p.tx - p.x, dz = p.tz - p.z, d = sqrtf(dx * dx + dz * dz);
        p.moving = d > .15f;
        if (p.moving) { float m = std::min(d, p.speed * dt); p.x += dx / d * m; p.z += dz / d * m; p.walk += m * 4.6f; }
        p.amp += ((p.moving ? 1.f : 0.f) - p.amp) * std::min(1.f, dt * 9);
        // face the direction of travel, or turn toward Amir
        float want = p.yaw, ta = atan2f(px - p.x, pz - p.z);
        if (p.moving) want = atan2f(dx, dz);
        else if (!p.sit && (px - p.x) * (px - p.x) + (pz - p.z) * (pz - p.z) < 30) want = ta;
        float diff = remainderf(want - p.yaw, 6.28318f); p.yaw += diff * std::min(1.f, dt * 6);
        float hw = remainderf(ta - p.yaw, 6.28318f); if (fabsf(hw) > 1.3f) hw = 0; p.headYaw += (std::max(-.8f, std::min(.8f, hw)) - p.headYaw) * std::min(1.f, dt * 5);
    }
    shake = 0;
    if (curScene == SC_ROOF && curStep >= STEP_GOV) shake = (fmodf(tm, 2.6f) < .5f) ? .035f : .006f;
    if (curScene == SC_STREET) shake = .008f;
    // searchlights
    if (curScene == SC_STREET && curStep > STEP_PICK) {
        bool lit = false;
        for (int i = 0; i < 6; i++) { float x, z; lightPos(i, x, z); if ((px - x) * (px - x) + (pz - z) * (pz - z) < 2.3f * 2.3f) lit = true; }
        spotT = lit ? spotT + dt : std::max(0.f, spotT - dt * 2);
        if (spotT > .8f) { px = checkpoint.x; pz = checkpoint.z; spotT = 0; fadeIn = .8f; say({{"Gabriel", "It saw you! Back to cover. Wait for the light to pass."}}); for (auto& p : CAST) { p.x = px; p.z = pz - 3; } }
    }
    if (s.kind == K_CINE) {
        if (Q.empty()) enterStep(curStep + 1);
        return;
    }
    if (s.kind == K_THROTTLE) {
        if (!talking) { if (c.a) speedT += dt; else speedT = std::max(0.f, speedT - dt * .6f); }
        shake = speedOf() * .02f;
        if (speedOf() >= 1.0f) { flashT = 1.6f; curScene = -1; enterStep(curStep + 1); }
        return;
    }
    int ai = activeTarget(s);
    if (ai >= 0 && !talking) {
        Target& t = s.t[ai];
        float x, z; targetPos(t, x, z);
        float d = sqrtf((x - px) * (x - px) + (z - pz) * (z - pz));
        if (t.hold < 0) { if (d < 1.6f) { checkpoint = v3(x, 0, z); completeTarget(s, t); } }
        else if (d < 2.4f) {
            if (t.hold == 0) { if (c.aHit) completeTarget(s, t); }
            else if (c.a) { holdT += dt; if (holdT >= t.hold) completeTarget(s, t); }
            else holdT = 0;
        } else holdT = 0;
    }
    bool all = true; for (auto& t : s.t) if (!t.done) all = false;
    if (all && Q.empty()) enterStep(curStep + 1);
}

// ---------------------------------------------------------------- drawing
static void wrapText(const std::string& s, size_t shown, float x, float y, float sc, float maxW) {
    size_t perLine = (size_t)(maxW / (10 * sc)); std::string line; float yy = y; size_t used = 0, i = 0;
    auto flush = [&]() { if (used >= shown) return; std::string part = line.substr(0, std::min(line.size(), shown - used)); gtext(part, x, yy, sc, WHITE); used += line.size() + 1; yy += 34 * sc * .72f + 6; line.clear(); };
    while (i <= s.size()) {
        size_t j = s.find(' ', i); if (j == std::string::npos) j = s.size();
        std::string w = s.substr(i, j - i);
        if (!line.empty() && line.size() + w.size() + 1 > perLine) flush();
        line += (line.empty() ? "" : " ") + w; i = j + 1;
    }
    if (!line.empty()) flush();
}

static void render(int W, int H) {
    glViewport(0, 0, W, H);
    glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    Step* s = curStep < (int)STEPS.size() ? &STEPS[curStep] : nullptr;
    bool card = s && s->kind == K_CARD;
    float fov = 1.12f + (s && s->kind == K_THROTTLE ? speedOf() * .5f : 0), asp = (float)W / H;
    bool seated = curScene == SC_TRAIN && s && ((curStep == STEP_SIT && s->t[1].done) || s->kind == K_THROTTLE);
    float eyeH = seated ? 1.2f : 1.52f;
    float sx = sinf(tm * 47) * shake, sy = cosf(tm * 39) * shake;
    V3 eye = v3(px + sx, eyeH + sinf(bobT) * .032f + sy, pz);
    V3 f = v3(-sinf(yaw) * cosf(pitch), sinf(pitch), -cosf(yaw) * cosf(pitch));
    V3 r = v3(cosf(yaw), 0, -sinf(yaw)), u = cross(r, f);
    M4 view = ident();
    view.m[0] = r.x; view.m[4] = r.y; view.m[8] = r.z; view.m[1] = u.x; view.m[5] = u.y; view.m[9] = u.z; view.m[2] = -f.x; view.m[6] = -f.y; view.m[10] = -f.z;
    M4 proj = persp(fov, asp, .07f, 400);
    VP = proj * view * T(-eye.x, -eye.y, -eye.z); EYE = eye;
    if (!card) {
        sky(f, r, u, tanf(fov / 2), asp, tm);
        beginLit();
        draw(WORLD, ident());
        bool gov = curScene == SC_ROOF && curStep >= STEP_GOV;
        if (gov) {
            for (int i = 0; i < 6; i++) { float a = tm * .35f + i * 1.047f; draw(mDrone, T(cosf(a) * 17, 6 + sinf(tm * 2 + i), sinf(a) * 17) * RY(-a), true); }
            for (int i = 0; i < 2; i++) { float sw = sinf(tm * 1.2f + i * 2.4f); draw(mBall, T(i ? 19.f : -19.f, -1.5f, i ? -6.f : 7.f) * T(0, 15, 0) * RZ(sw * .45f) * T(0, -15, 0), true); }
            for (int i = 0; i < 70; i++) {
                float t = fmodf(tm * (.3f + (i % 5) * .06f) + i * .137f, 1.f), a = i * 2.4f, rad = 14.5f + (i % 7);
                draw(mChunk, T(cosf(a) * rad, 3 - t * t * 24, sinf(a) * rad) * RY(tm * 2 + i) * RX(tm * 3 + i) * S(.25f + (i % 4) * .2f, .2f + (i % 3) * .2f, .3f));
            }
        }
        if (curScene == SC_STREET) {
            for (int i = 0; i < 6; i++) { float x, z; lightPos(i, x, z); draw(mDisc, T(x, .12f, z)); draw(mDrone, T(x, 7 + sinf(tm * 3 + i) * .3f, z) * RY(tm), true); }
            // the 14 falling behind you
            float fall = std::min(14.f, std::max(0.f, -pz + 10) * .14f);
            draw(mChunk, T(0, 13 - fall, 26) * RZ(fall * .02f) * S(16, 26, 8));
            for (int y = 0; y < 8; y++) for (int x = -3; x <= 3; x++) draw(mChunk, T(x * 2.f, 2 + y * 3.f - fall, 21.9f) * S(1, 1.4f, .1f));
            for (int i = 0; i < 40; i++) { float t = fmodf(tm * .4f + i * .071f, 1.f); draw(mChunk, T(((i * 13) % 17) - 8.f, 16 - t * t * 16, pz - 8 - (i * 7) % 30 + 14) * RX(tm * 4 + i) * RZ(tm * 3) * S(.18f, .18f, .18f)); }
        }
        if (curScene == SC_TRAIN) {
            float spd = s && s->kind == K_THROTTLE ? speedOf() : 0;
            if (spd > 0) for (int i = 0; i < 150; i++) {
                float a = i * 2.39996f, rad = 3.2f + (i % 9) * .5f;
                float z = -85 + fmodf(i * 11.3f + speedT * speedT * 6 + speedT * 20, 100.f);
                float x = cosf(a) * rad, y = 1.5f + sinf(a) * rad; if (fabsf(x) < 2 && y > -.5f && y < 3.2f && z > -39) x = x < 0 ? -2.6f : 2.6f;
                draw(mStreak, T(x, y, z) * S(1 + spd, 1 + spd, 1 + spd * spd * 6));
            }
        }
        for (auto& p : CAST) drawPersonW(p, tm);
        if (s && !card && s->kind != K_CINE && s->kind != K_THROTTLE) {
            int ai = activeTarget(*s);
            for (size_t i = 0; i < s->t.size(); i++) {
                Target& t = s->t[i]; float x, z; targetPos(t, x, z);
                bool cur = (int)i == ai;
                if (s->kind == K_SEQ && !cur) continue;
                if (t.done) {   // things that stay once placed
                    if (t.prop == PR_CHAIR || t.prop == PR_DOOR) draw(DYN_PROPS[t.prop], T(x, 0, z), true);
                    continue;
                }
                if (t.prop == PR_CHIP || t.prop == PR_NONE) {
                    Person* p = who(t.npc); if (p && p->visible) draw(mArrow, T(x, p->y + 1.75f * p->scale + .3f + sinf(tm * 4) * .06f, z) * RY(tm * 2) * S(.55f, .55f, .55f));
                    continue;
                }
                if (t.prop == PR_CHAIR) draw(DYN_PROPS[PR_RING], T(x, .02f, z) * S(.6f, 1, .6f));
                draw(DYN_PROPS[t.prop], T(x, 0, z), t.prop != PR_RING && t.prop != PR_SEAT);
                if (cur) draw(mArrow, T(x, 2.35f + sinf(tm * 4) * .1f, z) * RY(tm * 2) * S(1.3f, 1.3f, 1.3f));
            }
        }
        // the two you carry, held in your arms
        if ((carryA || carryT) && !seated) {
            glClear(GL_DEPTH_BUFFER_BIT);
            M4 camM = T(eye.x, eye.y, eye.z) * RY(yaw) * RX(pitch * .35f);
            VP = proj * view * T(-eye.x, -eye.y, -eye.z); beginLit();
            float jog = sinf(bobT) * .025f;
            for (int k = 0; k < 2; k++) {
                if (k == 0 ? !carryA : !carryT) continue;
                Person* p = who(k == 0 ? "alicia" : "tansaouti"); if (!p) continue;
                float side = k == 0 ? -1.f : 1.f;
                Person q = *p; q.sit = false; q.amp = 0; q.headYaw = side * .35f; q.talking = !Q.empty() && Q[0].who == p->name;
                drawPersonAt(q, camM * T(side * .84f, -1.38f + jog * side, -1.02f) * RY(-side * .45f), tm, true);
            }
        }
    }

    // ---------- HUD ----------
    UI.clear();
    if (card) {
        float a = std::min(1.f, cardT * 1.5f);
        quad(0, 0, 1280, 720, C(10, 8, 0));
        quad(440, 372, 400 * a, 4, ORANGE);
        gtext(s->card, 640, 290, s->card.size() > 16 ? 3.6f : 4.6f, C(249, 115, 22, (int)(255 * a)), 1);
        gtext(s->sub, 640, 400, 1.8f, C(255, 255, 255, (int)(230 * a)), 1);
        if (cardT > 1) gtext("A  continue", 1240, 680, 1.1f, C(255, 255, 255, 140), 2);
    } else if (s) {
        if (!s->goal.empty()) { quad(20, 18, gtextW(s->goal, 1.35f) + 36, 52, C(10, 8, 0, 190)); quad(20, 18, 6, 52, ORANGE); gtext(s->goal, 40, 23, 1.35f, WHITE); }
        if (s->kind == K_DO || s->kind == K_SEQ) {
            int d = 0; for (auto& t : s->t) if (t.done) d++;
            if (s->t.size() > 1) gtext(std::to_string(d) + " / " + std::to_string(s->t.size()), 40, 78, 1.2f, C(255, 220, 120));
            int ai = activeTarget(*s);
            if (ai >= 0 && Q.empty()) {
                Target& t = s->t[ai]; float x, z; targetPos(t, x, z);
                float dist = sqrtf((x - px) * (x - px) + (z - pz) * (z - pz));
                float ang = remainderf(atan2f(-(x - px), -(z - pz)) - yaw, 6.28318f);
                float cx = 640 - std::max(-1.f, std::min(1.f, ang / 1.1f)) * 560;
                quad(cx - 7, 100, 14, 14, C(255, 200, 60)); gtext(std::to_string((int)dist) + "m", cx, 116, 1.0f, C(255, 230, 160), 1);
                if (dist < 2.4f && t.hold >= 0) {
                    std::string l = (t.hold > 0 ? "Hold A  -  " : "A  -  ") + t.label;
                    float w = gtextW(l, 1.5f) + 40; quad(640 - w / 2, 470, w, 54, C(10, 8, 0, 200)); gtext(l, 640, 474, 1.5f, WHITE, 1);
                    if (holdT > 0) { quad(640 - w / 2, 524, w, 8, C(60, 60, 60, 200)); quad(640 - w / 2, 524, w * std::min(1.f, holdT / t.hold), 8, ORANGE); }
                } else if (t.hold < 0) gtext(t.label, 640, 76, 1.2f, C(255, 255, 255, 210), 1);
            }
        }
        if (s->kind == K_THROTTLE) {
            float v = speedOf();
            quad(340, 480, 600, 26, C(10, 8, 0, 200)); quad(344, 484, 592 * v, 18, C((int)(255 * v), 200, 255));
            char b[64]; snprintf(b, sizeof b, "%d km/s", (int)(powf(v, 3) * 299792)); gtext(b, 640, 430, 2.0f, WHITE, 1);
            if (v > .7f) quad(0, 0, 1280, 720, C(255, 255, 255, (int)((v - .7f) / .3f * 235)));
        }
        if (spotT > 0) { int a = (int)(std::min(1.f, spotT / .8f) * 130); quad(0, 0, 1280, 720, C(255, 40, 40, a)); gtext("SPOTTED!", 640, 300, 3, WHITE, 1); }
        quad(638, 358, 4, 4, C(255, 255, 255, 150));
        if (!Q.empty()) {
            quad(140, 556, 1000, 146, C(10, 8, 0, 215)); quad(140, 556, 1000, 4, ORANGE);
            gtext(Q[0].who, 166, 568, 1.4f, ORANGE);
            wrapText(Q[0].txt, (size_t)typeT, 166, 610, 1.35f, 950);
            gtext("A", 1116, 664, 1.3f, C(255, 255, 255, 170), 2);
        } else gtext("L-stick move   R-stick look   A use   B hurry   + pause", 640, 690, .95f, C(255, 255, 255, 120), 1);
    }
    if (fadeIn > 0) quad(0, 0, 1280, 720, C(0, 0, 0, (int)(255 * std::min(1.f, fadeIn))));
    if (flashT > 0) quad(0, 0, 1280, 720, C(255, 255, 255, (int)(255 * std::min(1.f, flashT))));
    if (paused) {
        quad(0, 0, 1280, 720, C(0, 0, 0, 160));
        gtext("PAUSED", 640, 140, 3.4f, WHITE, 1);
        const char* sn[3] = {"SLOW", "NORMAL", "FAST"};
        std::string it[5] = {"RESUME", std::string("LOOK SPEED: ") + sn[sens], std::string("INVERT Y: ") + (invertY ? "ON" : "OFF"), "RESTART CHAPTER", "QUIT TO TITLE (progress saved)"};
        for (int i = 0; i < 5; i++) { if (i == pauseSel) quad(390, 250 + i * 64, 500, 52, C(249, 115, 22, 220)); gtext(it[i], 640, 254 + i * 64, 1.5f, WHITE, 1); }
    }
    flushUI();
}

// ---------------------------------------------------------------- run
struct TestOpt { int step = -1; std::string shot; float yaw = 0, pitch = -.05f, x = 1e9f, z = 1e9f, wait = 2; int skip = 0; float speed = 0; };

static void run(const TestOpt* test = nullptr) {
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2); SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24); SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1); SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);   // smooth edges
    SDL_Window* win = SDL_CreateWindow("Ilot14", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCR_W, SCR_H, SDL_WINDOW_OPENGL);
    if (!win) { SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 0); SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 0); win = SDL_CreateWindow("Ilot14", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCR_W, SCR_H, SDL_WINDOW_OPENGL); }
    if (!win) { fprintf(stderr, "3D window: %s\n", SDL_GetError()); return; }
    SDL_GLContext ctx = SDL_GL_CreateContext(win);
    if (!ctx) { fprintf(stderr, "3D context: %s\n", SDL_GetError()); SDL_DestroyWindow(win); return; }
    SDL_GL_SetSwapInterval(1);
    initGL(); buildSteps(); buildProps(); CAST.clear(); buildCast();
    auto kv = parseKV(readFile(savePath()));
    int start = kv.count("step") ? atoi(kv["step"].c_str()) : 0;
    invertY = kv.count("invert") && atoi(kv["invert"].c_str()); sens = kv.count("sens") ? atoi(kv["sens"].c_str()) % 3 : 1;
    if (test && test->step >= 0) start = test->step;
    start = std::max(0, std::min((int)STEPS.size() - 1, start));
    // resume on a title card rather than in the middle of a transition
    curScene = -1; quitReq = false; paused = false; tm = 0; flashT = 0; Q.clear();
    enterStep(start);
    if (test) {
        for (int i = 0; i < test->skip && i < (int)STEPS[curStep].t.size(); i++) completeTarget(STEPS[curStep], STEPS[curStep].t[i]);
        if (test->x < 1e8f) { px = test->x; pz = test->z; }
        yaw = test->yaw; pitch = test->pitch;
        if (test->step >= 0) Q = STEPS[curStep].intro;
        Ctl c = {}; for (float t = 0; t < test->wait; t += 1 / 30.f) update(c, 1 / 30.f);
        speedT = test->speed; typeT = 999; fadeIn = 0;
        render(SCR_W, SCR_H); glFinish();
        std::vector<Uint8> px4(SCR_W * SCR_H * 4); glReadPixels(0, 0, SCR_W, SCR_H, GL_RGBA, GL_UNSIGNED_BYTE, px4.data());
        FILE* f = fopen(test->shot.c_str(), "wb");
        if (f) { fprintf(f, "P6\n%d %d\n255\n", SCR_W, SCR_H); for (int y = SCR_H - 1; y >= 0; y--) for (int x = 0; x < SCR_W; x++) fwrite(&px4[(y * SCR_W + x) * 4], 1, 3, f); fclose(f); }
        quitReq = true;
    }
    u32 held = 0; Uint32 last = SDL_GetTicks();
#ifdef __SWITCH__
    while (!quitReq && appletMainLoop()) {
#else
    while (!quitReq) {
#endif
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) quitReq = true;
            else if (e.type == SDL_KEYDOWN && !e.key.repeat) G.keyHeld |= mapKey(e.key.keysym.sym);
            else if (e.type == SDL_KEYUP) G.keyHeld &= ~mapKey(e.key.keysym.sym);
            else if (e.type == SDL_JOYBUTTONDOWN) G.padHeldN[0] |= mapPad(e.jbutton.button);
            else if (e.type == SDL_JOYBUTTONUP) G.padHeldN[0] &= ~mapPad(e.jbutton.button);
            else if (e.type == SDL_JOYDEVICEADDED) { SDL_Joystick* j = SDL_JoystickOpen(e.jdevice.which); if (j) G.pads.push_back(j); }
        }
        float ax[4] = {0, 0, 0, 0};
        for (auto j : G.pads) for (int a = 0; a < 4; a++) { float v = SDL_JoystickGetAxis(j, a) / 32767.0f; if (fabsf(v) > fabsf(ax[a])) ax[a] = v; }
        for (float& v : ax) { if (fabsf(v) < .18f) v = 0; }
        u32 h = G.keyHeld | G.padHeldN[0], hit = h & ~held; held = h;
        Ctl c = {};
        c.mx = ax[0]; c.my = ax[1]; c.lx = ax[2]; c.ly = ax[3];
        // D-pad / WASD walk too; keyboard Q E and ZL ZR turn
        if (h & B_UP) c.my = -1; if (h & B_DOWN) c.my = 1; if (h & B_LEFT) c.mx = -1; if (h & B_RIGHT) c.mx = 1;
        if (h & B_L) c.lx = -1; if (h & B_R) c.lx = 1;
        c.a = h & B_A; c.aHit = hit & B_A; c.b = h & B_B; c.plus = hit & B_PLUS;
        c.up = hit & B_UP; c.down = hit & B_DOWN; c.left = hit & B_LEFT; c.right = hit & B_RIGHT;
        Uint32 now = SDL_GetTicks(); float dt = std::min(.05f, (now - last) / 1000.f); last = now;
        update(c, dt);
        if (quitReq) break;
        int W = SCR_W, H = SCR_H; SDL_GL_GetDrawableSize(win, &W, &H);
        render(W, H);
        SDL_GL_SwapWindow(win);
    }
    if (!test && curStep < (int)STEPS.size()) saveStep();
    for (auto& p : CAST) freePerson(p); CAST.clear();
    freeMesh(WORLD);
    G.keyHeld = 0; G.padHeldN[0] = 0;
    SDL_GL_DeleteContext(ctx); SDL_DestroyWindow(win);
}
}  // namespace rt
