// Character sheets: one shot of 9 s per body_id. `viral.py stills <project> cast` draws them.
#include "set.h"
std::shared_ptr<World> sheetOf(const std::string& slot, people::Cast c) { viral::recast(slot, std::move(c)); return viral::castShot(slot); }
RK_SCENE(cast) { return joinShots({{"noi", 9, [] { return sheetOf("gus", noi()); }}, {"mek", 9, [] { return sheetOf("leo", mek()); }}}); }
