// "ขอยืมตัว": the two bodies, the right-hand-drive taxi and the bus stop. Cab space: nose +x, up y, the driver's side +z, the kerb side -z.
#pragma once
#include <set>
#include "viral.h"
using namespace rk;

inline double chest(double yaw) { return clamp(yaw, -1.1, 1.1) * 46; }
/** Chai, the driver: sky blue shirt with a name tag, short black hair. */
inline people::Cast chai() {
  using namespace people; Cast c; c.body = {.wt = 60, .wm = 68, .wb = 70, .h = 184, .cr = 0.62, .ch = 0.16, .col = "#5fb2e0"}; c.legs = 240; c.eyeS = 1.06; c.browY = -2; c.cut = {{{1.7, 14}, {2.2, -8}, {1.5, 26}, {1.5, 18}, {0.9, -12}}};
  Hair h; h.on = true; h.col = "#2f3142"; h.dark = "#171824"; h.hi = "#5b6080"; h.volume = 4; h.top = 5;
  h.line = {{-175, 60}, {-130, 54}, {-104, 40}, {-92, 26}, {-80, 20, 1}, {-72, -12}, {-60, -40}, {-34, -52}, {-6, -60, 1}, {20, -52}, {48, -46}, {64, -22}, {74, 4}, {80, 20, 1}, {92, 26}, {104, 40}, {130, 54}, {175, 60}};
  Lock q; q.sway = 0.6; q.p = {{-46, -76, 40, 1}, {-34, -104, 30}, {4, -120, 24}, {40, -112, 20}, {68, -86, 20, 1}, {40, -82, 50}, {0, -78, 60}}; h.locks.push_back(q); h.strands = {{{-20, -78, 60}, {8, -98, 40}, {44, -98, 20}}, {{-84, -20, 0}, {-88, 4, 0}, {-90, 24, 0}}, {{84, -20, 0}, {88, 4, 0}, {90, 24, 0}}}; c.hair = h;
  c.outfit = [](Canvas& k, const Body& b, double yaw) { const double x = chest(yaw), H = b.h; const Rgba ink(INK), seam("#2f6f9e"); weave(k, b, seam, Rgba("#a4d8f2"), 8); k.fillStyle(Rgba("#2b3350")); k.fillRect(-150, H * 0.9, 300, 200); penStroke(k, {{-90, H * 0.9}, {0, H * 0.91}, {90, H * 0.9}}, ink, 4, 0.7);
    for (int s : {-1, 1}) piece(k, [&] { curve(k, {{x, 18, 1}, {x + s * 32, -18, 1}, {x + s * 42, 14, 1}, {x + s * 18, 38, 1}}); }, Rgba("#86c8ee"), ink, 1.2, 2.6);
    penStroke(k, {{x, 18}, {x * 0.95, H * 0.5}, {x * 0.9, H * 0.9}}, seam, 2.8, 0.4); for (int i = 0; i < 3; i++) button(k, x * 0.94 + 6, H * (0.34 + i * 0.18), 3.6, Rgba("#eaf6ff"));
    piece(k, [&] { poly(k, {{x * 0.85 + 20, 62}, {x * 0.85 + 50, 62}, {x * 0.85 + 48, 92}, {x * 0.85 + 21, 92}}); }, Rgba("#55a4d3"), seam, 1, 1.8); piece(k, [&] { poly(k, {{x * 0.85 + 22, 54}, {x * 0.85 + 49, 54}, {x * 0.85 + 49, 63}, {x * 0.85 + 22, 63}}); }, Rgba("#f6f1dc"), ink, 0.8, 1.2); };
  return c;
}
/** Dara: wine red dress, long black wet hair, one lock over the cheek. */
inline people::Cast dara() {
  using namespace people; Cast c; c.body = {.wt = 47, .wm = 56, .wb = 84, .h = 232, .cr = 0.8, .ch = 0.06, .col = "#b81f35"}; c.legs = 210; c.eyeY = 2; c.eyeS = 1.08; c.browTop = -40;
  Hair h; h.on = true; h.col = "#26202e"; h.dark = "#100c16"; h.hi = "#5d5478"; h.volume = 6; h.top = 6;
  h.line = {{-175, 104}, {-120, 104}, {-92, 100, 1}, {-78, 66}, {-72, 22}, {-68, -14}, {-58, -44}, {-36, -66}, {-22, -74, 1}, {0, -50}, {28, -32}, {54, -18}, {66, 8}, {72, 40}, {84, 78}, {94, 108, 1}, {120, 104}, {175, 104}};
  Lock back; back.behind = true; back.sway = 0.6; back.p = {{-98, -20, 0}, {-60, -60, -30}, {60, -60, -30}, {98, -20, 0}, {108, 40, -10}, {112, 96, -20}, {124, 132, -20, 1}, {92, 116, -30}, {76, 136, -30, 1}, {50, 108, -40}, {0, 104, -50}, {-50, 108, -40}, {-74, 138, -30, 1}, {-90, 116, -20}, {-122, 134, -20, 1}, {-112, 96, -20}, {-108, 40, -10}}; h.locks.push_back(back);
  h.strands = {{{-24, -76, 70}, {10, -78, 60}, {52, -52, 40}}, {{-20, -78, 70}, {18, -92, 40}, {66, -64, 10}}, {{-26, -76, 70}, {-54, -72, 40}, {-78, -30, 0}}, {{-28, -80, 60}, {-62, -84, 20}, {-92, -30, 0}}, {{-90, 0, 0}, {-94, 40, 0}, {-90, 88, 0}}, {{90, 0, 0}, {94, 40, 0}, {90, 92, 0}}}; c.hair = h;
  c.outfit = [](Canvas& k, const Body& b, double yaw) { const double x = chest(yaw), H = b.h; const Rgba ink(INK), seam("#6e0f22"), light("#e4566a"); weave(k, b, seam, light, 6);
    piece(k, [&] { curve(k, {{x - 34, -20, 1}, {x + 34, -20, 1}, {x + 14, 26}, {x, 36}, {x - 14, 26}}); }, Rgba("#fcefe0"), ink, 1.1, 2);
    penStroke(k, {{-70, H * 0.42}, {x * 0.9, H * 0.45}, {70, H * 0.42}}, seam, 5, 0.8); for (int i = -3; i < 4; i++) taper(k, {x * 0.9 + i * 13, H * 0.47}, {x * 0.9 + i * 19, H * 0.7}, {x * 0.9 + i * 25, H}, 0.8, 3.4, 0.6, rgba(seam, 0.75)); penStroke(k, {{x * 0.9 + 20, H * 0.52}, {x * 0.9 + 32, H * 0.75}, {x * 0.9 + 38, H * 0.96}}, rgba(light, 0.7), 2, 0.2); };
  return c;
}

// ------------------------------------------------------------------ props
inline Tex checked() { static Tex t = tex(128, 128, [](Canvas& c) { c.fillStyle("#f6efe0"); c.fillRect(0, 0, 128, 128); for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) { c.fillStyle((i + j) % 2 ? "#f6efe0" : i % 2 ? "#2c4f9e" : "#3f68c0"); c.fillRect(i * 32, j * 32, 32, 32); } }, true); return t; }
constexpr vec3 KNOT{0.0, 0.92, 0.42};                                   // where the handkerchief goes, from the foot of the sign
/** The bus stop: sign with a crack like a branch, yellow umbrella with a taped handle and one bent rib. scarf = the knotted handkerchief. Foot at the origin, front +z. */
struct Stop3 { N node, scarf; };
inline Stop3 busStop() {
  Stop3 r; N g = r.node = group(); g->dynamic = true; Mat grey = surf("#5a6478"), dark = surf("#22242f"), yellow = surf("#f6c21c", {.side = Side::Double, .emit = 0.12});
  g->add(bar({0, 0, 0}, {0, 2.75, 0}, 0.07, grey, true)); g->add(box({0.98, 1.3, 0.08}, {0, 2.2, 0.03}, dark, {.r = 0.03}));
  Tex face = tex(460, 620, [](Canvas& c) { c.fillStyle("#e9f1f4"); c.fillRect(0, 0, 460, 620); c.fillStyle("#1f7f8f"); c.fillRect(0, 0, 460, 150); c.fillStyle("#ffffff"); c.beginPath(); c.roundRect(150, 34, 160, 78, 16); c.fill(); c.fillStyle("#1f7f8f"); c.fillRect(166, 48, 128, 30); for (double x : {186., 274.}) { c.beginPath(); c.arc(x, 112, 13, 0, 2 * PI); c.fillStyle("#ffffff"); c.fill(); }
    for (int i = 0; i < 5; i++) { c.fillStyle(i % 2 ? "#c2d0d8" : "#a9bcc8"); c.fillRect(44, 200 + i * 74, 250 + (i * 47) % 110, 26); }
    const Rgba k("#20222c"); line(c, {{70, 600}, {130, 500}, {165, 390}, {235, 300}, {265, 190}, {330, 96}}, k, 11, false); line(c, {{165, 390}, {90, 330}, {50, 250}}, k, 8, false); line(c, {{235, 300}, {330, 290}, {410, 230}}, k, 8, false); line(c, {{130, 500}, {230, 510}, {300, 470}}, k, 7, false); line(c, {{330, 290}, {370, 350}}, k, 5, false); line(c, {{265, 190}, {200, 130}}, k, 6, false); });
  g->add(decal(face, 0.9, 1.21, {0, 2.2, 0.075}, {.emit = 0.3}));
  N u = group(); const vec3 grip{0, 0.72, 0.5}, top{0, 1.72, 0.22}; u->add(bar(grip, top, 0.028, dark, true)); u->add(bar(grip, mix(grip, top, 0.24), 0.052, surf("#15151b", {.rough = 0.4}), true)); for (int i = 0; i < 4; i++) u->add(bar(mix(grip, top, 0.03 + i * 0.055), mix(grip, top, 0.045 + i * 0.055), 0.057, dark, true));
  N dome = group(); std::vector<vec2> prof; for (int i = 0; i <= 10; i++) { double a = i / 10.0 * 1.15; prof.push_back({0.62 * std::sin(a) / std::sin(1.15), 0.34 * (std::cos(a) - std::cos(1.15)) / (1 - std::cos(1.15))}); } dome->add(mesh(latheGeo(prof, 8), yellow));
  for (int i = 0; i < 8; i++) { double a = i * PI / 4; vec3 e{std::cos(a) * 0.62, 0, std::sin(a) * 0.62}; if (i == 1) { vec3 m{std::cos(a) * 0.44, 0.13, std::sin(a) * 0.44}; dome->add(bar(m, {std::cos(a) * 0.7, 0.2, std::sin(a) * 0.7}, 0.018, dark)); dome->add(bar({std::cos(a) * 0.7, 0.2, std::sin(a) * 0.7}, {std::cos(a) * 0.86, -0.1, std::sin(a) * 0.86}, 0.018, dark)); } else dome->add(bar(e, e * 1.07 + vec3{0, -0.03, 0}, 0.016, dark)); }
  dome->pos = top - vec3{0, 0.3, -0.08}; dome->rot = euler(-0.27, 0, 0); u->add(dome); g->add(u);
  Mat cloth = surf("#aeb2c0", {.map = checked(), .side = Side::Double}); N s = r.scarf = group(); s->dynamic = true; s->add(mesh(sphereGeo(0.05, 14, 10), cloth)); s->add(mesh(torusGeo(0.04, 0.02, 8, 20), cloth, {0, 0, 0}, euler(PI / 2 - 0.27, 0, 0)));
  for (int k : {-1, 1}) { Shape t({{0, 0}, {k * 0.2, -0.1}, {k * 0.13, -0.24}}); Geo q = shapeGeo(t); for (auto& v : q->v) { v.uv[0] = v.p[0] * 5; v.uv[1] = v.p[1] * 5; } s->add(mesh(q, cloth, {0, 0, 0.04})); }
  s->pos = mix(grip, top, 0.2); g->add(s); return r;
}

// ------------------------------------------------------------------ the taxi
constexpr vec3 HEAD_D{-0.05, 1.37, 0.42}, HEAD_P{-1.25, 1.37, -0.42}, MIRROR{0.6, 1.56, 0}, RIM{0.5, 1.0, 0.42};
inline vec3 onRim(double deg) { const double a = rad(deg), c = std::cos(a) * 0.17, s = std::sin(a) * 0.17; return RIM + vec3{s * 0.42, s * 0.9, -c}; }   // 0 = kerb side, 180 = window side, 90 = top
constexpr double LANE = -4.35;                                          // the taxi keeps to the kerb side
struct RideOpt {
  std::function<double(double)> x = [](double) { return 0.0; };       // where the taxi is along the street. The sign stands at 0
  std::set<std::string> hide;                                          // cut-away walls, for a camera that stands outside: right left dash screen seatL seatR
  std::function<double(double)> door, window, light, wheel, yaw, z;    // rear kerb door 0..1 open, front kerb window 0..1 down, all lamps 0..1, steering wheel in radians, heading and place across the street
  bool scarf = false, chai = true, dara = true; double fare = 35, rate = 0; bool meter = false; double seen = 1e9;
};
struct Ride { std::shared_ptr<World> w; N cab, frame, glass, lever; std::vector<N> behind; std::shared_ptr<Actor> chai, dara; std::function<double(double)> x, yaw, z; Stop3 stop; };

inline void digits(Canvas& c, const std::string& s) { c.fillStyle("#1b0d10"); c.fillRect(0, 0, 220, 90); c.font("ArchivoNarrow-Bold", 78); c.textAlign("right"); c.fillStyle("#ff4a36"); c.fillText(s, 204, 72); }

inline Ride ride(RideOpt o) {
  Ride r; auto w = r.w = std::make_shared<World>("street"); r.x = o.x; r.yaw = o.yaw ? o.yaw : [](double) { return 0.0; }; r.z = o.z ? o.z : [](double) { return LANE; }; viral::recast("gus", chai()); viral::recast("ivy", dara()); viral::inFront("driveFront", "LR");
  w->look.face.cast = "#e6d6d2"; breathe(*w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.2}); w->add(cityStreet({.from = -45, .to = o.yaw ? 30.0 : 90.0}));
  r.stop = busStop(); r.stop.node->pos = {0, WALK_Y, -6.35}; r.stop.node->rot = euler(0, -0.55, 0); r.stop.scarf->visible = o.scarf; w->add(r.stop.node);
  N cab = r.cab = group(); cab->dynamic = true; auto part = [&](const std::string& n, const std::vector<N>& l) { if (!o.hide.count(n)) for (auto& q : l) cab->add(q); };
  Mat paint = surf("#e2528d", {.pattern = Pat::None, .rough = 0.35, .env = 0.12, .local = true}), trim = surf("#39405a", {.pattern = Pat::None, .local = true}), dark = surf("#1f2233", {.pattern = Pat::None, .local = true}), seat = surf("#7c4a3c", {.pattern = Pat::Leather, .local = true}), roof = surf("#c9b8a4", {.pattern = Pat::None, .local = true}), steel = surf("#9fb0c0", {.pattern = Pat::None, .rough = 0.3, .env = 0.2, .local = true});
  Mat glassMat = surf("#9fc6dc", {.pattern = Pat::None, .rough = 0.1, .opacity = 0.07, .blend = Blend::Alpha, .depthWrite = false, .local = true});
  cab->add(box({2.9, 0.1, 1.56}, {-0.35, 0.32, 0}, dark)); cab->add(box({2.15, 0.06, 1.5}, {-0.66, 1.8, 0}, roof, {.r = 0.02}));
  cab->add(box({0.5, 0.18, 1.4}, {-1.25, 0.64, 0}, seat, {.r = 0.05})); cab->add(box({0.16, 0.72, 1.4}, {-1.56, 0.98, 0}, seat, {.r = 0.05, .rot = {0, 0, 0.12}})); cab->add(box({0.1, 0.6, 1.5}, {-1.75, 0.6, 0}, trim));
  for (double z : {-0.62, 0.62}) cab->add(bar({-1.72, 0.9, z}, {-1.55, 1.8, z}, 0.08, trim)); cab->add(mesh(boxGeo(0.01, 0.75, 1.2), glassMat, {-1.66, 1.4, 0}));
  auto chair = [&](double z) { return std::vector<N>{box({0.5, 0.16, 0.52}, {0.02, 0.63, z}, seat, {.r = 0.05}), box({0.14, 0.6, 0.5}, {-0.3, 0.92, z}, seat, {.r = 0.05, .rot = {0, 0, 0.14}}), box({0.1, 0.15, 0.26}, {-0.38, 1.27, z}, seat, {.r = 0.04})}; };
  part("seatR", chair(0.42)); part("seatL", chair(-0.42));
  for (int s : {-1, 1}) { const double z = s * 0.79; const std::string n = s > 0 ? "right" : "left"; part(n, {box({1.42, 0.62, 0.07}, {0.32, 0.68, z}, paint), box({1.42, 0.05, 0.12}, {0.32, 1.0, z - s * 0.04}, trim), box({0.1, 1.45, 0.09}, {-0.44, 1.08, z}, trim), bar({1.0, 1.0, z * 0.96}, {0.42, 1.79, z * 0.88}, 0.07, trim), box({0.28, 0.035, 0.07}, {0.05, 0.86, z - s * 0.06}, steel, {.r = 0.01})}); if (s > 0) part(n, {box({1.2, 0.62, 0.07}, {-1.08, 0.68, z}, paint), box({1.2, 0.05, 0.12}, {-1.08, 1.0, z - s * 0.04}, trim), mesh(boxGeo(2.5, 0.76, 0.01), glassMat, {-0.4, 1.4, z})}); }
  if (!o.hide.count("left")) {                                         // kerb side: the front window slides, the rear door opens
    N pane = group(); pane->dynamic = true; Tex drops = tex(512, 400, [](Canvas& c) { rng q(4); for (int i = 0; i < 90; i++) { double x = q() * 512, y = q() * 400, s = 2 + q() * 5; c.fillStyle("rgba(210,232,246,.55)"); c.beginPath(); c.ellipse(x, y, s * 0.7, s, 0, 0, 2 * PI); c.fill(); if (i % 4 == 0) { c.fillStyle("rgba(210,232,246,.28)"); c.fillRect(x - 1.5, y - 60, 3, 60); } } });
    pane->add(mesh(boxGeo(1.36, 0.78, 0.01), glassMat, {0.3, 1.4, -0.79})); N wet = mesh(planeGeo(0.95, 0.72), surf("#ffffff", {.pattern = Pat::None, .map = drops, .blend = Blend::Alpha, .depthWrite = false, .unlit = true}), {0.1, 1.38, -0.78}); wet->cast = false; pane->add(wet); cab->add(pane); w->tick([=](double t, World&) { pane->pos = {0, o.window ? -0.7 * clamp(o.window(t)) : 0, 0}; });
    N door = group(); door->dynamic = true; door->pos = {-0.5, 0, -0.79}; for (auto& q : {box({1.14, 0.62, 0.07}, {-0.57, 0.68, 0}, paint), box({1.14, 0.05, 0.12}, {-0.57, 1.0, 0.04}, trim), box({0.05, 0.8, 0.06}, {-0.05, 1.4, 0}, trim), box({1.1, 0.05, 0.06}, {-0.57, 1.76, 0}, trim), mesh(boxGeo(1.05, 0.72, 0.01), glassMat, {-0.57, 1.38, 0})}) door->add(q); cab->add(door); w->tick([=](double t, World&) { door->rot = euler(0, o.door ? -1.15 * clamp(o.door(t)) : 0, 0); });
  }
  part("dash", {box({0.36, 0.22, 1.5}, {0.92, 0.92, 0}, trim, {.r = 0.05}), box({0.3, 0.12, 0.44}, {0.84, 1.05, 0.42}, dark, {.r = 0.04}), box({0.9, 0.06, 1.5}, {1.55, 0.92, 0}, paint, {.r = 0.03}), box({0.05, 0.05, 1.3}, {0.45, 1.77, 0}, trim)});
  part("dash", {decal(tex(360, 110, [](Canvas& c) { c.fillStyle("#10131f"); c.fillRect(0, 0, 360, 110); for (int k : {0, 1}) { double x = 90 + k * 180; c.strokeStyle("#ffc877"); c.lineWidth(6); c.beginPath(); c.arc(x, 62, 42, PI * 0.8, PI * 2.2); c.stroke(); line(c, {{x, 62}, {x + (k ? 26. : -18.), 36}}, Rgba("#ff6b4a"), 6); } }), 0.36, 0.1, {0.685, 1.06, 0.42}, {.rot = {0, -PI / 2, 0}, .emit = 1, .local = true})});
  N wheel = group(); wheel->dynamic = true; Mat rim = surf("#2a2d40", {.pattern = Pat::None, .rough = 0.5, .local = true}); wheel->add(mesh(torusGeo(0.17, 0.017, 12, 40), rim)); for (double a : {0., PI, -PI / 2}) wheel->add(bar({0, 0, 0}, {std::cos(a) * 0.17, std::sin(a) * 0.17, 0}, 0.026, rim)); wheel->add(mesh(cylinderGeo(0.05, 0.05, 0.03, 20), rim, {}, euler(PI / 2, 0, 0)));
  const quat tilt = quat::axis({0, 1, 0}, -PI / 2) * quat::axis({1, 0, 0}, -0.45); wheel->pos = RIM; part("wheel", {wheel}); w->tick([=](double t, World&) { wheel->rot = tilt * quat::axis({0, 0, 1}, o.wheel ? o.wheel(t) : 0); });
  r.lever = group(); r.lever->dynamic = true; r.lever->pos = {0.38, 0.6, 0.02}; r.lever->add(bar({0, 0, 0}, {0, 0.24, 0}, 0.03, steel, true)); r.lever->add(mesh(sphereGeo(0.045, 16, 12), dark, {0, 0.27, 0})); cab->add(r.lever); cab->add(box({0.7, 0.2, 0.2}, {0.2, 0.5, 0}, trim, {.r = 0.03}));
  if (o.meter && !o.hide.count("dash")) {                              // red digits, redrawn when the fare changes
    cab->add(box({0.1, 0.13, 0.28}, {0.78, 1.1, 0.02}, dark, {.r = 0.02})); N show = decal(tex(220, 90, [&](Canvas& c) { digits(c, "0"); }), 0.23, 0.094, {0.727, 1.1, 0.02}, {.rot = {0, -PI / 2, 0}, .emit = 1.3, .local = true}); show->dynamic = true; cab->add(show); Tex t0 = show->mat->s.map; auto last = std::make_shared<int>(-1);
    w->tick([=](double t, World&) { int f = int(o.fare + o.rate * t); if (f == *last) return; *last = f; t0->c.clear(); digits(t0->c, std::to_string(f)); t0->dirty = true; });
  }
  r.frame = group(); r.frame->add(mesh(roundBoxGeo(0.46, 0.3, 0.05, 0.022), dark, {0, 0, -0.027})); r.glass = mesh(roundBoxGeo(0.42, 0.26, 0.006, 0.003), surf("#1b2233", {.pattern = Pat::None, .rough = 0.2, .env = 0.15, .local = true}), {0, 0, 0.002}); r.frame->add(r.glass); r.frame->dynamic = true; r.frame->pos = MIRROR; r.frame->rot = viral::basis(normalize(cross(vec3{0, 1, 0}, viral::aim({-0.6, 1.42, 0}, MIRROR, {-2, 1.3, 0}))), {0, 1, 0}, {-1, 0, 0}); w->add(r.frame); r.frame->visible = !o.hide.count("mirror");
  if (!o.hide.count("mirror")) { N stem = bar(MIRROR + vec3{0.03, 0.12, 0}, {0.5, 1.79, 0}, 0.02, dark); cab->add(stem); r.behind = {stem}; }
  w->add(cab);
  w->lamps = {{{0.62, 1.18, 0.3}, hex("#ffb766"), 0.42, 2.4}, {{-0.2, 1.5, -0.95}, hex("#7fb4ff"), 0.5, 3}, {{-1.2, 1.55, -0.98}, hex("#8fc0ff"), 0.5, 2.6}, {{-0.7, 3.2, -4.6}, hex("#ffc98a"), 1.1, 7}, {{-7, 3, -5}, hex("#ffb866"), 2.6, 9}, {{8, 3, -5}, hex("#ffb866"), 2.6, 9}, {{3.5, 1, LANE}, hex("#fff0cc"), 1.6, 9}};
  Ride r2; r2.yaw = r.yaw; r2.z = r.z; const auto base = w->lamps; const Look L = w->look; const N frame = r.frame; const vec3 hang = MIRROR;
  w->tick([=](double t, World& q) { const double x = o.x(t), k = o.light ? clamp(o.light(t)) : 1; cab->pos = {x, 0, r2.z(t)}; cab->rot = euler(0, r2.yaw(t), 0); frame->pos = cab->pos + hang; for (size_t i = 0; i < base.size(); i++) { q.lamps[i].k = base[i].k * k; if (i < 3) q.lamps[i].at = cab->pos + cab->rot * base[i].at; if (i == 6) q.lamps[i].at = cab->pos + cab->rot * vec3{3.5, 1, 0}; } if (o.light) { q.look.amb.k = L.amb.k * k; q.look.sun.k = L.sun.k * k; q.look.side.k = L.side.k * k; q.look.bounce.k = L.bounce.k * k; } q.shelter.at = {x - 0.35, 1, LANE}; q.shelter.half = {1.5, 1.4, 0.82}; q.nearShadow = {{x, 0.6, LANE}, 9}; });
  auto sit = [&](const char* slot, vec3 at) { auto a = w->keep(std::make_shared<Actor>(slot, ActorOpt{.at = at, .base = PI / 2, .turn = 1, .h = 0.8, .seated = true, .armsFront = 0.3, .groundShadow = false})); cab->add(a->node); a->key({.t = 0, .dur = 0, .pose = "driveFront"}); return a; };
  if (o.chai) r.chai = sit("gus", {-0.05, 0.74, 0.42}); if (o.dara) { r.dara = sit("ivy", {-1.22, 0.74, -0.42}); r.dara->key({.t = 0, .dur = 0, .handL = vec2{-26, 176}, .handR = vec2{26, 178}}); }
  return r;
}
/** The camera rides along: places in cab space. */
struct Cam { double t; vec3 p, at; double fov = 42, move = 0, creep = 0; };
inline void shoot(Ride& r, std::vector<Cam> l, bool still = false) {
  std::vector<Stop> s; for (auto& c : l) s.push_back({.t = c.t, .p = c.p, .look = c.at, .fov = c.fov, .move = c.move, .creep = c.creep, .ease = "soft"});
  auto path = cameraPath(s); auto x = r.x, yaw = r.yaw, z = r.z; r.w->camera = [=](double t, Camera& c) { path(t, c); const double q = still ? 0 : t; const quat turn = euler(0, yaw(q), 0); c.pos = vec3{x(q), 0, z(q)} + turn * c.pos; c.rot = turn * c.rot; };
}
inline void hands(Actor& a, std::function<double(double)> turn = {}) { if (!turn) a.key({.t = 0, .dur = 0, .gripL = onRim(165), .gripR = onRim(15)}); else { viral::grip(a, false, 0, 5, [=](double t) { return onRim(165 - turn(t) * 57.3); }); viral::grip(a, true, 0, 5, [=](double t) { return onRim(15 - turn(t) * 57.3); }); } }
/** Her sign in shots 04, 19 and 24: the left brow (picture right, whoever wears it) goes up, one corner of the mouth follows. */
inline void herSmile(Actor& a, double t) { a.key({.t = t, .dur = 0.16, .ease = "back", .face = "smug", .brows = "raiseR", .browR = 9}); a.key({.t = t + 0.06, .dur = 0.18, .mouth = "smirk", .tilt = 4}); }
inline double glide(double a, double b, double t0, double t1, double t) { return lerp(a, b, ease(clamp((t - t0) / (t1 - t0)), "soft")); }
constexpr double PARKED = -0.9;                                         // here the sign stands behind the front kerb window
/** Dara on the pavement beside the front kerb window. */
inline std::shared_ptr<Actor> outside(Ride& r, vec3 at) { viral::inFront("relaxed", "LR"); viral::inFront("point", "LR"); auto a = r.w->keep(std::make_shared<Actor>("ivy", ActorOpt{.at = at, .base = 0, .turn = 1, .h = 0.8, .armsFront = 0.3})); r.cab->add(a->node); return a; }
/** Two wipers on the windscreen. */
inline void wipers(Ride& r) { Mat m = surf("#14161f", {.pattern = Pat::None, .local = true}); for (double z : {-0.1, 0.55}) { N g = group(); g->dynamic = true; g->pos = {0.96, 1.02, z}; g->add(bar({0, 0, 0}, {-0.2, 0.55, 0}, 0.018, m)); r.cab->add(g); r.w->tick([=](double t, World&) { g->rot = euler(-0.75 * std::sin(t * 4.2), 0, 0); }); } }
