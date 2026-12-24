// r03: autumn. Leaves on the rail, the broom takes them. Up to the window: still no expression.
#include "set.h"
std::shared_ptr<World> r03Shot() {
  auto w = std::make_shared<World>("cityDay"); w->sun({0.5, 0.75, 0.7}); breathe(*w, {.place = "forest", .time = "day", .strength = 0.45}); viral::bright(*w, 0.75); w->look.amb = {"#9aa6ff", 0.95}; viral::recast("gus", din());
  land(*w, {.from = -30, .to = 70, .autumn = true, .hill = [](double x, double z) { return 0.4 + 20 * smoothstep(-8, -48, z) * (0.8 + 0.2 * std::sin(x * 0.07 + 0.6)); }, .leaves = 5200});
  auto e = engine("#1d6266", "#1a2c50", "#23465f", true); w->add(e.node); auto x = [](double t) { return 7.5 * t; }; roll(*w, e, x);
  { rng r(3); const std::vector<const char*> c{"#e8641e", "#f29a1f", "#d43a22", "#f4c22d"}; for (int i = 0; i < 150; i++) { const double at = r() * 3.6 - 0.4, vz = (0.8 + 2.2 * r()) * (r() < 0.8 ? 1 : -1), vy = 1.6 + 2.2 * r(), s = 0.05 + 0.05 * r(), sp = 4 + 9 * r(); N l = mesh(leafGeo(), surf(c[size_t(i) % 4], {.pattern = Pat::None, .ink = 0, .side = Side::Double, .local = true})); l->scl = {s * 1.3, s * 1.3, s * 1.3}; l->dynamic = true; w->add(l);
      w->tick([=](double t, World&) { const double a = t - at; l->visible = a > 0 && a < 1.1; if (a <= 0) return; l->pos = {x(at) + 4.05 + 3.5 * a, std::max(0.18, 0.4 + vy * a - 3.6 * a * a), 0.72 + vz * a}; l->rot = euler(a * sp, a * 3, a * sp * 0.7); }); } }    // thrown aside by the broom
  auto a = person(*w, e.node, "gus", {WINDOW.x, FLOOR + 0.12, 0.8}, 0); a->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0.8, 0}, .yaw = 0.45}).key({.t = 1.5, .dur = 0.1, .gaze = vec2{-0.35, 0}}).key({.t = 1.56, .dur = 0.22, .yaw = 0.3}); a->blink({1.52, 3.3}); viral::speak(*a, "r03", "din", "line"); viral::alive(*a, *w, {.wind = 0.95, .side = -1, .kicks = {{0.8, 0.5}, {1.6, 0.5}, {2.4, 0.5}, {3.2, 0.5}}});
  viral::arm(*w, e.node, "#efe4cc", {WINDOW.x + 0.2, 2.42, 0.92}, [](double) { return vec3{WINDOW.x + 0.34, 2.36, 1.14}; }, {}, "#ffffff");
  steam(*w, [=](double t) { return vec3{x(t) + 2.6, 3.75, 0}; }, 1.15, {1.5, 1.4, 0});
  auto path = cameraPath({{.t = 0, .p = {8.2, 0.8, 3.6}, .look = vec3{3.6, 1.1, 0.4}, .fov = 52}, {.t = 0.6, .p = {6.6, 0.85, 3.3}, .look = vec3{3.3, 1.1, 0.4}, .fov = 52, .move = 0.6, .ease = "linear"}, {.t = 1.3, .p = {0.1, 2.5, 5.0}, .look = vec3{-1.35, 2.6, 0.9}, .fov = 44, .move = 0.7, .creep = 0.1, .ease = "smoother"}, {.t = 2.75, .p = {-0.75, 2.7, 3.75}, .look = vec3{-1.6, 2.8, 0.9}, .fov = 42, .move = 0.5, .creep = 0.12, .ease = "smoother"}});
  w->camera = [=](double t, Camera& c) { path(t, c); c.pos.x += x(t); }; w->tick([=](double t, World& q) { q.nearShadow = {{x(t) + 0.5, 1, 0.3}, 13}; q.farShadow = {{x(t), 0, -20}, 110, 300}; }); 
  leafShade(*w, {-3, 2.6, 0.9}, 40, 5.2, 1.5, 0); glint(*w, [=](double t) { return vec3{x(t) + 3.35, 3.05, 0.2}; }, 0.5, 0.8);
  viral::reflections(*w, e.node, cylinderGeo(0.632, 0.632, 2.9, 40, true, 0.15, 1.15), {0.7, 2.05, 0}, euler(0, 0, -PI / 2), 7, x, 0.34); viral::reflections(*w, e.node, planeGeo(1.94, 0.86), {-1.75, 1.83, 1.034}, {}, 6, x, 0.07); viral::steamCut(*w, 0, 0.45, true); return w;
}
