#include "xp2/GameCore/Map/Region/Builder.hpp"

namespace xp2::GameCore::Map::Region {

// XP2 pending 0x2d04570
Builder::~Builder() {
    /* XP2 assembly
    0x2d04570: add    rdi,0x20
    0x2d04574: jmp    1f1cbc0 <GameCore::Map::MapAnalysis::~MapAnalysis()@plt>
    */
    xp2::unimplemented(0x2d04570);
}

} // namespace xp2::GameCore::Map::Region
