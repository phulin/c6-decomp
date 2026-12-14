#include "xp2/GameCore/Trade/CityRouteInfo.hpp"

namespace xp2::GameCore::Trade {

// XP2 pending 0x2bfd7c0
CityRouteInfo::~CityRouteInfo() {
    /* XP2 assembly
    0x2bfd7c0: jmp    1f980f0 <GameCore::Trade::Route::~Route()@plt>
    */
    xp2::unimplemented(0x2bfd7c0);
}

} // namespace xp2::GameCore::Trade
