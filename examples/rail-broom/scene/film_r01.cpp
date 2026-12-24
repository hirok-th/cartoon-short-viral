// r01: morning. Din plants a broom in front of the wheels, as if that were normal.
#include "set.h"
std::shared_ptr<World> r01Shot() {
  auto w = std::make_shared<World>("golden"); w->sun({0.62, 0.5, 0.75}); breathe(*w, {.place = "mountains", .time = "golden", .strength = 0.55}); viral::bright(*w, 0.42); w->look.amb = {"#7f8cff", 0.95}; blueSky(*w); viral::recast("gus", din());
  auto low = land(*w, {.from = -26, .to = 60, .hill = [](double x, double z) { return 1.0 + 30 * smoothstep(-8, -70, z) * (0.72 + 0.28 * std::sin(x * 0.05 + 1.2)); }, .second = false});
  auto e = engine("#1d6266", "#1a2c50", "#23465f", true); w->add(e.node);
  auto a = person(*w, e.node, "gus", {3.42, 1.28, 0.62}, PI / 2 - 0.9, 0.16); a->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gaze = vec2{0.5, 0.5}, .yaw = 0.35});
  auto drop = [](double t) { return 0.62 * (1 - ease(clamp((t - 0.55) / 0.3), "in")) + 0.03 * std::sin(PI * clamp((t - 0.85) / 0.16)); }; N b = e.broom; w->tick([=](double t, World&) { b->pos.y = 0.44 + drop(t); });
  viral::grip(*a, true, 0, 0.98, [=](double t) { return vec3{3.85, 1.6 + drop(t), 0.74}; }); viral::grip(*a, false, 0, 0.98, [=](double t) { return vec3{3.85, 1.28 + drop(t), 0.74}; });
  a->key({.t = 0.86, .dur = 0.08, .pop = 0.4}).key({.t = 1.0, .dur = 0.24, .pose = "hipsHands"}).key({.t = 1.04, .dur = 0.1, .gaze = vec2{0, 0}}).key({.t = 1.1, .dur = 0.2, .yaw = 0.3, .gaze = vec2{-0.35, 0}}).key({.t = 1.38, .dur = 0.12, .mouth = "smirk", .browR = 7}); a->blink({1.06, 2.9}); viral::alive(*a, *w, {.wind = 0.5, .side = -1, .kicks = {{0.86, 0.8}, {1.12, -0.9}}});
  steam(*w, [](double) { return vec3{2.6, 3.75, 0}; }, 1.1);
  w->nearShadow = {{1, 1, 0}, 14}; w->farShadow = {{0, 0, -30}, 130, 320};
  w->camera = cameraPath({{.t = 0, .p = {8.6, 3.4, 6.6}, .look = vec3{1.5, 2.25, 0}, .fov = 50}, {.t = 0.75, .p = {6.3, 2.7, 4.3}, .look = vec3{3.3, 2.15, 0.55}, .fov = 44, .move = 0.72, .creep = 0.12, .ease = "smoother"}, {.t = 2.2, .p = {5.7, 0.66, 2.9}, .look = vec3{3.4, 0.62, 0.6}, .fov = 43, .move = 0.55, .creep = 0.12, .ease = "smoother"}, {.t = 3.42, .p = {6.3, 1.3, 3.5}, .look = vec3{12, 2.2, 0.5}, .fov = 48, .move = 0.42, .ease = "in"}}); 
  leafShade(*w, {2.75, 2.5, 0.62}, 0.1, 9, 0.62, 0.42); glint(*w, [](double) { return vec3{1.8, 3.0, 0.2}; }, 1.3, 0.7); auto cam = w->camera;
  viral::reflections(*w, e.node, cylinderGeo(0.632, 0.632, 2.9, 40, true, 0.15, 1.15), {0.7, 2.05, 0}, euler(0, 0, -PI / 2), 7, [=](double t) { Camera c; cam(t, c); return c.pos.x * 1.6; }, 0.3);
  { Shape pool; for (int i = 0; i < 40; i++) { const double a = i * PI / 20; pool.lineTo(std::cos(a) * 2.7 * (1 + 0.12 * std::sin(3 * a + 1)), std::sin(a) * 0.85 * (1 + 0.16 * std::sin(2 * a) + 0.08 * std::sin(5 * a))); } N frame = group(), glass = mesh(shapeGeo(pool), surf("#3a5066", {.pattern = Pat::None, .rough = 0.1, .ink = 0, .env = 0.6})); glass->cast = false; frame->add(glass); w->add(frame);
    viral::mirror(*w, frame, glass, [](double t) { return viral::Plane{{4.2, 0.02, 2.5}, normalize(vec3{0.004 * std::sin(3.1 * t), 1, 0.005 * std::sin(2.3 * t + 1)})}; }, low, "#003000"); }    // the puddle gives the engine back
  return w;
}
