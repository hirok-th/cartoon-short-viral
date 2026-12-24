// r02: soft light on the maroon cab, so nothing competes with the white face and the black moustache. The rival points and laughs.
#include "set.h"
std::shared_ptr<World> r02Shot() {
  auto w = std::make_shared<World>("cityDay"); w->sun({0.55, 0.62, 0.8}); breathe(*w, {.place = "field", .time = "day", .strength = 0.8}); viral::bright(*w, 0.42); w->look.amb = {"#aeb0e6", 1.25}; w->look.sat = 0.86; w->look.face = {"#ffffff", "#b3aebf", 0.72, 0.26, "#2b2f55", "#b9b4d0"}; blueSky(*w); viral::recast("ivy", phloeng());
  land(*w, {.from = -50, .to = 16, .hill = [](double x, double z) { return 1.0 + 26 * smoothstep(-8, -60, z) * (0.75 + 0.25 * std::sin(x * 0.06)); }});
  auto e = engine("#7a2c3c", "#4a1c2e", "#8a7f96", false); w->add(e.node);
  auto a = person(*w, e.node, "ivy", {WINDOW.x - 0.02, FLOOR - 0.02, 0.8}, 0); a->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed", .gaze = vec2{0.9, 0.2}, .yaw = 0.35, .tilt = 4}).key({.t = 0.35, .dur = 0.14, .ease = "back", .face = "laugh", .pop = 0.8, .tilt = -6, .lean = -3});
  for (int i = 0; i < 9; i++) a->key({.t = 0.6 + i * 0.3, .dur = 0.15, .tilt = i % 2 ? -7.0 : 2.0, .pitch = i % 2 ? -0.12 : 0.02}); viral::speak(*a, "r02", "phloeng", "grin"); viral::alive(*a, *w, {.wind = 0.55, .side = -1, .kicks = {{0.4, 1.1}, {1.2, 0.5}, {1.8, 0.5}}});
  viral::arm(*w, e.node, "#4b2c6b", {WINDOW.x + 0.24, 2.44, 0.92}, [](double t) { const double k = ease(clamp((t - 0.2) / 0.22), "back"); return vec3{-1.2, 2.4, 1.1} + vec3{0.95, 0.34 + 0.05 * std::sin(t * 13) * clamp(t - 0.5), 0.35} * k; }, {}, "#ffffff");
  viral::arm(*w, e.node, "#4b2c6b", {WINDOW.x - 0.24, 2.42, 0.92}, [](double) { return vec3{WINDOW.x - 0.36, 2.35, 1.14}; }, {}, "#ffffff");
  steam(*w, [](double) { return vec3{2.6, 3.75, 0}; }, 1.0);
  w->nearShadow = {{-1.2, 2, 0.5}, 9}; w->farShadow = {{0, 0, -30}, 130, 320};
  w->camera = cameraPath({{.t = 0, .p = {0.9, 2.2, 6.6}, .look = vec3{-6.5, 2.2, 1.6}, .fov = 48}, {.t = 0.36, .p = {0.6, 2.25, 6.3}, .look = vec3{-1.0, 2.35, 0.9}, .fov = 46, .move = 0.36, .creep = 0.1, .ease = "out"}, {.t = 1.45, .p = {-0.55, 2.5, 4.4}, .look = vec3{-1.3, 2.7, 0.9}, .fov = 44, .move = 0.5, .creep = 0.14, .ease = "smoother"}}); 
  leafShade(*w, {-1.5, 2.5, 0.9}, 0.1, 9, 0.5, 0.45); auto cam = w->camera;
  viral::reflections(*w, e.node, cylinderGeo(0.632, 0.632, 2.9, 40, true, 0.15, 1.15), {0.7, 2.05, 0}, euler(0, 0, -PI / 2), 7, [=](double t) { Camera c; cam(t, c); return c.pos.x * 1.6; }, 0.3); viral::steamCut(*w, 3.5, 0.32, false); return w;
}
