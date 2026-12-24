// "ขอยืมตัว": list of shots. Lengths come from story/storyboard.json through film_timing.txt.
#include "kit.h"
using namespace rk;
#define SHOT(n) std::shared_ptr<World> n##Shot();
SHOT(s01) SHOT(s02) SHOT(s03) SHOT(s04) SHOT(s05) SHOT(s06) SHOT(s07) SHOT(s08) SHOT(s09) SHOT(s10) SHOT(s11) SHOT(s12) SHOT(s13) SHOT(s14) SHOT(s15) SHOT(s16) SHOT(s17) SHOT(s18) SHOT(s19) SHOT(s20) SHOT(s21) SHOT(s22) SHOT(s23) SHOT(s24)
RK_SCENE(film) { return joinShots({{"s01", 3, s01Shot}, {"s02", 3, s02Shot}, {"s03", 3, s03Shot}, {"s04", 3, s04Shot}, {"s05", 3, s05Shot}, {"s06", 3, s06Shot}, {"s07", 4, s07Shot}, {"s08", 4, s08Shot}, {"s09", 4, s09Shot}, {"s10", 4, s10Shot}, {"s11", 4, s11Shot}, {"s12", 4, s12Shot}, {"s13", 4, s13Shot}, {"s14", 4, s14Shot}, {"s15", 4, s15Shot}, {"s16", 4, s16Shot}, {"s17", 4, s17Shot}, {"s18", 4, s18Shot}, {"s19", 4, s19Shot}, {"s20", 4, s20Shot}, {"s21", 4, s21Shot}, {"s22", 4, s22Shot}, {"s23", 2, s23Shot}, {"s24", 6, s24Shot}}); }
