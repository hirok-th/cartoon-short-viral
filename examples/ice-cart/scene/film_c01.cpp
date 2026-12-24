// c01: the camera glides in. Noi cranks, Mek waits for his bowl.
#include "set.h"
std::shared_ptr<World> c01Shot() {
  auto q = lane(); auto& w = *q.w;
  auto a = auntie(w); a->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .yaw = 0.3, .lean = 3}); viral::grip(*a, true, 0, 4, handle);
  a->key({.t = 1.3, .dur = 0.14, .gaze = vec2{0.9, 0.4}}).key({.t = 1.4, .dur = 0.22, .yaw = 0.55, .tilt = 4}).key({.t = 2.5, .dur = 0.14, .face = "smug"}); a->blink({0.8, 2.48}); viral::speak(*a, "c01", "noi"); a->live(w);
  auto b = boy(w, {1.02, 0, 0.5}); b->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "relaxed", .gaze = vec2{-0.8, -0.3}, .yaw = -0.5}).key({.t = 0.7, .dur = 0.18, .ease = "back", .tilt = -5, .handL = vec2{-105, 20}}).key({.t = 2.1, .dur = 0.2, .pose = "relaxed", .tilt = 3}); b->blink({1.5}); viral::speak(*b, "c01", "mek"); b->live(w);
  w.camera = cameraPath({{.t = 0, .p = {1.5, 1.75, 5.2}, .look = vec3{0.2, 1.15, 0}, .fov = 50}, {.t = 3.4, .p = {0.5, 1.4, 3.9}, .look = vec3{0.22, 1.12, 0}, .fov = 48, .move = 3.3, .ease = "soft"}}); return q.w;
}
