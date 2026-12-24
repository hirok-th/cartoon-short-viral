// "The broom in front of the train": two drivers, two engines and a railway in three kinds of light. Shows the bright look.
#pragma once
#include "viral.h"
using namespace rk; using viral::gloss; using viral::brass; using viral::matt;

// ------------------------------------------------------------------ people. Hats are drawn on the head ball, so they turn with it
/** A point of the hat: lon degrees round the head, y up is negative, r = distance from the axis. */
inline P2 on(double lon, double y, double r, double yaw, double pitch) { const double a = rad(lon); const vec3 p = people::turnHead({r * std::sin(a), y, r * std::cos(a)}, yaw, pitch); return {p.x, p.y}; }
inline Paint across(Canvas& c, double x0, double x1, const char* a, const char* m, const char* b) { Gradient g = c.createLinearGradient(x0, -170, x1, -60); g.addColorStop(0, Rgba(a)).addColorStop(0.5, Rgba(m)).addColorStop(1, Rgba(b)); return Paint(g); }

/** Din: round cheeks, navy cloth cap with brass goggles, orange scarf, grey waistcoat. Never hurries. */
inline people::Cast din() {
  using namespace people; Cast c; c.body = {.wt = 50, .wm = 60, .wb = 62, .h = 168, .cr = 0.62, .ch = 0.16, .col = "#efe4cc"}; c.legs = 205; c.eyeY = 8; c.mouthY = 6; c.browTop = -24; c.cut = {{{1.0, 20}, {1.2, -14}, {1.0, 38}, {0.8, 12}, {0.5, -8}}};
  c.outfit = [](Canvas& k, const Body& b, double yaw) { const double x = clamp(yaw, -1.1, 1.1) * 40, H = b.h; const Rgba ink(INK);
    for (int s : {-1, 1}) piece(k, [&] { poly(k, {{x + s * 8, 70}, {x + s * 40, 6}, {s * 90.0, 6}, {s * 90.0, H + 20}, {x * 0.9 + s * 2, H + 20}, {x * 0.95 + s * 2, 92}}); }, Rgba("#59647a"), ink, 1.2, 2.4);
    for (int s : {-1, 1}) for (int i = 0; i < 4; i++) line(k, {{x + s * (22 + i * 13), 60}, {x * 0.9 + s * (20 + i * 13), H + 10}}, Rgba("rgba(210,220,240,.35)"), 2, false);
    for (int i = 0; i < 3; i++) button(k, x * 0.95 + 10, 96 + i * 26, 5, Rgba("#f0b43a"));
    piece(k, [&] { curve(k, {{-52, -12, 1}, {52, -12, 1}, {56, 16}, {x, 36}, {-56, 16}}); }, Rgba("#f07a2a"), ink, 1.4, 3); viral::folds(k, b, yaw); };
  c.extra = [](Canvas& k, double yaw, double pitch) { const Rgba ink(INK); auto q = [&](double lon, double y, double r) { return on(lon, y, r, yaw, pitch); }; const double sd = viral::now.side;
    viral::faceLight(k, yaw, -32, "#f28a3a", 30);
    for (int i : {0, 1}) { const Pts tail = viral::strand({sd * (52 - 34 * i), 103.0 + 4 * i}, i ? 96 : 190, i ? 0.75 : 1, i * 1.7); Pts shade = tail; for (auto& a : shade) { a.x += viral::now.shade.x * 9; a.y += viral::now.shade.y * 9; } if (i) { curve(k, shade); paint(k, strokeInk(Rgba("rgba(20,20,50,.28)"), 26)); } viral::ribbon(k, tail, 25, 33, i ? "#f28e3c" : "#f07a2a", "#a23c14"); 
      for (int e : {6, 8}) { const auto a = tail[size_t(e)], b = tail[size_t(e) + 1]; const double L = std::max(1.0, std::hypot(b.x - a.x, b.y - a.y)), nx = -(b.y - a.y) / L * 13, ny = (b.x - a.x) / L * 13; line(k, {{a.x - nx, a.y - ny}, {a.x + nx, a.y + ny}}, Rgba("#ffe2b8"), 4.5, false); } }
    for (int s : {-1, 1}) for (int i = 0; i < 4; i++) { const P2 a = q(s * (62 + i * 11), -40, 101); if (people::turnHead({s * std::sin(rad(62 + i * 11)) * 98, 0, std::cos(rad(62 + i * 11)) * 98}, yaw, pitch).z > -20) viral::ribbon(k, viral::strand(a, 46 + 9 * (i % 2), 0.42, i * 0.9 + s, 90 - s * 12), 15, 1.5, "#6b4227", "#2f1a10", 1.2); }
    for (int s : {-1, 1}) if (people::turnHead({s * 98.0, 0, 5}, yaw, pitch).z > -45) piece(k, [&] { const P2 a = q(s * 66, -50, 101), b = q(s * 98, -50, 105), d = q(s * 98, 6, 103), e = q(s * 80, 12, 101); curve(k, {{a.x, a.y, 1}, {b.x, b.y, 1}, d, {e.x, e.y, 1}, q(s * 72, -18, 101)}); }, Rgba("#5b3827"), ink, 1.4, 3);
    // navy cloth cap: a full, slightly slouched crown, leather band, brass goggles on the front, short peak
    const double lag = -viral::now.kick * 3; Pts dome; for (int i = 0; i <= 18; i++) { const double a = PI + PI * i / 18.0; dome.push_back({std::cos(a) * (113 + 10 * std::pow(std::fabs(std::sin(2 * a)), 0.8)) - 14 * yaw * std::fabs(std::sin(a)) + lag * std::fabs(std::sin(a)), -44 + std::sin(a) * 100 + std::cos(a) * 4}); } dome.push_back({0, -34});
    const double tx = -16 * yaw + lag, ty = -143; ell(k, tx, ty - 2, 10, 8, 0, bothInk(Rgba("#22305c"), ink, 4));
    piece(k, [&] { curve(k, dome); }, across(k, -95, 95, "#5d78bd", "#354b8c", "#182450"), ink, 2.4, 6.5); curve(k, dome); clipped(k, [&] { for (double lon : {-62., -22., 22., 62.}) { const P2 lo = q(lon, -52, 108), mid = q(lon * 1.08, -100, 92); penStroke(k, {lo, mid, {tx, ty + 3}}, Rgba("rgba(12,18,48,.8)"), 3, 0.35); penStroke(k, {{lo.x - 4, lo.y}, {mid.x - 4, mid.y}, {tx - 2, ty + 4}}, Rgba("rgba(170,195,245,.28)"), 2.4, 0.35); } });
    Pts band; for (int i = 0; i <= 12; i++) band.push_back(q(-90 + 15 * i, -62, 110)); for (int i = 12; i >= 0; i--) band.push_back(q(-90 + 15 * i, -38, 112)); piece(k, [&] { poly(k, band); }, across(k, -100, 100, "#a8662f", "#7d4822", "#4c2a16"), ink, 1.8, 3);
    for (int i = -12; i <= 12; i++) { const P2 a = q(i * 7, -57, 111), b = q(i * 7 + 3.5, -57, 111); line(k, {a, b}, Rgba("#e2ac5c"), 2.2, false); }
    const P2 l = q(-56, -40, 111), r = q(56, -40, 111), f = q(0, -20, 164); piece(k, [&] { curve(k, {{l.x, l.y, 1}, {f.x * 0.45 + l.x * 0.62, f.y - 5}, {f.x, f.y}, {f.x * 0.45 + r.x * 0.62, f.y - 5}, {r.x, r.y, 1}, {q(0, -46, 118).x, q(0, -46, 118).y}}); }, across(k, -80, 100, "#4a62a6", "#26366c", "#121b40"), ink, 2.2, 5.5); penStroke(k, {{f.x * 0.45 + l.x * 0.5, f.y - 12}, {f.x, f.y - 7}, {f.x * 0.45 + r.x * 0.5, f.y - 12}}, Rgba("rgba(190,210,255,.5)"), 3, 0.2);
    { const P2 a = q(-15, -70, 114), b = q(15, -70, 114); line(k, {a, b}, ink, 11, false); line(k, {a, b}, Rgba("#b97a35"), 5, false); }
    for (int s : {-1, 1}) { const P2 g = q(s * 15, -70, 116); const double w = clamp(std::cos(yaw + s * 0.26) * 1.05, 0.45, 1.0); ell(k, g.x + viral::now.shade.x * 4, g.y + viral::now.shade.y * 5, 25 * w, 25, 0, fillInk(Rgba("rgba(10,14,40,.45)"))); ell(k, g.x, g.y, 24 * w, 24, 0, bothInk(across(k, g.x - 24, g.x + 24, "#ffe08a", "#c98f35", "#7c4c1c"), ink, 4)); ell(k, g.x, g.y, 15.5 * w, 15.5, 0, bothInk(across(k, g.x - 16, g.x + 16, "#c4ecf2", "#5fa9bd", "#2b6480"), ink, 3));
      const double gl = 3 * std::sin(1.6 * viral::now.t); ell(k, g.x - (5 - gl) * w, g.y - 6, 5.5 * w, 3.4, -0.6, fillInk(Rgba("rgba(255,255,255,.92)"))); } };    // the gleam wanders over the lenses
  return c;
}
/** Phra-phloeng: tall plum hat, black handlebar moustache, teal bow tie, gold buttons. Laughs first. */
inline people::Cast phloeng() {
  using namespace people; Cast c; c.body = {.wt = 60, .wm = 72, .wb = 74, .h = 184, .cr = 0.62, .ch = 0.16, .col = "#4b2c6b"}; c.legs = 215; c.eyeY = -7; c.mouthY = 25; c.browTop = -36; c.cut = {{{1.2, 90}, {1.0, 0}, {1.0, 38}, {0.8, 12}, {0.5, -8}}};
  c.outfit = [](Canvas& k, const Body& b, double yaw) { const double x = clamp(yaw, -1.1, 1.1) * 42, H = b.h; const Rgba ink(INK);
    piece(k, [&] { poly(k, {{x - 26, -10}, {x + 26, -10}, {x + 6, 104}, {x - 6, 104}}); }, Rgba("#fbf6ea"), ink, 1, 2); for (int s : {-1, 1}) piece(k, [&] { poly(k, {{x + s * 24, -14}, {x + s * 52, 22}, {x + s * 34, 40}, {x + s * 5, 106}}); }, Rgba("#7a4aa3"), ink, 1.3, 2.6);
    for (int i = 0; i < 3; i++) for (int s : {-1, 1}) button(k, x * 0.9 + s * 26, 106 + i * 24, 5.5, Rgba("#f6bf3a")); line(k, {{x * 0.9, 106}, {x * 0.85, H + 10}}, ink, 3, false);
    for (int s : {-1, 1}) piece(k, [&] { curve(k, {{x, 8, 1}, {x + s * 32, -8}, {x + s * 34, 24}}); }, Rgba("#18a79c"), ink, 1.4, 2.4); ell(k, x, 8, 7, 8, 0, bothInk(Rgba("#0f7f78"), ink, 3)); viral::folds(k, b, yaw); };
  c.extra = [](Canvas& k, double yaw, double pitch) { const Rgba ink(INK); auto q = [&](double lon, double y, double r) { return on(lon, y, r, yaw, pitch); }; const double sd = viral::now.side;
    viral::faceLight(k, yaw, -40, "#38b8ac", 30);
    for (int i : {0, 1}) viral::ribbon(k, viral::strand({sd * 20, 106.0 + 5 * i}, 78 + 26 * i, 0.9, i * 1.4), 13, 19, i ? "#1fb5a9" : "#18a79c", "#0a5a58");
    for (int s : {-1, 1}) if (people::turnHead({s * 95.0, 20, 25}, yaw, pitch).z > -30) for (int i = 0; i < 5; i++) viral::ribbon(k, viral::strand(q(s * (98 - i * 6), -20 + i * 17, 108), 62 - 5 * i, 0.5, i * 0.8 + s, 90 - s * 26), 22, 1.5, i % 2 ? "#35323f" : "#25232d", "#0e0d13", 1.3);
    for (int s : {-1, 1}) if (people::turnHead({s * 95.0, 20, 25}, yaw, pitch).z > -30) piece(k, [&] { const P2 a = q(s * 72, -40, 104), b = q(s * 98, -30, 112), d = q(s * 96, 40, 122), e = q(s * 74, 74, 92), f = q(s * 58, 44, 100), g = q(s * 66, 10, 101); curve(k, {a, b, d, {e.x, e.y, 1}, f, g}); }, across(k, -90, 90, "#4a4656", "#2a2833", "#15131a"), ink, 1.7, 3.4);
    const P2 top = q(0, -214, 0), base = q(0, -56, 0); const double t = (top.x - base.x) * 1.0 + 10;
    piece(k, [&] { curve(k, {{-80 + base.x * 0.4, -54, 1}, {-78 + t, -190}, {-92 + t, -232, 1}, {t, -246}, {92 + t, -228, 1}, {80 + t, -188}, {82 + base.x * 0.4, -54, 1}, {0, -46}}); }, across(k, -80, 90, "#9a62c4", "#5d3488", "#2d1a50"), ink, 2.4, 6.5);
    penStroke(k, {{-58 + t, -222}, {-52 + t * 0.7, -150}, {-54, -96}}, Rgba("rgba(235,210,255,.55)"), 9, 0.2);
    piece(k, [&] { curve(k, {{-82, -92, 1}, {0, -84}, {84, -92, 1}, {83, -56, 1}, {0, -46}, {-82, -56, 1}}); }, Rgba("#f0ae2c"), ink, 1.4, 2.4); const P2 f = q(-30, -72, 100); piece(k, [&] { poly(k, {{f.x - 13, f.y - 13}, {f.x + 13, f.y - 13}, {f.x + 13, f.y + 13}, {f.x - 13, f.y + 13}}); }, Rgba("#18a79c"), ink, 1.4, 2);
    const P2 l = q(-90, -46, 134), r = q(90, -46, 134), m = q(0, -36, 128), u = q(0, -58, 110); piece(k, [&] { curve(k, {{l.x, l.y - 6}, {u.x - 60, u.y + 2}, {u.x + 60, u.y + 2}, {r.x, r.y - 6}, {m.x + 66, m.y + 2}, {m.x, m.y + 4}, {m.x - 66, m.y + 2}}); }, across(k, -110, 110, "#8a55b5", "#4c2a72", "#2d1a50"), ink, 2.2, 5);
    const P2 e = q(17, 7, 100); ell(k, e.x, e.y, 27, 28, 0, strokeInk(Rgba("#e9a62a"), 5)); penStroke(k, viral::strand({e.x + 24, e.y + 14}, 96, 0.55, 0.6), Rgba("#e9a62a"), 3.4, 0.8);
    { auto must = [&](double dx, double dy, Rgba fill, bool line) { Pts p; auto at = [&](double x, double y, int corner = 0) { const double u = std::fabs(x) / 70, lift = u * u * (viral::now.kick * 9 + viral::now.wind * 3.5 * std::sin(9 * viral::now.t + (x > 0 ? 0 : 1.4))); const P2 a = q(std::asin(clamp(x / 101, -0.95, 0.95)) * 180 / PI, y, 103); p.push_back({a.x + dx, a.y + dy - lift, corner}); };
        const double top[][2] = {{12, 33}, {28, 37}, {44, 43}, {57, 38}}, low[][2] = {{71, 41}, {58, 56}, {38, 60}, {18, 55}}; at(0, 39); for (auto& a : top) at(a[0], a[1]); at(68, 20, 1); for (auto& a : low) at(a[0], a[1]); at(0, 49); for (int k = 3; k >= 0; k--) at(-low[k][0], low[k][1]); at(-68, 20, 1); for (int k = 3; k >= 0; k--) at(-top[k][0], top[k][1]); curve(k, p); paint(k, line ? bothInk(fill, ink, 4) : fillInk(fill)); };
      for (int i = 1; i <= 3; i++) must(viral::now.shade.x * 2.6 * i, viral::now.shade.y * 2.6 * i + 1, Rgba("rgba(96,92,140,.16)"), false); must(0, 0, Rgba("#17151c"), true);
      for (int e : {-1, 1}) penStroke(k, {q(e * 9, 41, 103), q(e * 22, 44, 103), q(e * 34, 46, 103)}, Rgba("rgba(150,150,178,.55)"), 4, 0.1); }    // black handlebar moustache: thick over the mouth, tips curled up; the tips spring when he laughs
    for (int i : {0, 1}) viral::ribbon(k, viral::strand({base.x * 0.4 + sd * 80, -78.0 + 8 * i}, 120 - 34 * i, 1, i * 1.2 + 0.5, 90 - sd * 25), 15, 20, i ? "#f0ae2c" : "#ffc648", "#a0661a"); };
  return c;
}

// ------------------------------------------------------------------ a steam engine, nose along +x, rails at z = +-0.7, rail top at 0.3
constexpr double FLOOR = 1.32; constexpr vec3 WINDOW{-1.72, 2.86, 1.02};
struct Engine { N node, broom; std::vector<N> rods; std::vector<N> wheels; std::vector<double> radius; };
inline Geo arch(double w, double h, double z) { Shape s; s.moveTo(-w / 2, 0).lineTo(w / 2, 0).lineTo(w / 2, h - w / 2).arc(0, h - w / 2, w / 2, 0, PI); return extrudeGeo(s, {.depth = z}); }
inline Engine engine(const std::string& paint, const std::string& deep, const std::string& roofCol, bool broom, const std::string& number = "") {
  Engine e; N g = e.node = group(); g->dynamic = true; N s = group(); const Mat P = gloss(paint), D = gloss(deep), B = brass(), K = gloss("#0c0e17"), steel = surf("#6d7488", {.pattern = Pat::None, .rough = 0.25, .metal = 0.4, .ink = 0, .local = true, .env = 0.35}), red = gloss("#a80f1c"); const quat X = euler(0, 0, -PI / 2);
  auto drum = [&](double x0, double x1, double r, const Mat& m, double r1 = -1) { s->add(mesh(cylinderGeo(r1 < 0 ? r : r1, r, x1 - x0, 56), m, {(x0 + x1) / 2, 2.05, 0}, X)); };
  drum(-0.8, 2.15, 0.62, P); drum(2.15, 3.05, 0.66, K); drum(3.05, 3.11, 0.66, K, 0.58); drum(3.1, 3.15, 0.4, D); drum(3.15, 3.18, 0.12, B);
  for (double x : {-0.35, 0.35, 1.05, 1.7}) s->add(mesh(torusGeo(0.625, 0.018, 10, 64), B, {x, 2.05, 0}, euler(0, PI / 2, 0))); s->add(mesh(torusGeo(0.6, 0.03, 10, 64), B, {3.06, 2.05, 0}, euler(0, PI / 2, 0)));
  for (int i = 0; i < 18; i++) { const double a = i * 2 * PI / 18; s->add(mesh(sphereGeo(0.022, 8, 6), K, {3.09, 2.05 + std::sin(a) * 0.53, std::cos(a) * 0.53})); }
  s->add(mesh(latheGeo({{0.2, 0}, {0.17, 0.12}, {0.16, 0.75}, {0.27, 0.95}, {0.27, 1.02}, {0.19, 1.02}, {0.15, 0.8}}, 40), K, {2.6, 2.66, 0})); s->add(mesh(torusGeo(0.265, 0.026, 10, 48), B, {2.6, 3.65, 0}, euler(PI / 2, 0, 0)));                   // chimney
  s->add(mesh(latheGeo({{0.36, 0}, {0.33, 0.06}, {0.3, 0.1}, {0.3, 0.36}, {0.25, 0.48}, {0.13, 0.57}, {0, 0.6}}, 40), P, {0.72, 2.6, 0})); s->add(mesh(torusGeo(0.32, 0.035, 10, 48), B, {0.72, 2.7, 0}, euler(PI / 2, 0, 0))); s->add(mesh(sphereGeo(0.07, 18, 12), B, {0.72, 3.24, 0}));
  s->add(mesh(latheGeo({{0.2, 0}, {0.17, 0.07}, {0.12, 0.2}, {0.09, 0.27}, {0, 0.3}}, 32), B, {1.62, 2.86, 0})); for (int z : {-1, 1}) s->add(bar({1.62, 2.6, z * 0.24}, {1.62, 3.2, z * 0.24}, 0.045, B, true)); s->add(bar({1.62, 3.2, -0.24}, {1.62, 3.2, 0.24}, 0.045, B, true));                                      // bell
  s->add(box({0.42, 0.46, 0.46}, {3.02, 2.96, 0}, B, {.r = 0.04})); s->add(mesh(cylinderGeo(0.19, 0.19, 0.06, 36), steel, {3.25, 2.96, 0}, X)); s->add(mesh(cylinderGeo(0.155, 0.155, 0.07, 36), surf("#fff1c9", {.pattern = Pat::None, .ink = 0, .emit = 0.9, .local = true}), {3.26, 2.96, 0}, X)); s->add(mesh(coneGeo(0.12, 0.14, 24), B, {3.02, 3.25, 0}));     // lamp
  s->add(box({6.0, 0.09, 2.05}, {0.45, 1.28, 0}, D)); for (int z : {-1, 1}) { s->add(box({6.02, 0.035, 0.03}, {0.45, 1.29, z * 1.03}, B)); s->add(bar({-0.7, 2.62, z * 0.5}, {2.5, 2.62, z * 0.5}, 0.035, B, true)); s->add(box({2.3, 0.3, 0.1}, {0.55, 1.08, z * 0.95}, P, {.r = 0.03}));
    s->add(mesh(cylinderGeo(0.24, 0.24, 0.78, 36), P, {2.72, 0.98, z * 0.95}, X)); for (double x : {2.32, 3.12}) s->add(mesh(cylinderGeo(0.26, 0.26, 0.07, 36), B, {x, 0.98, z * 0.95}, X)); s->add(mesh(tubeGeo({{0.9, 2.55, z * 0.36}, {0.96, 2.2, z * 0.66}, {1.3, 1.7, z * 0.69}, {1.34, 1.3, z * 0.8}}, 0.028, 10), gloss("#b8562a"))); }
  s->add(box({5.4, 0.42, 1.0}, {0.3, 0.86, 0}, K)); s->add(box({0.22, 0.34, 2.1}, {3.55, 1.1, 0}, red, {.r = 0.03}));                                                                                      // frame and buffer beam
  if (!broom) for (int i = -6; i <= 6; i++) s->add(bar({3.62, 1.0, i * 0.15}, {4.3 - std::abs(i) * 0.075, 0.36, i * 0.125}, 0.05, red)); s->add(box({0.05, 0.05, 1.9}, {3.7, 0.95, 0}, B));
  // cab: a side wall with an arched opening, a curved roof
  for (int z : {-1, 1}) { Shape w = Shape::rect(-2.75, 1.3, -0.75, 3.8); std::vector<vec2> h; const double r = 0.56, cy = 2.96; h.push_back({WINDOW.x - r, 2.3}); for (int i = 0; i <= 20; i++) { const double a = PI - PI * i / 20; h.push_back({WINDOW.x + std::cos(a) * r, cy + std::sin(a) * r}); } h.push_back({WINDOW.x + r, 2.3}); w.hole(h);
    s->add(mesh(extrudeGeo(w, {.depth = 0.07}), P, {0, 0, z > 0 ? 0.95 : -1.02})); std::vector<vec3> rim; for (double q : {-0.98, 0.0, 0.98}) rim.push_back({WINDOW.x + r * q, 2.3, z * 1.03}); for (int i = int(h.size()) - 1; i >= 0; i--) { if (i == int(h.size()) - 1) rim.push_back({h[size_t(i)].x, 2.33, z * 1.03}); else if (i == 0) rim.push_back({h[0].x, 2.33, z * 1.03}); else rim.push_back({h[size_t(i)].x, h[size_t(i)].y, z * 1.03}); } s->add(mesh(tubeGeo(rim, 0.032, 8, 0, true), D)); s->add(box({1.3, 0.07, 0.16}, {WINDOW.x, 2.28, z * 1.05}, D, {.r = 0.02}));
    for (double x : {-2.25, -1.25}) { s->add(box({0.82, 0.03, 0.02}, {x, 2.1, z * 1.03}, B)); s->add(box({0.82, 0.03, 0.02}, {x, 1.5, z * 1.03}, B)); for (double q : {-0.41, 0.41}) s->add(box({0.03, 0.62, 0.02}, {x + q, 1.8, z * 1.03}, B)); } for (int i = 0; i < 12; i++) s->add(mesh(sphereGeo(0.02, 8, 6), P, {-2.68 + i * 0.17, 1.4, z * 1.025})); }
  { Shape f; f.moveTo(-0.98, 1.3).lineTo(0.98, 1.3); for (int i = 0; i <= 16; i++) { const double q = 0.66 - 1.32 * i / 16; f.lineTo(std::sin(q) * 1.6, 2.56 + std::cos(q) * 1.6); } s->add(mesh(extrudeGeo(f, {.depth = 0.06}), P, {-0.8, 0, 0}, euler(0, PI / 2, 0)));
    const Mat top = surf(roofCol, {.pattern = Pat::None, .rough = 0.3, .ink = 0, .side = Side::Double, .local = true, .env = 0.14}); for (double r : {1.6, 1.66}) s->add(mesh(gridGeo(28, 2, [=](double u, double v) { const double q = (u - 0.5) * 1.64; return vec3{-3.02 + 2.54 * v, 2.6 + std::cos(q) * r, std::sin(q) * r}; }), top));
    std::vector<vec3> lip; for (int i = 0; i <= 16; i++) { const double q = -0.82 + 1.64 * i / 16; lip.push_back({-0.48, 2.6 + std::cos(q) * 1.63, std::sin(q) * 1.63}); } s->add(mesh(tubeGeo(lip, 0.04, 8), B)); }
  for (int i = 0; i < 6; i++) { std::vector<vec3> rib; for (int k = 0; k <= 14; k++) { const double q = -0.82 + 1.64 * k / 14; rib.push_back({-2.9 + i * 0.45, 2.6 + std::cos(q) * 1.665, std::sin(q) * 1.665}); } s->add(mesh(tubeGeo(rib, 0.016, 6), D)); }    // seams of the roof sheets
  const Mat seam = matt(deep); for (int z : {-1, 1}) { for (double x = -2.6; x < -0.8; x += 0.2) if (std::fabs(x - WINDOW.x) > 0.62) s->add(box({0.012, 1.4, 0.012}, {x, 2.98, z * 1.022}, seam)); s->add(box({1.9, 0.03, 0.03}, {WINDOW.x, 2.2, z * 1.03}, D));
    for (int i = 0; i < 14; i++) { const double a = PI * i / 13; s->add(mesh(sphereGeo(0.015, 8, 6), B, {WINDOW.x + std::cos(a) * 0.66, 2.96 + std::sin(a) * 0.66, z * 1.025})); }
    s->add(box({3.5, 0.05, 0.03}, {0.95, 1.36, z * 1.0}, B)); s->add(bar({-0.55, 1.42, z * 0.98}, {-0.55, 2.7, z * 0.98}, 0.03, B, true)); }
  if (!number.empty()) for (int z : {-1, 1}) { N no = decal(tex(200, 220, [&](Canvas& c) { c.font("ArchivoNarrow-Bold", 210); c.textAlign("center"); c.fillStyle("#4a2a08"); c.fillText(number, 106, 192); c.fillStyle("#e0a63a"); c.fillText(number, 100, 186); }), 0.42, 0.46, {-1.25, 1.8, z * 1.028}, {.rot = {0, z > 0 ? 0 : PI, 0}, .local = true}); s->add(no); }
  for (int z : {-1, 1}) s->add(box({2.52, 0.09, 0.07}, {-1.75, 3.7, z * 1.19}, B, {.r = 0.02}));
  s->add(box({1.9, 0.06, 1.9}, {-1.75, 1.33, 0}, K)); s->add(box({0.06, 2.2, 1.9}, {-2.72, 2.4, 0}, matt("#2a3050")));
  // tender with coal
  s->add(box({2.3, 1.15, 1.9}, {-4.2, 1.85, 0}, P, {.r = 0.04})); s->add(box({2.34, 0.05, 1.94}, {-4.2, 2.4, 0}, B)); s->add(box({2.4, 0.2, 1.7}, {-4.2, 1.18, 0}, K)); { rng r(5); std::vector<Put> coal; for (int i = 0; i < 170; i++) { const double x = r() * 2 - 1, z = r() * 2 - 1; coal.push_back({{-4.2 + x * 1.0, 2.4 + 0.42 * (1 - x * x) * (1 - z * z) + r() * 0.08, z * 0.82}, 0.09 + r() * 0.09, r() * 6, r() * 6}); } g->add(many(icoGeo(1, 0), gloss("#1d2130"), coal)); }
  g->add(bake(s));
  auto wheel = [&](double x, double z, double r, int spokes, bool big) { N w = group(); w->dynamic = true; w->pos = {x, 0.3 + r, z}; w->add(mesh(torusGeo(r - 0.035, 0.045, 12, 64), steel)); w->add(mesh(torusGeo(r - 0.1, 0.035, 10, 56), D)); for (int i = 0; i < spokes; i++) { const double a = i * 2 * PI / spokes; w->add(bar({0, 0, 0}, {std::cos(a) * (r - 0.08), std::sin(a) * (r - 0.08), 0}, 0.04, P)); } w->add(mesh(cylinderGeo(r * 0.2, r * 0.2, 0.12, 28), big ? B : steel, {}, euler(PI / 2, 0, 0))); g->add(w); e.wheels.push_back(w); e.radius.push_back(r); };
  for (int z : {-1, 1}) { for (double x : {-1.3, 0.0, 1.3}) wheel(x, z * 0.78, 0.54, 14, true); for (double x : {2.35, 3.05}) wheel(x, z * 0.74, 0.27, 9, false); for (double x : {-4.9, -3.5}) wheel(x, z * 0.8, 0.36, 10, false); }
  for (int z : {-1, 1}) { N rod = group(); rod->dynamic = true; rod->add(box({2.8, 0.09, 0.05}, {}, steel, {.r = 0.02})); for (double x : {-1.3, 0.0, 1.3}) rod->add(mesh(cylinderGeo(0.085, 0.085, 0.08, 20), B, {x, 0, 0}, euler(PI / 2, 0, 0))); rod->pos = {0, 0.84 - 0.24, z * 0.9}; g->add(rod); e.rods.push_back(rod); }
  if (broom) { Mat straw = surf("#e2a93a", {.pattern = Pat::Planks, .w = 0.4, .h = 0.022, .ink = 0.5, .local = true}); N b = e.broom = group(); b->dynamic = true; b->add(mesh(cylinderGeo(0.028, 0.028, 1.5, 14), matt("#a5683a"), {0, 0.95, 0})); b->add(mesh(latheGeo({{0.05, 0.36}, {0.1, 0.32}, {0.13, 0.2}, {0.25, -0.12}, {0.0, -0.1}}, 26), straw)); for (double y : {0.2, 0.28}) b->add(mesh(torusGeo(0.125 - (y - 0.2) * 0.35, 0.016, 8, 28), red, {0, y, 0}, euler(PI / 2, 0, 0))); b->pos = {3.85, 0.44, 0.7}; g->add(b);
    N c = group(); c->dynamic = true; for (auto& k : b->kids) c->add(mesh(k->geo, k->mat, k->pos, k->rot)); c->pos = {3.85, 0.44, -0.7}; g->add(c); }
  return e;
}
/** The wheels turn as far as the engine goes. */
inline void roll(World& w, const Engine& e, std::function<double(double)> x) { w.tick([=](double t, World&) { e.node->pos.x = x(t); for (size_t i = 0; i < e.wheels.size(); i++) e.wheels[i]->rot = euler(0, 0, -x(t) / e.radius[i]); for (size_t i = 0; i < e.rods.size(); i++) { const double a = -x(t) / 0.54 + (i ? PI / 2 : 0); e.rods[i]->pos.x = std::sin(a) * 0.24; e.rods[i]->pos.y = 0.84 - std::cos(a) * 0.24; } }); }

// ------------------------------------------------------------------ the land
/** A ball with leafy dents, so a wood does not look like marbles. */
inline Geo clump(int seed) { return gridGeo(20, 14, [=](double u, double v) { const double a = u * 2 * PI, b = v * PI, r = 1 + 0.13 * std::sin(a * 3 + seed) * std::sin(b * 4 + seed * 2) + 0.1 * std::sin(a * 7 + seed * 3) * std::sin(b * 6) + 0.06 * std::sin(a * 11 + b * 9); return vec3{std::cos(a) * std::sin(b) * r, std::cos(b) * r, std::sin(a) * std::sin(b) * r}; }, false); }
/** A curled leaf, lying flat. */
inline Geo leafGeo() { return gridGeo(6, 3, [](double u, double v) { const double x = u * 2 - 1, w = 0.55 * (1 - x * x) * (1 + 0.25 * std::sin(u * 14)), z = (v * 2 - 1) * w; return vec3{x, 0.35 * z * z + 0.18 * x * x, z}; }); }
/** Blue sky with cream at the horizon, for the warm looks. */
inline void blueSky(World& w) { w.look.sky[0] = "#3f78bd"; w.look.sky[1] = "#86b3dc"; w.look.sky[2] = "#f2e7d4"; w.look.clouds = 0.9; }
struct Land { double from = -30, to = 60; bool autumn = false; std::function<double(double, double)> hill; double leaves = 0; bool second = true; };
/** Hands back what lies on the ground, for a puddle: its reflection is seen from below. */
inline std::vector<N> land(World& w, const Land& o) {
  std::vector<N> low;
  rng r(11); N s = group(); const Mat grass = surf(o.autumn ? "#7a7448" : "#587c38", {.pattern = Pat::Grass, .ink = 0.35}), stone = surf("#5c6266", {.pattern = Pat::Speckle, .ink = 0.5}), wood = surf("#6d4a3a", {.pattern = Pat::Planks, .w = 1.4, .h = 0.1, .ink = 0.4}), rail = surf("#6a7288", {.pattern = Pat::None, .rough = 0.25, .metal = 0.5, .ink = 0, .env = 0.35});
  const double L = o.to - o.from, M = (o.from + o.to) / 2; s->add(box({L + 300, 0.3, 300}, {M, -0.2, 0}, grass));
  for (double z : {0.0, 4.2}) { if (z > 0 && !o.second) break; Shape bed; bed.moveTo(-1.9, -0.05).lineTo(1.9, -0.05).lineTo(1.35, 0.13).lineTo(-1.35, 0.13); s->add(mesh(extrudeGeo(bed, {.depth = L}), stone, {o.from, 0, z}, euler(0, PI / 2, 0))); for (double q : {-0.7, 0.7}) { s->add(box({L, 0.1, 0.07}, {M, 0.25, z + q}, rail)); s->add(box({L, 0.03, 0.16}, {M, 0.185, z + q}, rail)); }
    std::vector<Put> tie; for (double x = o.from; x < o.to; x += 0.62) tie.push_back({{x, 0.13, z}, 1, (r() - 0.5) * 0.04}); s->add(many(boxGeo(0.24, 0.1, 2.3), wood, tie));
    std::vector<Put> peb; for (int i = 0; i < int(L * 260); i++) { const double k = 0.72 + 0.5 * r(); peb.push_back({{o.from + r() * L, 0.14, z + (r() - 0.5) * 3.2}, 0.03 * k + 0.008, r() * 6, r() * 6, mix(hex("#474b52"), hex("#8b8a88"), r())}); } s->add(many(icoGeo(1, 0), surf("#ffffff", {.pattern = Pat::None, .ink = 0}), peb, false)); }
  low.push_back(bake(s)); w.add(low[0]);
  auto H = o.hill; if (H) w.add(mesh(gridGeo(70, 40, [=](double u, double v) { const double x = lerp(o.from - 90, o.to + 120, u), z = -9 - v * 95; return vec3{x, H(x, z), z}; }, true), grass));
  const std::vector<const char*> green{"#3c6a34", "#4c7a38", "#5d8a3e", "#2c5634", "#74963f"}, fall{"#c0521c", "#c97f1c", "#a93420", "#d0a02a", "#8e3a26", "#7a7a34"}; const auto& pal = o.autumn ? fall : green;
  if (H) for (int k = 0; k < 3; k++) { std::vector<Put> l, f; for (int i = 0; i < 1500; i++) { const double x = lerp(o.from - 70, o.to + 90, r()), z = -11 - 75 * std::pow(r(), 1.25), q = 0.55 + 0.75 * r(), y = H(x, z); const color c = mix(hex(pal[size_t(r() * pal.size())]), hex("#2d4a4a"), 0.12 * r()); if ((k == 2 || (k == 1 && !o.autumn)) && i % 2) f.push_back({{x, y + q * 1.5, z}, q, r() * 6, 0, mix(hex("#2d5a44"), hex("#3f7a4a"), r())}); else { l.push_back({{x, y + q * 1.2, z}, q * 1.25, r() * 6, 0, c}); l.push_back({{x + 0.5 * q, y + q * 2.1, z + 0.2}, q * 0.85, r() * 6, 0, c * 1.12}); } }
    const Surf leaf{.pattern = Pat::Speckle, .w = 0.3, .h = 0.3, .ink = 0.8, .inkCol = o.autumn ? "#7a2a1c" : "#1f4a34"}; w.add(many(clump(k * 5 + 1), surf("#ffffff", leaf), l)); if (!f.empty()) w.add(many(coneGeo(0.62, 3.6, 9), surf("#ffffff", leaf), f)); }
  std::vector<Put> tuft; for (int i = 0; i < 900; i++) { const double x = lerp(o.from, o.to, r()), z = r() < 0.5 ? -2.4 - 6 * r() : 6.4 + 6 * r(); tuft.push_back({{x, 0.05, z}, 0.5 + 0.8 * r(), r() * 6, (r() - 0.5) * 0.5, mix(hex(o.autumn ? "#b58a35" : "#5f9a36"), hex(o.autumn ? "#d8b04a" : "#9cc94e"), r())}); } w.add(many(coneGeo(0.05, 0.42, 5), surf("#ffffff", {.pattern = Pat::None, .ink = 0}), tuft, false)); low.push_back(w.root->kids.back());
  if (o.leaves > 0) { std::vector<Put> lf; for (int i = 0; i < int(o.leaves); i++) lf.push_back({{lerp(o.from, o.to, r()), 0.17 + 0.14 * r(), (r() - 0.5) * 4.4}, 0.07 + 0.05 * r(), r() * 6, (r() - 0.5) * 1.1, hex(fall[size_t(r() * fall.size())])}); w.add(many(leafGeo(), surf("#ffffff", {.pattern = Pat::None, .ink = 0, .side = Side::Double}), lf)); }
  w.add(mesh(planeGeo(o.to - o.from + 120, 5), surf(o.autumn ? "#6b3a20" : "#1d4030", {.pattern = Pat::None, .ink = 0}), {(o.from + o.to) / 2, 1.2, -17}));    // undergrowth: no sky under the trees
  return low;
}
/** Steam: soft balls that rise from `from(t)`, grow and thin out. The same picture for the same second. */
inline void steam(World& w, std::function<vec3(double)> from, double size = 1, vec3 drift = {-0.5, 1.5, 0}, const std::string& col = "#fff4e6") {
  Tex soft = tex(128, 128, [&](Canvas& c) { Gradient g = c.createRadialGradient(64, 64, 4, 64, 64, 62); g.addColorStop(0, rgba(Rgba(col), 0.62)).addColorStop(0.5, rgba(Rgba(col), 0.3)).addColorStop(1, rgba(Rgba(col), 0)); c.fillStyle(Paint(g)); c.fillRect(0, 0, 128, 128); });
  for (int i = 0; i < 26; i++) { N p = mesh(planeGeo(1, 1), uniqueMat("#ffffff", {.pattern = Pat::None, .map = soft, .opacity = 0.8, .blend = Blend::Alpha, .depthWrite = false, .unlit = true}), {}); p->cast = p->receive = false; p->dynamic = true; w.add(p);
    w.lateTick([=](double t, World& q) { const double life = 2.6, a = std::fmod(t + 10 + i * life / 26, life), u = a / life, b = t - a; const vec3 o = from(b); p->pos = o + drift * a + vec3{0.22 * std::sin(i * 2.4 + a * 1.7) * u, 0, 0.22 * std::cos(i * 1.7 + a) * u} * size; const double k = size * (0.28 + 1.5 * u); p->scl = {k, k, k}; p->rot = q.cam.rot * quat::axis({0, 0, 1}, i * 1.3 + a * 0.3); p->mat->s.opacity = 0.75 * smoothstep(0, 0.08, u) * (1 - smoothstep(0.35, 1, u)); }); }
}
inline std::shared_ptr<Actor> person(World& w, N parent, const char* slot, vec3 at, double base, double front = 0) { auto a = w.keep(std::make_shared<Actor>(slot, ActorOpt{.at = at, .base = base, .turn = 0.9, .armsFront = front, .groundShadow = false})); parent->add(a->node); return a; }
/** Leaves between the sun and `at(t)`, out of the picture: their shade slides over faces and paint. span: metres of trees along x; sway: a branch that only rocks. */
inline void leafShade(World& w, vec3 at, double span, double gap, double size, double sway) {
  N g = group(); g->dynamic = true; rng r(23); std::vector<Put> l; const vec3 up = at + w.sunDir * (8 / std::max(0.2, w.sunDir.z));
  for (double x = -span * 0.1; x <= span; x += gap) for (int i = 0; i < 26; i++) l.push_back({vec3{x + (r() - 0.5) * size * 2, (r() - 0.5) * size * 1.6, (r() - 0.5) * size}, size * (0.16 + 0.16 * r()), r() * 6, r() * 3}); g->add(many(leafGeo(), surf("#3c6a34", {.pattern = Pat::None, .side = Side::Double}), l)); g->pos = up; w.add(g);
  w.tick([=](double t, World&) { g->pos = up + vec3{sway * std::sin(1.7 * t), 0.4 * sway * std::sin(2.9 * t + 1), 0}; });
}
/** A spark on brass at second t0. */
inline void glint(World& w, std::function<vec3(double)> at, double t0, double size = 0.5) { auto s = std::make_shared<Star>(6, true, "#fff3d0"); w.add(s->node); w.lateTick([=](double t, World& q) { const double u = clamp((t - t0) / 0.55); s->show(std::sin(PI * u), at(t), size, q, 0.5 * u); }); }
