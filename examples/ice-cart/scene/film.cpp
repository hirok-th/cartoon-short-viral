// The ice that never melts: list of shots. Lengths come from story/storyboard.json through film_timing.txt.
#include "kit.h"
using namespace rk;
std::shared_ptr<World> c01Shot(); std::shared_ptr<World> c02Shot(); std::shared_ptr<World> c03Shot();
RK_SCENE(film) { return joinShots({{"c01", 3.5, c01Shot}, {"c02", 3.0, c02Shot}, {"c03", 3.5, c03Shot}}); }
