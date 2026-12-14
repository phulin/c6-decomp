#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Trade {

class PathTransportationFeatures {
public:
    // XP2 declaration 0x2c0d710
    PathTransportationFeatures();
private:
    int foreignTradingPosts;  // 0x0
    int ownTradingPosts;  // 0x4
    int multipleDomainFeatures;  // 0x8
    int portalUses;  // 0xc
    int bestRouteTiles;  // 0x10
    int waterTiles;  // 0x14
};

} // namespace xp2::GameCore::Trade
