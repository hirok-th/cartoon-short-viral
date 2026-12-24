// List of shots. Each one stands in its own film_<shot>.cpp as `std::shared_ptr<World> <shot>Shot()`, so changing it renders only that shot again.
// People, places and props shared by shots belong in set.h. Lengths come from story/storyboard.json through film_timing.txt.
#include "viral.h"
using namespace rk;

/** A first shot to replace. It also is what `viral.py doctor` renders. */
std::shared_ptr<World> hookShot() {
  auto w = std::make_shared<World>("cityDay"); w->sun({0.45, 0.85, -0.75}); breathe(*w, {.place = "city"}); w->add(cityStreet());
  auto a = w->keep(std::make_shared<Actor>("leo", ActorOpt{.at = {-1, WALK_Y, 7.4}, .base = PI})); w->add(a->node);
  a->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed"}).key({.t = 0.9, .dur = 0.08, .face = "notice", .gaze = vec2{0.9, 0}}).key({.t = 1.0, .dur = 0.18, .ease = "back", .yaw = 0.5});
  a->blink({0.86}); viral::speak(*a, "hook", "kai"); a->live(*w);
  w->nearShadow = {{-1, 0.5, 7}, 12}; w->camera = cameraPath({{.t = 0, .p = {-0.35, 1.45, 4.6}, .look = vec3{-0.95, 1.3, 7.4}, .fov = 60, .creep = 0.15}});
  return w;
}
RK_SCENE(film) { return joinShots({{"hook", 3, hookShot}}); }
