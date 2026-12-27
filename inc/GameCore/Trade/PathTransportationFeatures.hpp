#pragma once

#include "Libraries.hpp"

namespace GameCore::Trade {

struct PathTransportationFeatures {
    int foreignTradingPosts{};
    int ownTradingPosts{};
    int multipleDomainFeatures{};
    int portalUses{};
    int bestRouteTiles{};
    int waterTiles{};
    // XP2 declaration 0x2c05140
    int CalculateTransportationEfficiencyScore() const;
};

} // namespace GameCore::Trade
