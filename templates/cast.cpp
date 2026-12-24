// Character sheets: one shot of 9 s per body_id. `viral.py stills <project> cast` draws them. Put your own people in set.h and call viral::recast first.
#include "viral.h"
using namespace rk;
RK_SCENE(cast) { return joinShots({{"kai", 9, [] { return viral::castShot("leo"); }}}); }
