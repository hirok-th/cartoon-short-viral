// The two people and the place of "The ice that never melts". Every shot uses this file.
#pragma once
#include "viral.h"
using namespace rk;

// ------------------------------------------------------------------ people. Clothes: origin at the neck, everything outside the torso is cut away
inline double chest(double yaw) { return clamp(yaw, -1.1, 1.1) * 46; }
/** Auntie Noi: plum blouse, cream apron with a pocket, hair up in a bun. */
inline people::Cast noi() {
  using namespace people; Cast c; c.body = {.wt = 58, .wm = 78, .wb = 84, .h = 196, .cr = 0.66, .ch = 0.18, .col = "#8d3f6d"}; c.legs = 208; c.cut = {{{1.8, -22}, {2.4, 12}, {1.3, 30}, {1.6, -24}, {0.9, 6}}}; c.eyeY = 3; c.mouthY = 4;
  Hair h; h.on = true; h.col = "#4a4350"; h.dark = "#2a2531"; h.hi = "#7d7488"; h.volume = 5; h.top = 6;
  h.line = {{-175, 60}, {-130, 56}, {-100, 40}, {-86, 24}, {-74, 0}, {-60, -30}, {-38, -52}, {-10, -62, 1}, {14, -50}, {40, -44}, {62, -26}, {76, 2}, {86, 24}, {100, 40}, {130, 56}, {175, 60}};
  Lock bun; bun.behind = true; bun.sway = 0.4; bun.p = {{-30, -90, 0}, {-42, -112, 0}, {-27, -134, 0}, {2, -140, 0}, {31, -133, 0}, {43, -110, 0}, {32, -90, 0}}; h.locks.push_back(bun);
  h.strands = {{{-10, -62, 40}, {-36, -84, 20}, {-62, -70, 0}}, {{-6, -64, 40}, {10, -96, 20}, {30, -98, 0}}, {{6, -56, 60}, {44, -74, 30}, {74, -52, 0}}}; c.hair = h;
  c.outfit = [](Canvas& k, const Body& b, double yaw) { const double x = chest(yaw), H = b.h; const Rgba ink(INK), seam("#5c2446"); weave(k, b, seam, Rgba("#b8649a"), 11);
    for (int s : {-1, 1}) piece(k, [&] { poly(k, {{x, 30}, {x + s * 34, -18}, {x + s * 40, 12}, {x + s * 16, 40}}); }, Rgba("#a5507f"), ink, 1.1, 2.2);
    piece(k, [&] { curve(k, {{x * 0.9 - 40, 64, 1}, {x * 0.9 + 40, 64, 1}, {x * 0.9 + 52, H * 0.6}, {x * 0.9 + 60, H + 30, 1}, {x * 0.9 - 60, H + 30, 1}, {x * 0.9 - 52, H * 0.6}}); }, Rgba("#f3e6c8"), ink, 1.2, 2.8);
    for (int s : {-1, 1}) penStroke(k, {{x * 0.9 + s * 38, 66}, {x + s * 32, 26}, {x + s * 27, -8}}, Rgba("#f3e6c8"), 6.5, 0.8);
    piece(k, [&] { poly(k, {{x * 0.9 - 26, H * 0.62}, {x * 0.9 + 26, H * 0.62}, {x * 0.9 + 23, H * 0.86}, {x * 0.9 - 23, H * 0.86}}); }, Rgba("#ead5a6"), ink, 0.9, 1.6); line(k, {{x * 0.9 - 24, H * 0.65}, {x * 0.9 + 24, H * 0.65}}, Rgba("#b98f4a"), 1.6, false);
    line(k, {{-120, H * 0.53}, {x * 0.9, H * 0.55}, {120, H * 0.53}}, Rgba("#d9bf88"), 5); };
  c.extra = [](Canvas& k, double yaw, double pitch) { for (int s : {-1, 1}) { vec3 p = turnHead({s * 92.0, 40, 30}, yaw, pitch); if (p.z > 6) ell(k, p.x, p.y, 5, 6.5, 0, bothInk(Rgba("#58c7b4"), Rgba(INK), 3)); } };
  return c;
}
/** Mek, about eight: yellow raincoat with the hood down, black hair cut round a bowl. */
inline people::Cast mek() {
  using namespace people; Cast c; c.body = {.wt = 54, .wm = 70, .wb = 86, .h = 176, .cr = 0.5, .ch = 0.1, .col = "#f5c52e"}; c.legs = 150; c.eyeS = 1.14; c.eyeX = 31; c.eyeY = 6; c.browTop = -28; c.cut = {{{1.3, 10}, {1.6, -30}, {1.8, 20}, {1.2, 14}, {0.9, 30}}};
  Hair h; h.on = true; h.col = "#2b2a36"; h.dark = "#15141d"; h.hi = "#565872"; h.volume = 8; h.top = 8;
  h.line = {{-175, 40}, {-120, 38}, {-92, 26}, {-74, 14, 1}, {-68, -18}, {-52, -34}, {-30, -29}, {-12, -38}, {8, -30}, {30, -37}, {52, -30}, {68, -18}, {74, 14, 1}, {92, 26}, {120, 38}, {175, 40}};
  Lock tuft; tuft.sway = 1; tuft.p = {{-12, -104, 0, 1}, {-20, -128, 0}, {-4, -140, 0, 1}, {2, -122, 0}, {20, -134, 0, 1}, {14, -104, 0, 1}}; h.locks.push_back(tuft);
  h.strands = {{{-30, -98, 0}, {-36, -66, 0}, {-34, -40, 0}}, {{0, -102, 0}, {2, -70, 0}, {-2, -44, 0}}, {{30, -98, 0}, {38, -66, 0}, {34, -44, 0}}}; c.hair = h;
  c.outfit = [](Canvas& k, const Body& b, double yaw) { const double x = chest(yaw), H = b.h; const Rgba ink(INK), seam("#b17a10"); weave(k, b, seam, Rgba("#ffe37a"), 4, 0.6);
    piece(k, [&] { curve(k, {{-70, -24, 1}, {70, -24, 1}, {58, 22}, {x + 16, 40}, {x - 16, 40}, {-58, 22}}); }, Rgba("#e2a91f"), ink, 1.3, 3); penStroke(k, {{-46, 10}, {x, 26}, {46, 10}}, seam, 2.2, 0.2);
    penStroke(k, {{x, 40}, {x * 0.95, H * 0.6}, {x * 0.9, H + 10}}, seam, 3, 0.8); for (int i = 0; i < 3; i++) button(k, x * 0.95 + 9, H * (0.36 + i * 0.2), 5, Rgba("#fff3c4"));
    for (int s : {-1, 1}) piece(k, [&] { poly(k, {{x * 0.8 + s * 50, H * 0.64}, {x * 0.8 + s * 20, H * 0.64}, {x * 0.8 + s * 22, H * 0.76}, {x * 0.8 + s * 50, H * 0.76}}); }, Rgba("#eab525"), seam, 0.8, 1.6);
    };
  return c;
}

// ------------------------------------------------------------------ the place: a lane behind the market, shortly before the lamps win against the sky
constexpr vec3 HUB{0.05, 1.04, 0.2}; constexpr double CRANK = 0.1;       // the wheel that turns the ice
constexpr vec3 ICE{0.36, 1.2, 0.02};
inline double turnOf(double t) { return -t * 2 * PI * 0.85; }
inline vec3 handle(double t) { const double a = turnOf(t); return HUB + vec3{std::cos(a) * CRANK, std::sin(a) * CRANK, 0.07}; }

struct Place { std::shared_ptr<World> w; N ice, eye; };
/** cranks: until when the wheel turns. eye(t): how far the eye in the ice is open, 0..1. */
inline Place lane(double cranks = 1e9, std::function<double(double)> eye = {}, std::function<vec3(double)> look = {}) {
  Place q; auto w = q.w = std::make_shared<World>("dusk"); World& W = *w; W.look.interior = false; breathe(W, {.place = "city", .time = "dusk", .weather = "clear", .strength = 0.5});
  Mat plaster = surf("#d98e6a", {.grime = 0.35}), blue = surf("#5b8fae", {.grime = 0.3}), stone = surf("#9b8f94", {.pattern = Pat::Paving, .w = 0.55, .h = 0.4}), teak = surf("#8c5233", {.pattern = Pat::Planks, .w = 1.3, .h = 0.12}), shutter = surf("#3f7f77", {.pattern = Pat::Siding, .w = 2, .h = 0.09}), dark = surf("#3b2f3a"), steel = surf("#aeb9c4", {.pattern = Pat::Metal, .rough = 0.35, .env = 0.15}), red = surf("#d5432f"), cream = surf("#f4e4c1");
  N s = group();
  s->add(box({16, 0.2, 14}, {0, -0.1, 0}, stone)); s->add(box({16, 0.07, 0.35}, {0, 0.03, -2.45}, surf("#77707c")));
  s->add(wall(-7, 0.4, 0, 5.4, -2.7, {{-3.2, 0, -1.9, 2.3}, {-1.3, 0.85, 0.1, 2.35}}, 0.3, plaster)); s->add(wall(0.4, 7, 0, 5, -2.7, {{0.9, 0, 3.1, 2.5}}, 0.3, blue)); s->add(box({16, 6, 0.2}, {0, 3, -3.15}, dark));
  s->add(box({2.2, 2.5, 0.05}, {2.0, 1.25, -2.86}, shutter)); s->add(box({1.3, 2.3, 0.06}, {-2.55, 1.15, -2.9}, teak)); s->add(box({1.36, 1.5, 0.04}, {-0.6, 1.6, -2.95}, surf("#ffcf7a", {.emit = 0.9})));      // shutter, door, a lit window
  for (double x : {-1.3, -0.6, 0.1}) s->add(box({0.06, 1.56, 0.1}, {x, 1.6, -2.74}, teak)); for (double y : {0.85, 1.75, 2.35}) s->add(box({1.5, 0.06, 0.12}, {-0.6, y, -2.72}, teak));
  s->add(box({0.12, 5.4, 0.12}, {0.4, 2.7, -2.62}, cream)); s->add(awning({.x = 0.7, .w = 2.7, .y = 2.95})); s->kids.back()->pos.z = -2.66;
  for (double x : {-4.4, -3.9, 3.6, 4.1}) { s->add(mesh(cylinderGeo(0.2, 0.15, 0.34, 16), surf("#b5573a"), {x, 0.17, -2.1})); s->add(mesh(icoGeo(0.36, 2), surf("#4f8a4a", {.pattern = Pat::Speckle}), {x, 0.62, -2.1})); }
  std::vector<vec3> cable; for (int i = 0; i <= 12; i++) { double u = i / 12.0; cable.push_back({lerp(-3.4, 3.4, u), 3.15 - 0.55 * std::sin(PI * u), lerp(-2.4, -0.7, u)}); } s->add(mesh(tubeGeo(cable, 0.012, 6), dark));
  for (int i = 1; i < 12; i += 2) { vec3 p = cable[size_t(i)]; s->add(mesh(sphereGeo(0.075, 14, 10), surf("#ffd98c", {.emit = 1.5}), p - vec3{0, 0.09, 0})); }
  // the cart
  s->add(box({1.8, 0.5, 0.66}, {0, 0.56, 0}, red, {.r = 0.02})); s->add(box({1.92, 0.05, 0.78}, {0, 0.835, 0}, teak, {.r = 0.015})); s->add(box({1.6, 0.3, 0.02}, {0, 0.57, 0.335}, cream));
  s->add(decal(tex(640, 120, [](Canvas& c) { c.fillStyle("#f4e4c1"); c.fillRect(0, 0, 640, 120); for (int i = 0; i < 9; i++) { double x = 40 + i * 70; c.fillStyle(i % 2 ? "#3f9fc4" : "#d5432f"); c.beginPath(); c.moveTo(x - 24, 34); c.lineTo(x + 24, 34); c.lineTo(x, 100); c.closePath(); c.fill(); c.fillStyle("#ffffff"); c.beginPath(); c.arc(x, 34, 23, PI, 2 * PI); c.fill(); } }), 1.56, 0.28, {0, 0.57, 0.348}));
  for (double x : {-0.55, 0.55}) { s->add(mesh(torusGeo(0.27, 0.035, 10, 32), dark, {x, 0.3, 0.42})); for (int i = 0; i < 6; i++) { double a = i * PI / 3; s->add(bar({x, 0.3, 0.42}, {x + std::cos(a) * 0.26, 0.3 + std::sin(a) * 0.26, 0.42}, 0.02, cream)); } }
  const char* syrup[] = {"#e23b4e", "#3fae5a", "#f0a02c", "#7c4bb0"}; for (int i = 0; i < 4; i++) { double x = 0.62 + (i % 2) * 0.15, z = -0.18 + (i / 2) * 0.19; s->add(mesh(cylinderGeo(0.05, 0.055, 0.2, 16), surf(syrup[i], {.rough = 0.2, .env = 0.2}), {x, 0.96, z})); s->add(mesh(cylinderGeo(0.02, 0.03, 0.07, 12), cream, {x, 1.09, z})); }
  s->add(bar({-0.8, 0.86, -0.25}, {-0.8, 2.35, -0.25}, 0.035, cream, true)); s->add(mesh(coneGeo(1.35, 0.42, 10, true), surf("#2f9d8f", {.side = Side::Double}), {-0.35, 2.5, -0.1}));
  // the ice machine
  for (double x : {-0.22, 0.22}) s->add(box({0.045, 0.72, 0.07}, {ICE.x + x, 1.22, ICE.z - 0.04}, steel, {.r = 0.01})); s->add(box({0.52, 0.06, 0.12}, {ICE.x, 1.56, ICE.z - 0.04}, steel, {.r = 0.015})); s->add(box({0.46, 0.035, 0.32}, {ICE.x, 1.035, ICE.z}, steel)); s->add(bar({ICE.x, 1.38, ICE.z}, {ICE.x, 1.56, ICE.z}, 0.04, dark, true));
  s->add(bar({HUB.x, HUB.y, HUB.z - 0.14}, {ICE.x - 0.2, HUB.y, HUB.z - 0.14}, 0.04, steel, true)); s->add(mesh(latheGeo({{0.02, 0}, {0.05, 0.005}, {0.075, 0.05}, {0.125, 0.085}, {0.115, 0.085}, {0.03, 0.03}}, 24), surf("#e8f0f4", {.rough = 0.3, .side = Side::Double}), {ICE.x, 0.862, 0.08}));
  w->add(bake(s));
  N wheel = group(); wheel->dynamic = true; wheel->pos = HUB; wheel->add(mesh(torusGeo(CRANK + 0.03, 0.014, 8, 30), dark)); for (int i = 0; i < 3; i++) { double a = i * 2 * PI / 3; wheel->add(bar({0, 0, 0}, {std::cos(a) * (CRANK + 0.03), std::sin(a) * (CRANK + 0.03), 0}, 0.02, dark)); } wheel->add(bar({CRANK, 0, 0}, {CRANK, 0, 0.09}, 0.03, teak, true)); wheel->add(bar({0, 0, -0.16}, {0, 0, 0.02}, 0.035, steel, true)); w->add(wheel);
  q.ice = mesh(roundBoxGeo(0.3, 0.27, 0.27, 0.03), surf("#7fd0f0", {.pattern = Pat::None, .rough = 0.12, .env = 0.35, .opacity = 0.8, .local = true} ), ICE); q.ice->dynamic = true; w->add(q.ice);
  // the eye: ball, iris, two lids that slide apart
  q.eye = group(); q.eye->dynamic = true; Mat black = surf("#2a2030", {.pattern = Pat::None, .unlit = true}); N ball = mesh(circleGeo(0.075, 40), black, {0, 0, 0}), white = mesh(circleGeo(0.068, 40), surf("#fdf6e2", {.pattern = Pat::None, .emit = 0.25}), {0, 0, 0.002}), iris = mesh(circleGeo(0.036, 32), surf("#e0722c", {.pattern = Pat::None, .emit = 0.35}), {0, 0, 0.004}), pupil = mesh(circleGeo(0.019, 24), black, {0, 0, 0.006}), spark = mesh(circleGeo(0.009, 16), surf("#ffffff", {.pattern = Pat::None, .unlit = true}), {0.012, 0.014, 0.008});
  for (auto& n : {ball, white, iris, pupil, spark}) { n->cast = false; q.eye->add(n); } q.eye->pos = ICE + vec3{0, 0, 0.142}; w->add(q.eye);
  // shavings fall from the blade into the bowl
  N snow = group(); snow->dynamic = true; Mat flake = surf("#ffffff", {.pattern = Pat::None, .emit = 0.25}); for (int i = 0; i < 26; i++) { N f = mesh(icoGeo(0.009 + 0.004 * (i % 3), 1), flake); f->cast = false; snow->add(f); } w->add(snow);
  N heap = mesh(sphereGeo(0.1, 20, 12, 0, 2 * PI, 0, PI / 2), flake, {ICE.x, 0.925, 0.08}); heap->dynamic = true; w->add(heap);
  w->tick([=](double t, World&) {
    const double c = std::min(t, cranks); wheel->rot = euler(0, 0, turnOf(c)); q.ice->rot = euler(0, 0.05 * std::sin(turnOf(c)), 0);
    for (int i = 0; i < 26; i++) { const double born = i * 0.02, u = std::fmod(t + 0.52 - born, 0.52) / 0.52; Node& f = *snow->kids[size_t(i)]; f.visible = t - u * 0.52 < cranks; f.pos = {ICE.x + 0.06 * std::sin(i * 12.9), 1.02 - 0.1 * u * u, 0.08 + 0.04 * std::cos(i * 7.3)}; }
    heap->scl = {1, 0.45 + 0.12 * c, 1}; const double k = eye ? clamp(eye(t)) : 0; q.eye->visible = k > 0.02; q.eye->scl = {1, std::max(0.03, k), 1}; const vec3 g = look ? look(t) : vec3{0, 0, 0}; iris->pos = {g.x, g.y, 0.004}; pupil->pos = {g.x, g.y, 0.006}; spark->pos = {g.x + 0.012, g.y + 0.014, 0.008};
  });
  w->lamps = {{{-0.6, 2.2, 0.7}, hex("#ffbf6e"), 1.0, 6}, {{1.7, 2.3, 0.4}, hex("#ffb060"), 0.9, 6}, {{-0.6, 1.6, -2.3}, hex("#ffc87a"), 0.8, 4}}; W.look.face.cast = "#e8cfc0"; w->nearShadow = {{0.2, 0.6, 0}, 6};
  viral::recast("gus", noi()); viral::recast("leo", mek()); return q;
}
inline std::shared_ptr<Actor> auntie(World& w) { viral::inFront("relaxed", "R"); auto a = w.keep(std::make_shared<Actor>("gus", ActorOpt{.at = {-0.45, 0, -0.6}, .armsFront = 0.95, .h = 1.08})); w.add(a->node); return a; }
inline std::shared_ptr<Actor> boy(World& w, vec3 at) { auto a = w.keep(std::make_shared<Actor>("leo", ActorOpt{.at = at, .base = -0.5, .h = 0.8})); w.add(a->node); return a; }
