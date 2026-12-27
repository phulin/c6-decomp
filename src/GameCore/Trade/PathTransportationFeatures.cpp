#include "GameCore/Trade/PathTransportationFeatures.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "au/GameCore/Trade/PathTransportationFeatures.cpp.h"

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c05140
int PathTransportationFeatures::CalculateTransportationEfficiencyScore() const {
    if (!Context::Globals::GetParameters()) return 0;
    int score = multipleDomainFeatures * Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_MULTIPLE_DOMAINS();
    score += portalUses * Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_PORTAL_USE();
    score += bestRouteTiles * Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_BEST_ROUTE_TILE();
    score += waterTiles * Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_WATER_TILE();
    return score;
}

} // namespace GameCore::Trade
