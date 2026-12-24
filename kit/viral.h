// Cartoon Short Viral: what a scene needs on top of the cartoon-shorts engine. The engine itself is never changed.
//   recast()   puts a new character into one of the engine's four slots (gus, ivy, leo, max)
//   speak()    mouth keys from the measured voice, for the BODY that is seen talking
//   Mirror     a real plane mirror: reflected camera + matte, put together by viral.py
//   grip()     a hand that follows a moving handle
//   alive()    live() with wind: hair, scarf, hems, the shade of a hat on the face
// viral.py init copies this file next to the scene, so a project stays complete when it is moved.
#pragma once
#include <cstdlib>
#include <fstream>
#include <sstream>
#include "kit.h"
#include "kit/people_int.h"

namespace viral {
using namespace rk;

// ------------------------------------------------------------------ characters
/** shortcut: the engine has four slots and no way to add one, so a film has at most four different bodies. Call before any Actor is made. */
inline void recast(const std::string& slot, people::Cast c) { c.name = slot; const_cast<people::Cast&>(people::castOf(slot)) = std::move(c); }

/** Upper teeth on the lower lip (F, V). The engine has no such mouth, so the one of "dazed" is replaced after that face has taken its copy. */
inline void addMouths() {
  static bool done = false; if (done) return; done = true; people::faceOf("dazed");
  people::Mouth m = people::mouthOf("grin"); m.l.y = 53; m.l.rot = 0; m.teeth = 4;
  for (int i = 0; i < people::LIP; i++) { double u = i / double(people::LIP - 1), x = lerp(-17, 17, u), k = std::sin(PI * u); m.l.top[i][0] = m.l.bot[i][0] = x; m.l.top[i][1] = -2 - 5 * std::pow(k, 0.5); m.l.bot[i][1] = -2 + 7 * std::pow(k, 0.5); }
  const_cast<people::Mouth&>(people::mouthOf("woozy")) = m;
  const_cast<people::Face&>(people::faceOf("smug")).skin.dimple = 0;   // the fold stayed beside the mouth while it talked
}

// ------------------------------------------------------------------ lip-sync
inline std::string env(const char* n) { const char* v = std::getenv(n); return v ? v : ""; }
struct Cue { std::string shot, body; int from = 0, to = 0; std::string viseme; };
/** Lines of VIRAL_CUES: shot body from to viseme, frames counted inside the shot. Without the file everybody stays silent. */
inline const std::vector<Cue>& cues() {
  static const std::vector<Cue> all = [] { std::vector<Cue> r; const std::string path = env("VIRAL_CUES"); if (path.empty()) return r; std::ifstream in(path); if (!in) throw std::runtime_error("cannot read the mouth cues in " + path);
    std::string l; while (std::getline(in, l)) { std::stringstream s(l); Cue c; if (s >> c.shot >> c.body >> c.from >> c.to >> c.viseme) r.push_back(c); } return r; }();
  return all;
}
inline std::string mouthFor(const std::string& v, const std::string& rest) {
  static const std::map<std::string, std::string> m{{"MBP", "line"}, {"FV", "woozy"}, {"AA", "open"}, {"EE", "laugh"}, {"OH", "oh"}, {"UU", "purse"}, {"C", "small"}};
  if (v == "REST") return rest; auto it = m.find(v); if (it == m.end()) throw std::runtime_error("no viseme called " + v); return it->second;
}
/** Call AFTER all face keys and before live(): a later face key would paint over the mouth. rest = mouth while he listens or pauses. */
inline void speak(Actor& a, const std::string& shot, const std::string& body, const std::string& rest = "line") {
  addMouths();
  for (auto& c : cues()) if (c.shot == shot && c.body == body) {
    Key k; k.t = std::max(0.0, (c.from - 1) / 30.0); k.dur = 2 / 30.0; k.settle = 0; k.talk = "off"; k.mouth = mouthFor(c.viseme, rest); a.key(k);   // starts one frame early, so the shape is there on its frame
  }
}

inline quat basis(vec3 r, vec3 u, vec3 b) {                         // columns: right, up, backward
  double w = std::sqrt(std::max(0.0, 1 + r.x + u.y + b.z)) / 2, x = std::sqrt(std::max(0.0, 1 + r.x - u.y - b.z)) / 2, y = std::sqrt(std::max(0.0, 1 - r.x + u.y - b.z)) / 2, z = std::sqrt(std::max(0.0, 1 - r.x - u.y + b.z)) / 2;
  return {std::copysign(x, u.z - b.y), std::copysign(y, b.x - r.z), std::copysign(z, r.y - u.x), w};
}
// ------------------------------------------------------------------ bright look
/** White faces with a soft grey side, near-black lines on people only, glossy things without outlines, warm sun against blue shade.
 *  Call after breathe(). sun = strength against the preset. Things: gloss(), brass(), matt(). */
inline void bright(World& w, double sun = 1) {
  people::INK = "#14131a"; people::INK_FAR = "#3c3a46"; Look& L = w.look;
  L.face = {"#ffffff", "#a9a5bd", 0.62, 0.24, "#2b2f55", "#9a97c4"}; L.ink = 0.1; L.ao = 0.85; L.sat = 0.94; L.vig = 0.07; L.lift = 0.02; L.bloom = 0.24; L.soft = 0.55; L.sun.k *= sun;
}
inline Mat gloss(const std::string& col) { return surf(col, {.pattern = Pat::Paint, .rough = 0.3, .ink = 0, .grime = 0.35, .sheen = "#1a2442", .local = true, .env = 0.16}); }
inline Mat brass() { return surf("#c9a62e", {.pattern = Pat::None, .rough = 0.24, .metal = 0.25, .ink = 0, .local = true, .env = 0.4}); }
inline Mat matt(const std::string& col) { return surf(col, {.pattern = Pat::None, .ink = 0, .local = true}); }

// ------------------------------------------------------------------ wind, cloth, light on people
/** What the drawings of a Cast (outfit, extra) may read. alive() sets it for each person before each frame. */
struct Now { double t = 0, wind = 0, side = -1, kick = 0; vec2 shade{-0.7, 0.7}; };   // side: the picture side the wind blows to. shade: from the light to the shade, on the drawing
inline Now now;
/** wind 0..1.2 (0.3 a breeze, 1 an open window at speed). kicks {second, strength}: a jolt or a quick turn; cloth and hair swing and settle. */
struct Breeze { double wind = 0.35, side = -1; std::vector<vec2> kicks; };
/** Use instead of a.live(w), after all keys. Everything follows from the second alone, so any frame can be drawn on its own. */
inline void alive(Actor& a, World& w, Breeze b = {}) {
  const std::string slot = a.node->name; Key k; k.t = 0; k.dur = 0; k.wind = clamp(b.wind); a.key(k);
  auto first = std::make_shared<bool>(true); Actor* who = &a;
  N node = a.node; w.lateTick([=](double t, World& q) {
    const double gust = 0.8 + 0.22 * std::sin(1.9 * t + 0.4) + 0.13 * std::sin(4.7 * t + 1.3); now.t = t; now.wind = b.wind * gust; now.side = b.side; now.kick = 0; for (vec2 h : b.kicks) if (t > h.x) now.kick += h.y * std::exp(-3.4 * (t - h.x)) * std::sin(12 * (t - h.x));
    const vec3 p = node->world.position(), to = q.cam.pos - p; const double h = std::atan2(to.x, to.z); vec2 d{-(q.sunDir.x * std::cos(h) - q.sunDir.z * std::sin(h)), q.sunDir.y * 0.8}; now.shade = d * (1 / std::max(0.01, length(d)));
    people::Body& body = const_cast<people::Cast&>(people::castOf(slot)).body;
    if (*first) { *first = false; const people::Body real = body; body.h += 130; body.wb += 170; who->update(t, q); body = real; }    // the engine cuts its paper once, to the size of the body: a big body first, or tall hats and long scarves end at the edge
    body.flap = now.wind * (now.side * 7 + 5 * std::sin(8.3 * t)) + now.kick * 9; body.ripple = now.wind * 4.5 * std::sin(12.1 * t + 1) + now.kick * 4;
  });
  a.live(w);
}
/** The middle line of something that hangs at `root` and blows: a lock, a scarf, a string. down = where it points without wind, degrees (90 = straight down). loose: 0.3 stiff hair .. 1 silk. */
inline Pts strand(P2 root, double length, double loose = 1, double phase = 0, double down = 90) {
  Pts p{root}; const int n = 9; const double w = now.wind; P2 q = root;
  for (int i = 1; i <= n; i++) { const double s = i / double(n), a = rad(down - now.side * 82 * std::tanh(1.35 * w) * loose * (0.4 + 0.6 * s) + loose * s * ((6 + 26 * w) * std::sin(now.t * (5 + 5 * w) - 4.6 * s + phase)) - now.kick * 50 * loose * s); q = {q.x + std::cos(a) * length / n, q.y + std::sin(a) * length / n}; p.push_back(q); }
  return p;
}
/** A strip of cloth or, with w1 < 3, a pointed lock of hair along that line. Where it turns off its line it gets dark, so the shading runs through it with the waves. */
inline void ribbon(Canvas& c, const Pts& p, double w0, double w1, const std::string& col, const std::string& dark, double pen = 1.5) {
  using namespace people; const int n = int(p.size()); std::vector<vec2> l, r; for (int i = 0; i < n; i++) { const auto &a = p[size_t(std::max(0, i - 1))], &b = p[size_t(std::min(n - 1, i + 1))]; vec2 d{b.x - a.x, b.y - a.y}; d = d * (1 / std::max(0.01, length(d))); const double u = i / double(n - 1), w = lerp(w0, w1, u) / 2 * (w1 < 3 ? 0.45 + 0.55 * smoothstep(0, 0.3, u) : 1); l.push_back({p[size_t(i)].x - d.y * w, p[size_t(i)].y + d.x * w}); r.push_back({p[size_t(i)].x + d.y * w, p[size_t(i)].y - d.x * w}); }
  auto shape = [&] { Pts o; for (int i = 0; i < n; i++) o.push_back({l[size_t(i)].x, l[size_t(i)].y, i == 0 || i == n - 1}); for (int i = n - 1; i >= 0; i--) o.push_back({r[size_t(i)].x, r[size_t(i)].y, i == 0 || i == n - 1}); curve(c, o); };
  vec2 line{p.back().x - p[0].x, p.back().y - p[0].y}; line = line * (1 / std::max(0.01, length(line)));
  piece(c, shape, Rgba(col), Rgba(INK), pen, pen * 2, now.shade); shape(); clipped(c, [&] {
    for (int i = 0; i + 1 < n; i++) { const vec2 d = (l[size_t(i) + 1] + r[size_t(i) + 1] - l[size_t(i)] - r[size_t(i)]) * 0.5, m = d * (1 / std::max(0.01, length(d))); const double k = clamp(0.2 + 1.9 * (line.x * m.y - line.y * m.x) + 0.35 * i / n); poly(c, {{l[size_t(i)].x, l[size_t(i)].y}, {l[size_t(i) + 1].x, l[size_t(i) + 1].y}, {r[size_t(i) + 1].x, r[size_t(i) + 1].y}, {r[size_t(i)].x, r[size_t(i)].y}}); paint(c, fillInk(rgba(Rgba(dark), 0.75 * k))); } });
}
/** Shade that a hat throws on the face, and light that comes back from bright cloth below. Call first in Cast::extra. y = lower edge of the hat on the forehead. */
inline void faceLight(Canvas& c, double yaw, double y, const std::string& bounce = "", double deep = 27) {
  using namespace people; ell(c, 0, 0, 98, 98, 0, {}); clipped(c, [&] {
    c.globalCompositeOperation("multiply"); for (int i = 0; i < 9; i++) { Pts p{{-125, y - 60, 1}, {125, y - 60, 1}}; for (int k = 10; k >= 0; k--) { const double x = -110 + 22 * k, u = x / 100; p.push_back({x, y + 9 * (1 - u * u) + (deep - 1.4 * i) * (0.75 + 0.55 * u * now.shade.x) * (1 + 0.1 * now.wind * std::sin(6 * now.t + 2 * u)) - 6 * std::fabs(yaw), k == 10 || k == 0}); } curve(c, p); paint(c, fillInk(Rgba("rgba(112,106,168,.13)"))); }
    c.globalCompositeOperation("source-over"); if (!bounce.empty()) { Gradient g = c.createRadialGradient(0, 122, 10, 0, 122, 82); g.addColorStop(0, rgba(Rgba(bounce), 0.36)).addColorStop(1, rgba(Rgba(bounce), 0)); c.fillStyle(Paint(g)); c.fillRect(-100, 20, 200, 90); } });
}
/** Folds in a jacket: dark creases with a light edge that travel with the wind. Call last in Cast::outfit. */
inline void folds(Canvas& c, const people::Body& b, double yaw, double k = 1) {
  using namespace people; const double w = now.wind, x0 = clamp(yaw, -1.1, 1.1) * 30; for (int i = 0; i < 5; i++) { const double at = -0.8 + 0.4 * i, go = 9 * w * std::sin(now.t * 7 - i * 1.3) + 14 * now.kick, h = b.h; const Pts p{{x0 + at * b.wt * 0.8, h * (0.16 + 0.05 * (i % 2))}, {x0 + at * b.wm + go * 0.5, h * 0.55}, {x0 * 0.7 + at * b.wb * 1.05 + go + b.flap, h * 1.02}}; penStroke(c, p, Rgba("rgba(20,20,52," + std::to_string((0.2 + 0.12 * std::sin(now.t * 7 - i)) * k) + ")"), 9 + 5 * w, 0.15); Pts q = p; for (auto& a : q) a.x -= now.shade.x * 7; penStroke(c, q, Rgba("rgba(255,246,224," + std::to_string(0.22 * k) + ")"), 3, 0.1); }
}
/** The world sliding over polished paint: bright sky between dark trees, laid a hair above the surface `g` (uv along x). run(t) = metres that have gone by. */
inline void reflections(World& w, N parent, Geo g, vec3 at, quat rot, double metres, std::function<double(double)> run, double k = 0.3) {
  auto map = tex(320, 96, [](Canvas&) {}); N n = mesh(g, uniqueMat("#ffffff", {.pattern = Pat::None, .map = map, .opacity = k, .blend = Blend::Add, .depthWrite = false, .unlit = true, .offset = -2}), at, rot); n->cast = false; n->dynamic = true; n->order = 1; parent->add(n);
  w.tick([=](double t, World&) { Canvas& c = map->c; c.clear(); Gradient s = c.createLinearGradient(0, 0, 0, 96); s.addColorStop(0, "#000000").addColorStop(0.18, "#5a7fae").addColorStop(0.5, "#ffe9c4").addColorStop(0.62, "#7f7a66").addColorStop(1, "#000000"); c.fillStyle(Paint(s)); c.fillRect(0, 0, 320, 96); const double px = 320 / metres, x0 = run(t);
    for (int i = int(std::floor(x0 / 0.7)) - 2; i < (x0 + metres) / 0.7 + 2; i++) { const double h = std::fabs(std::sin(i * 12.9898) * 43758.5453), f = h - std::floor(h), x = (i * 0.7 + f * 0.4 - x0) * px; ell(c, x, 58 - 16 * f, px * (0.2 + 0.3 * f), 24 + 20 * f, 0, fillInk(Rgba("rgba(0,0,0,.86)"))); } map->dirty = true; });
}

// ------------------------------------------------------------------ hands on moving things
/** The hand stays on place(t) from t0 to t1. right = the hand on the picture's right. */
inline void grip(Actor& a, bool right, double t0, double t1, const std::function<vec3(double)>& place) {
  for (double t = t0; t <= t1 + 1e-9; t += 1 / 30.0) { Key k; k.t = t; k.dur = t == t0 ? 0 : 1 / 30.0; k.ease = "linear"; k.settle = 0; (right ? k.gripR : k.gripL) = place(t); a.key(k); }
}

/** One arm for close views: coloured sleeve, dark forearm, round hand. With a glove colour the whole arm is one thin dark line and the hand has that colour. hand(t) and shoulder in the space of `parent`. */
inline void arm(World& w, N parent, const std::string& sleeve, vec3 shoulder, std::function<vec3(double)> hand, std::function<bool(double)> shown = {}, const std::string& glove = "") {
  const Surf plain{.pattern = Pat::None, .local = true}; N g = group(); g->dynamic = true; const Mat dark = surf(people::INK, plain);
  N up = mesh(glove.empty() ? cylinderGeo(0.036, 0.05, 1, 18) : cylinderGeo(0.02, 0.024, 1, 14), glove.empty() ? surf(sleeve, plain) : dark), low = mesh(cylinderGeo(0.017, 0.02, 1, 14), dark), ball = mesh(sphereGeo(glove.empty() ? 0.045 : 0.06, 20, 14), glove.empty() ? dark : surf(glove, plain)); g->add(up, low, ball); parent->add(g);
  w.tick([=](double t, World&) {
    g->visible = !shown || shown(t); const vec3 h = hand(t), d = h - shoulder; const double L = length(d); const vec3 elbow = shoulder + d * 0.8 + vec3{0, -std::sqrt(std::max(0.0, 0.09 - L * L / 4)) * 0.7, 0};
    auto lay = [](N n, vec3 a, vec3 b) { const vec3 q = b - a, y = normalize(q), x = normalize(cross(y, std::fabs(y.z) < 0.9 ? vec3{0, 0, 1} : vec3{1, 0, 0})); n->pos = (a + b) * 0.5; n->rot = basis(x, y, cross(x, y)); n->scl = {1, length(q), 1}; };
    lay(up, shoulder, elbow); lay(low, elbow, h); ball->pos = h;
  });
}

/** In this pose these arms ("L", "R", "LR", picture sides) lie over the thing they hold. The actor needs .armsFront = metres from body to thing. */
inline void inFront(const std::string& pose, const std::string& arms) { const_cast<people::Pose&>(people::poseOf(pose)).near = arms; }

// ------------------------------------------------------------------ character sheet (scene/cast.cpp, drawn by `viral.py stills <project> cast`)
/** Seconds 0-2: front, three-quarter, side. 3-8: six feelings close up. The same light and clothes for everybody, so people can be compared. */
inline std::shared_ptr<World> castShot(const std::string& slot) {
  auto w = std::make_shared<World>("cityDay"); w->sun({0.45, 0.85, -0.75}); breathe(*w, {.place = "city"}); w->add(cityStreet());
  auto a = w->keep(std::make_shared<Actor>(slot, ActorOpt{.at = {-1, WALK_Y, 7.4}, .base = PI})); w->add(a->node);
  const double turn[] = {0, 0.6, 1.1}; const char* face[] = {"content", "smug", "happy", "suspicious", "shock", "sad"};
  for (int i = 0; i < 9; i++) a->key({.t = double(i), .dur = 0, .face = i < 3 ? "content" : face[i - 3], .pose = "relaxed", .yaw = i < 3 ? turn[i] : 0});
  a->live(*w); w->nearShadow = {{-1, 0.5, 7}, 12};
  w->camera = cameraPath({{.t = 0, .p = {-1, 1.25, 4.0}, .look = vec3{-1, 1.05, 7.4}, .fov = 46}, {.t = 2.8, .p = {-1, 1.25, 4.0}, .look = vec3{-1, 1.05, 7.4}, .fov = 46}, {.t = 2.9, .p = {-1, 1.5, 5.6}, .look = vec3{-1, 1.5, 7.4}, .fov = 46}});
  return w;
}

// ------------------------------------------------------------------ mirror
enum class Pass { Main, Reflect, Matte };
inline Pass pass() { const std::string p = env("VIRAL_PASS"); return p == "reflect" ? Pass::Reflect : p == "matte" ? Pass::Matte : Pass::Main; }
struct Plane { vec3 at, n; };                                       // middle of the glass and its normal, in the world
inline vec3 across(vec3 d, vec3 n) { return d - n * (2 * dot(d, n)); }
/** Camera on the other side of the glass. Its picture is the reflection flipped left to right; viral.py flips it back. */
inline Camera reflected(const Camera& c, Plane m) {
  Camera q = c; q.pos = c.pos - m.n * (2 * dot(c.pos - m.at, m.n)); const vec3 f = across(c.forward(), m.n), u = across(c.rot * vec3{0, 1, 0}, m.n); q.rot = basis(cross(f, u), u, -f); return q;
}
/** Where the glass has to look so that somebody at `eye` sees `target` in it. */
inline vec3 aim(vec3 eye, vec3 mirror, vec3 target) { return normalize(normalize(eye - mirror) + normalize(target - mirror)); }
/**
 * Call last, when w->camera is set. glass: the pane, a child of `frame`, facing the frame's local +z. plane(t): where it hangs and looks.
 * Water: a plane that looks up; behind = the ground. amount: a darker green lets the pane itself show through ("#003000" = a puddle).
 * behind: everything between the mirror and the reflected camera (dashboard, screen posts); it is left out of the reflection, like a clipping plane would.
 */
inline void mirror(World& w, N frame, N glass, std::function<Plane(double)> plane, std::vector<N> behind, const std::string& amount = "#00ff00") {
  const Pass p = pass(); frame->dynamic = true;
  w.tick([=](double t, World&) { const Plane m = plane(t); const vec3 z = m.n, x = normalize(cross(std::fabs(z.y) > 0.9 ? vec3{0, 0, -1} : vec3{0, 1, 0}, z)); frame->pos = m.at; frame->rot = basis(x, cross(z, x), z); });
  if (p == Pass::Reflect) { frame->visible = false; for (auto& n : behind) n->visible = false; auto base = w.camera; w.camera = [=](double t, Camera& c) { base(t, c); c = reflected(c, plane(t)); }; }
  if (p == Pass::Matte) {                                            // only the pane shines, pure green; whatever stands in front of it stays dark
    w.tick([](double, World& q) {                                       // every frame and last of all, because the scene's own ticks may dim and move the lamps
      Look& L = q.look; L.sun.k = L.amb.k = L.side.k = L.bounce.k = 0; L.sky = {"#000000", "#000000", "#000000"}; L.fogCol = "#000000"; L.haze = L.mist = L.veil = L.clouds = L.stars = L.moon = L.bloom = L.vig = L.lift = L.ink = L.ao = 0; for (auto& l : q.lamps) l.k = 0;
    });
    w.lateTick([](double, World& q) { std::function<void(Node&)> black = [&](Node& n) { if (n.mat && n.mat->special == 1) n.mat->mul = {0, 0, 0}; for (auto& k : n.kids) black(*k); }; black(*q.root); });    // a green hat is not the pane
    w.look.face = {"#000000", "#000000", 1, 1, "#000000", "#000000"}; glass->mat = uniqueMat(amount, {.pattern = Pat::None, .ink = 0, .side = Side::Double, .unlit = true, .fog = false});
  }
}
/** Warm steam that fills the picture between two times or places. Out: full at `at` = the last frame. In: full at `at` = 0. length in seconds. */
inline void steamCut(World& w, double at, double length, bool in) {
  auto map = tex(270, 480, [](Canvas&) {}); N n = mesh(planeGeo(1, 1), uniqueMat("#ffffff", {.pattern = Pat::None, .ink = 0, .side = Side::Double, .map = map, .blend = Blend::Card, .depthWrite = false, .unlit = true, .fog = false})); n->cast = false; n->dynamic = true; n->order = 50; w.add(n);
  w.lateTick([=](double t, World& q) { const double u = in ? 1 - clamp((t - at) / length) : clamp((t - at + length) / length); n->visible = u > 0.01 && pass() == Pass::Main; if (!n->visible) return;
    const double d = 0.35, h = 2.2 * d * std::tan(rad(q.cam.fov) / 2); n->pos = q.cam.pos + q.cam.forward() * d; n->rot = q.cam.rot; n->scl = {h * 9 / 16, h, 1};
    Canvas& c = map->c; c.clear(); rng r(17); for (int i = 0; i < 46; i++) { const double x = r() * 300 - 15, y0 = r(), size = 50 + 90 * r(), late = r() * 0.45, k = smoothstep(late, late + 0.5, u), y = 500 - 520 * (y0 * (0.55 + 0.45 * u)) - (in ? 90 * (1 - u) : 0); if (k <= 0) continue;
      const std::string& tint = i % 3 ? "#fff4e2" : "#ecd9c6"; Gradient g = c.createRadialGradient(x, y, size * 0.1, x, y, size * (0.6 + 0.6 * k)); g.addColorStop(0, rgba(Rgba(tint), 0.75 * k)).addColorStop(1, rgba(Rgba(tint), 0)); c.fillStyle(Paint(g)); c.fillRect(0, 0, 270, 480); }
    c.fillStyle(Paint(rgba(Rgba("#fbeedb"), smoothstep(0.5, 1, u)))); c.fillRect(0, 0, 270, 480); map->dirty = true; });
}
}  // namespace viral
