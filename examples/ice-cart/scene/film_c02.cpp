// c02: close on Noi. The wheel stops on her last word.
#include "set.h"
std::shared_ptr<World> c02Shot() {
  auto q = lane(2.0); auto& w = *q.w;
  auto a = auntie(w); a->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed", .yaw = 0.25, .tilt = 2}); viral::grip(*a, true, 0, 3.2, [](double t) { return handle(std::min(t, 2.0)); });
  a->key({.t = 0.25, .dur = 0.16, .yaw = 0.4, .tilt = 5}).key({.t = 1.1, .dur = 0.18, .yaw = 0.15, .tilt = -2}).key({.t = 1.9, .dur = 0.12, .eyes = "sly", .brows = "raiseR"}).key({.t = 2.0, .dur = 0.2, .gaze = vec2{0.95, 0.1}, .lean = 5}); a->blink({0.9, 1.88}); viral::speak(*a, "c02", "noi", "smirk"); a->live(w);
  w.camera = cameraPath({{.t = 0, .p = {0.35, 1.45, 2.1}, .look = vec3{-0.2, 1.3, -0.4}, .fov = 44, .creep = 0.2}}); return q.w;
}
