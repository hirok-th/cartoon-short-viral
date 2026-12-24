// c03: Mek leans to the ice. An eye opens inside it, looks at him, then at us.
#include "set.h"
std::shared_ptr<World> c03Shot() {
  auto open = [](double t) { return smoothstep(0.5, 0.72, t) * (1 - (smoothstep(1.5, 1.56, t) - smoothstep(1.6, 1.68, t))) ; };
  auto q = lane(0, open, [](double t) { const double k = smoothstep(2.6, 2.74, t); return vec3{lerp(0.026, 0, k), lerp(-0.012, -0.004, k), 0}; }); auto& w = *q.w;
  auto b = boy(w, {0.86, 0.16, 0.74}); b->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "relaxed", .gaze = vec2{-0.9, -0.1}, .yaw = -0.55, .lean = -4});
  b->key({.t = 0.66, .dur = 0.08, .face = "spot", .gaze = vec2{-1, -0.1}}).key({.t = 0.78, .dur = 0.14, .ease = "back", .face = "shock", .lean = 5, .pop = 1}).key({.t = 1.15, .dur = 0.2, .face = "nervous", .yaw = -0.35, .shake = 1}).key({.t = 2.72, .dur = 0.1, .eyes = "wideBig", .gaze = vec2{-0.2, 0}, .shake = 2}); viral::speak(*b, "c03", "mek", "wave"); b->live(w);
  w.add(box({0.5, 0.16, 0.4}, {0.9, 0.08, 0.72}, surf("#8c5233", {.pattern = Pat::Planks, .w = 0.5, .h = 0.08})));      // the crate he stands on
  w.camera = cameraPath({{.t = 0, .p = {0.9, 1.42, 2.9}, .look = vec3{0.68, 1.12, 0.3}, .fov = 44}, {.t = 3.3, .p = {0.8, 1.32, 2.6}, .look = vec3{0.68, 1.16, 0.3}, .fov = 42, .move = 2.6, .ease = "soft"}}); return q.w;
}
