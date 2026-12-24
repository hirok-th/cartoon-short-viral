// s24: one take into the rear-view mirror. The picture in the glass is made with a reflected camera; storyboard.json marks the shot "mirror": true.
#include "set.h"
std::shared_ptr<World> s24Shot() {
  auto x = [](double t) { return 6 + 7 * t; }; auto r = ride({.x = x, .hide = {"seatL"}, .scarf = true}); auto& w = *r.w;
  constexpr double TURN0 = 1.8, TURN1 = 2.55;
  // she lifts her face: his voice comes out of her mouth
  r.dara->key({.t = 0, .dur = 0, .face = "nervous", .pitch = 0.5, .eyes = "down"}).key({.t = 0.12, .dur = 0.24, .ease = "back", .pitch = 0, .eyes = "wideBig", .brows = "worry", .gaze = vec2{0, 0}}); viral::speak(*r.dara, "s24", "dara", "gasp"); r.dara->live(w);
  hands(*r.chai); herSmile(*r.chai, 2.62); r.chai->key({.t = 2.5, .dur = 0.1, .gaze = vec2{0, 0}}); viral::speak(*r.chai, "s24", "chai", "smirk"); r.chai->live(w);
  const vec3 P0{-0.72, 1.47, 0.02}, P1{-0.44, 1.5, 0.03}; const vec3 toHer = viral::aim(P0, MIRROR, HEAD_P), toHim = viral::aim(P1, MIRROR, HEAD_D + vec3{0, -0.03, 0});
  auto plane = [=](double t) { const vec3 n = normalize(mix(toHer, toHim, ease(clamp((t - TURN0) / (TURN1 - TURN0)), "soft"))); return viral::Plane{vec3{x(t), 0, LANE} + MIRROR, n}; };
  viral::arm(w, r.cab, "#5fb2e0", {0.18, 1.12, 0.5}, [=](double t) { const double u = smoothstep(1.35, TURN0, t) - smoothstep(TURN1, 3.0, t); return mix(vec3{0.42, 1.12, 0.34}, MIRROR + vec3{-0.05, -0.16, 0.13 - 0.03 * smoothstep(TURN0, TURN1, t)}, u); });
  shoot(r, {{0, P0, MIRROR, 36}, {2.7, P1, MIRROR, 36, 1.0}});
  std::vector<N> hide = r.behind; viral::mirror(w, r.frame, r.glass, plane, hide); return r.w;
}
