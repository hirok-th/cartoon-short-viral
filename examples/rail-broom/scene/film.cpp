// The broom in front of the train: list of shots. Lengths come from story/storyboard.json through film_timing.txt.
#include "kit.h"
using namespace rk;
std::shared_ptr<World> r01Shot(); std::shared_ptr<World> r02Shot(); std::shared_ptr<World> r03Shot();
RK_SCENE(film) { return joinShots({{"r01", 3.4, r01Shot}, {"r02", 3.53, r02Shot}, {"r03", 3.8, r03Shot}}); }
